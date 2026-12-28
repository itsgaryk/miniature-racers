/*
 * A small synthesizer for General MIDI: reads a DLS level 1 instrument file (Windows has one,
 * gm.dls) and a standard MIDI file, and plays the one with the other.
 *
 * Follows the "Downloadable Sounds Level 1" specification: every voice is a sample with an envelope
 * for its volume, one for its pitch, and a slow wave (LFO) for vibrato and tremolo. A connection
 * block says how strongly one of them acts on another, in the units given beside the functions here.
 */
#include "synth.h"

#include <algorithm>
#include <cmath>
#include <cstring>

namespace synth
{

/* -- reading -- */

static uint32_t Little(const uint8_t *data, int bytes)
{
    uint32_t value = 0;
    for (int i = 0; i < bytes; i++)
        value |= (uint32_t)data[i] << (8 * i);
    return value;
}

static uint32_t Big(const uint8_t *data, int bytes)
{
    uint32_t value = 0;
    for (int i = 0; i < bytes; i++)
        value = value << 8 | data[i];
    return value;
}

/* One part of a RIFF file. A LIST has the name of its kind, and data is what follows that name. */
struct Chunk
{
    char name[5];
    const uint8_t *data;
    size_t size;

    bool Is(const char *other) const { return !memcmp(name, other, 4); }
};

static std::vector<Chunk> Chunks(const uint8_t *data, size_t size)
{
    std::vector<Chunk> chunks;
    while (size >= 8)
    {
        const size_t length = std::min<size_t>(Little(data + 4, 4), size - 8);
        const bool list = (!memcmp(data, "LIST", 4) || !memcmp(data, "RIFF", 4)) && length >= 4;
        Chunk chunk = {};
        memcpy(chunk.name, list ? data + 8 : data, 4);
        chunk.data = data + (list ? 12 : 8);
        chunk.size = length - (list ? 4 : 0);
        chunks.push_back(chunk);
        const size_t step = std::min(size, 8 + length + (length & 1));
        data += step;
        size -= step;
    }
    return chunks;
}

/* wsmp: how a sample is tuned and looped */
static void ReadSampleSettings(const Chunk &chunk, Wave &wave)
{
    if (chunk.size < 20)
        return;
    wave.unity = (int)Little(chunk.data + 4, 2);
    wave.fineTune = (int16_t)Little(chunk.data + 6, 2);
    wave.gain = pow(10, (int32_t)Little(chunk.data + 8, 4) / 655360.0 / 20);    /* 1/655360 dB */
    wave.loopStart = wave.loopLength = 0;
    const size_t loop = Little(chunk.data, 4);
    if (Little(chunk.data + 16, 4) && loop <= chunk.size && chunk.size - loop >= 16)
    {
        wave.loopStart = Little(chunk.data + loop + 8, 4);
        wave.loopLength = Little(chunk.data + loop + 12, 4);
    }
}

static Wave ReadWave(const Chunk &list)
{
    Wave wave;
    int bits = 0, channels = 0;
    const auto chunks = Chunks(list.data, list.size);
    for (const Chunk &chunk : chunks)
        if (chunk.Is("fmt ") && chunk.size >= 16 && Little(chunk.data, 2) == 1)
        {
            channels = (int)Little(chunk.data + 2, 2);
            wave.rate = Little(chunk.data + 4, 4);
            bits = (int)Little(chunk.data + 14, 2);
        }
        else if (chunk.Is("wsmp"))
            ReadSampleSettings(chunk, wave);
    if (channels != 1)
        return wave;
    for (const Chunk &chunk : chunks)
        if (chunk.Is("data") && bits == 8)
            for (size_t i = 0; i < chunk.size; i++)
                wave.samples.push_back((chunk.data[i] - 128) / 128.0f);
        else if (chunk.Is("data") && bits == 16)
            for (size_t i = 0; i + 1 < chunk.size; i += 2)
                wave.samples.push_back((int16_t)Little(chunk.data + i, 2) / 32768.0f);
    return wave;
}

static std::vector<Connection> ReadArticulation(const Chunk &list)
{
    std::vector<Connection> connections;
    for (const Chunk &chunk : Chunks(list.data, list.size))
    {
        if (!chunk.Is("art1") || chunk.size < 8)
            continue;
        const uint32_t count = Little(chunk.data + 4, 4);
        size_t at = Little(chunk.data, 4);
        for (uint32_t i = 0; i < count && at <= chunk.size && chunk.size - at >= 12; i++, at += 12)
        {
            const uint8_t *data = chunk.data + at;
            connections.push_back({ (uint16_t)Little(data, 2), (uint16_t)Little(data + 2, 2),
                                    (uint16_t)Little(data + 4, 2), (int32_t)Little(data + 8, 4) });
        }
    }
    return connections;
}

static Region ReadRegion(const Chunk &list)
{
    Region region;
    for (const Chunk &chunk : Chunks(list.data, list.size))
        if (chunk.Is("rgnh") && chunk.size >= 12)
        {
            region.lowKey = (int)Little(chunk.data, 2);
            region.highKey = (int)Little(chunk.data + 2, 2);
            region.lowVelocity = (int)Little(chunk.data + 4, 2);
            region.highVelocity = (int)Little(chunk.data + 6, 2);
            if (region.highVelocity == 0)
                region.highVelocity = 127;      /* level 1 has no velocity ranges */
            region.overlaps = Little(chunk.data + 8, 2) & 1;
            region.group = (int)Little(chunk.data + 10, 2);
        }
        else if (chunk.Is("wsmp"))
        {
            ReadSampleSettings(chunk, region.sample);
            region.ownSample = true;
        }
        else if (chunk.Is("wlnk") && chunk.size >= 12)
            region.wave = Little(chunk.data + 8, 4);
        else if (chunk.Is("lart"))
            region.articulation = ReadArticulation(chunk);
    return region;
}

static Instrument ReadInstrument(const Chunk &list)
{
    Instrument instrument;
    std::vector<Connection> articulation;
    for (const Chunk &chunk : Chunks(list.data, list.size))
        if (chunk.Is("insh") && chunk.size >= 12)
        {
            const uint32_t bank = Little(chunk.data + 4, 4);
            instrument.drums = bank >> 31;
            instrument.bank = bank & 0x7f7f;
            instrument.program = Little(chunk.data + 8, 4) & 0x7f;
        }
        else if (chunk.Is("lart"))
            articulation = ReadArticulation(chunk);
        else if (chunk.Is("lrgn"))
            for (const Chunk &region : Chunks(chunk.data, chunk.size))
                if (region.Is("rgn "))
                    instrument.regions.push_back(ReadRegion(region));
    for (Region &region : instrument.regions)
        if (region.articulation.empty())
            region.articulation = articulation;
    return instrument;
}

bool Bank::Load(const uint8_t *data, size_t size)
{
    waves.clear();
    instruments.clear();
    const auto files = Chunks(data, size);
    if (files.empty() || !files[0].Is("DLS "))
        return false;
    std::vector<uint32_t> cues;             /* the regions count waves in this order */
    std::vector<std::pair<uint32_t, Wave>> pool;
    for (const Chunk &chunk : Chunks(files[0].data, files[0].size))
        if (chunk.Is("lins"))
        {
            for (const Chunk &instrument : Chunks(chunk.data, chunk.size))
                if (instrument.Is("ins "))
                    instruments.push_back(ReadInstrument(instrument));
        }
        else if (chunk.Is("ptbl") && chunk.size >= 8)
        {
            const uint32_t count = Little(chunk.data + 4, 4);
            size_t at = Little(chunk.data, 4);
            for (uint32_t i = 0; i < count && at <= chunk.size && chunk.size - at >= 4; i++, at += 4)
                cues.push_back(Little(chunk.data + at, 4));
        }
        else if (chunk.Is("wvpl"))
            for (const Chunk &wave : Chunks(chunk.data, chunk.size))
                if (wave.Is("wave"))
                    pool.push_back({ (uint32_t)(wave.data - 12 - chunk.data), ReadWave(wave) });
    for (const uint32_t cue : cues)
    {
        const auto found = std::lower_bound(pool.begin(), pool.end(), cue,
                                            [](const auto &wave, uint32_t place) { return wave.first < place; });
        waves.push_back(found != pool.end() && found->first == cue ? found->second : Wave());
    }
    if (instruments.empty() || waves.empty())
        return false;
    FindLevel();
    return true;
}

const Instrument *Bank::Find(bool drums, uint32_t bank, uint32_t program) const
{
    const Instrument *plain = nullptr, *first = nullptr;
    for (const Instrument &instrument : instruments)
    {
        if (instrument.drums != drums)
            continue;
        if (instrument.program == program && instrument.bank == bank)
            return &instrument;
        if (instrument.program == program && instrument.bank == 0)
            plain = &instrument;
        if (instrument.program == 0 && instrument.bank == 0)
            first = &instrument;
    }
    return plain ? plain : drums ? first : nullptr;
}

/* A MIDI number of variable length. Past the end it reads as 0. */
static uint32_t Variable(const uint8_t *&data, const uint8_t *end)
{
    uint32_t value = 0;
    while (data < end)
    {
        const uint8_t byte = *data++;
        value = value << 7 | (byte & 0x7f);
        if (!(byte & 0x80))
            break;
    }
    return value;
}

bool Tune::Load(const uint8_t *data, size_t size)
{
    struct Timed
    {
        uint32_t tick;
        uint32_t tempo;             /* microseconds a beat, 0 if this is not a change of tempo */
        uint8_t status, first, second;
    };
    std::vector<Timed> all;
    uint32_t last = 0;

    events.clear();
    length = 0;
    if (size < 14 || memcmp(data, "MThd", 4) || Big(data + 8, 2) > 1)
        return false;
    const uint32_t division = Big(data + 12, 2);
    if (!division || division & 0x8000)
        return false;
    const uint8_t *const fileEnd = data + size;
    size_t left = size - 8;
    data += 8;
    size_t chunk = std::min<size_t>(Big(data - 4, 4), left);
    data += chunk;
    while (fileEnd - data >= 8)
    {
        const bool track = !memcmp(data, "MTrk", 4);
        chunk = std::min<size_t>(Big(data + 4, 4), (size_t)(fileEnd - data) - 8);
        const uint8_t *at = data + 8, *const end = at + chunk;
        data = end;
        if (!track)
            continue;
        uint32_t tick = 0;
        uint8_t status = 0;
        while (at < end)
        {
            tick += Variable(at, end);
            if (at < end && *at & 0x80)
                status = *at++;
            if (!(status & 0x80))
                return false;
            if (status == 0xff || status == 0xf0 || status == 0xf7)
            {
                const uint8_t kind = status == 0xff && at < end ? *at++ : 0;
                const size_t bytes = std::min<size_t>(Variable(at, end), (size_t)(end - at));
                if (status == 0xff && kind == 0x51 && bytes == 3)
                    all.push_back({ tick, Big(at, 3), 0, 0, 0 });
                at += bytes;
                if (status == 0xff && kind == 0x2f)
                    break;
                continue;
            }
            const int bytes = (status & 0xe0) == 0xc0 ? 1 : 2;
            if (end - at < bytes)
                break;
            all.push_back({ tick, 0, status, (uint8_t)(at[0] & 0x7f), (uint8_t)(bytes == 2 ? at[1] & 0x7f : 0) });
            at += bytes;
        }
        last = std::max(last, tick);
    }
    std::stable_sort(all.begin(), all.end(), [](const Timed &a, const Timed &b) { return a.tick < b.tick; });
    double time = 0, second = 500000 / 1e6 / division;      /* seconds a tick */
    uint32_t tick = 0;
    for (const Timed &event : all)
    {
        time += (event.tick - tick) * second;
        tick = event.tick;
        if (event.tempo)
            second = event.tempo / 1e6 / division;
        else
            events.push_back({ time, event.status, event.first, event.second });
    }
    length = time + (last - tick) * second;
    return !events.empty();
}

/* -- playing -- */

enum { NONE, LFO, VELOCITY, KEY, EG1, EG2, WHEEL };         /* sources of a connection */
enum
{
    TO_VOLUME = 1, TO_PITCH = 3, TO_PAN = 4, LFO_FREQUENCY = 0x104, LFO_DELAY,
    EG1_ATTACK = 0x206, EG1_DECAY, EG1_RELEASE = 0x209, EG1_SUSTAIN, EG2_ATTACK = 0x30a, EG2_DECAY,
    EG2_RELEASE = 0x30d, EG2_SUSTAIN
};
static const uint16_t MODULATION = 0x81;        /* as the control of a connection */

static const int DRUM_CHANNEL = 9;
static const int STEP = 64;                     /* frames between two looks at the envelopes */
static const double SILENT = 96;                /* decibels below full that count as silence */
static const double CUT_TIME = 0.005;           /* seconds in which a voice that is cut off fades */
static const size_t MOST_VOICES = 96;
static const double LAST_WAIT = 5;              /* seconds to wait for the last notes to die away */
static const double USUAL_LEVEL = 0.06;         /* how loud Bank::FindLevel makes its test notes */
static const double PI = 3.14159265358979323846;

/* A time in 1/65536 time cents. The lowest value stands for no time at all. */
static double Seconds(double scale)
{
    return scale <= -2147483648.0 ? 0 : std::min(pow(2, scale / 65536 / 1200), 1000.0);
}

/* An envelope runs from 0 to 1 and back; the times are for the whole way. */
struct Envelope
{
    enum { ATTACK, DECAY, SUSTAIN, RELEASE, OVER } stage = ATTACK;
    double attack = 0, decay = 0, sustain = 1, release = 0;
    double value = 0;

    void Advance(double time)
    {
        switch (stage)
        {
        case ATTACK:
            value = attack > time ? value + time / attack : 1;
            if (value >= 1)
            {
                value = 1;
                stage = DECAY;
            }
            break;
        case DECAY:
            value = decay > time ? value - time / decay : sustain;
            if (value <= sustain)
            {
                value = sustain;
                stage = SUSTAIN;
            }
            break;
        case RELEASE:
            value = release > time ? value - time / release : 0;
            if (value <= 0)
            {
                value = 0;
                stage = OVER;
            }
            break;
        default: break;
        }
    }
};

struct Channel
{
    int program = 0, bankHigh = 0, bankLow = 0;
    int volume = 100, pan = 64, expression = 127, modulation = 0;
    bool pedal = false;
    int wheel = 0x2000;
    int bendRange = 2;                          /* semitones */
    int parameterHigh = 127, parameterLow = 127;
};

struct Voice
{
    const Wave *wave;                           /* the samples */
    const Region *region;
    const Wave *settings;                       /* their tuning and loop */
    int channel, key, velocity;
    bool held = true;                           /* the key is down */
    double position = 0;
    double cents, gain;
    Envelope volume, pitch;
    double lfoFrequency = 5, lfoDelay = 0, lfoTime = 0;
    double lfoPitch = 0, wheelPitch = 0, lfoVolume = 0, wheelVolume = 0, egPitch = 0, pan = 0;
    bool started = false;
    double left = 0, right = 0;                 /* the gains reached so far */
};

struct Player::State
{
    const Bank &bank;
    Tune tune;
    size_t next = 0;
    double time = 0;
    int untilStep = 0;
    Channel channels[16];
    std::vector<Voice> voices;

    State(const Bank &from, Tune &&what) : bank(from), tune(std::move(what)) {}
    void Release(Voice &voice);
    void Cut(Voice &voice);
    void NoteOn(int channel, int key, int velocity);
    void Control(int channel, int number, int value);
    void Do(const Event &event);
    void Advance(double seconds);
    bool Mix(Voice &voice, float *out, int frames);
};

/* When a key is let go. The volume falls evenly in decibels; an attack rises evenly in strength. */
static double Decibels(const Envelope &envelope)
{
    if (envelope.stage == Envelope::ATTACK)
        return envelope.value > 0 ? 20 * log10(envelope.value) : -SILENT;
    return (envelope.value - 1) * SILENT;
}

void Player::State::Release(Voice &voice)
{
    if (voice.volume.stage >= Envelope::RELEASE)
        return;
    voice.volume.value = std::clamp(1 + Decibels(voice.volume) / SILENT, 0.0, 1.0);
    voice.volume.stage = voice.pitch.stage = Envelope::RELEASE;
}

void Player::State::Cut(Voice &voice)
{
    Release(voice);
    voice.held = false;
    voice.volume.release = std::min(voice.volume.release, CUT_TIME);
}

void Player::State::NoteOn(int number, int key, int velocity)
{
    const Channel &channel = channels[number];
    const bool drums = number == DRUM_CHANNEL;
    const Instrument *instrument = bank.Find(drums, channel.bankHigh << 8 | channel.bankLow, channel.program);
    if (!instrument)
        return;
    const Region *region = nullptr;
    for (const Region &one : instrument->regions)
        if (key >= one.lowKey && key <= one.highKey && velocity >= one.lowVelocity && velocity <= one.highVelocity)
        {
            region = &one;
            break;
        }
    if (!region || region->wave >= bank.waves.size() || bank.waves[region->wave].samples.empty())
        return;

    for (Voice &voice : voices)
        if (voice.channel == number && ((voice.key == key && !region->overlaps) ||
                                        (region->group && voice.region->group == region->group)))
            Cut(voice);
    if (voices.size() >= MOST_VOICES)
        voices.erase(std::min_element(voices.begin(), voices.end(), [](const Voice &a, const Voice &b) {
            return a.left + a.right < b.left + b.right;
        }));

    Voice voice = {};
    voice.wave = &bank.waves[region->wave];
    voice.region = region;
    voice.settings = region->ownSample ? &region->sample : voice.wave;
    voice.channel = number;
    voice.key = key;
    voice.velocity = velocity;
    voice.held = true;
    voice.cents = (key - voice.settings->unity) * 100 + voice.settings->fineTune;
    voice.gain = voice.settings->gain * pow(velocity / 127.0, 2);

    /* times in time cents add up, so one that is not set starts as "no time" */
    struct { uint16_t destination; double scale; bool set; } times[] = {
        { EG1_ATTACK, 0, false }, { EG1_DECAY, 0, false }, { EG1_RELEASE, 0, false },
        { EG2_ATTACK, 0, false }, { EG2_DECAY, 0, false }, { EG2_RELEASE, 0, false }, { LFO_DELAY, 0, false },
    };
    for (const Connection &connection : region->articulation)
    {
        const double scale = connection.scale;
        for (auto &time : times)
            if (connection.destination == time.destination && !connection.control)
            {
                if (connection.source == NONE)
                {
                    time.scale += scale;
                    time.set = connection.scale != INT32_MIN;
                }
                else if (connection.source == VELOCITY)
                    time.scale += scale * velocity / 128;
                else if (connection.source == KEY)
                    time.scale += scale * key / 128;
            }
        const bool wheel = connection.control == MODULATION;
        if (connection.source == NONE)
            switch (connection.destination)
            {
            case EG1_SUSTAIN: voice.volume.sustain = std::clamp(scale / 65536 / 1000, 0.0, 1.0); break;
            case EG2_SUSTAIN: voice.pitch.sustain = std::clamp(scale / 65536 / 1000, 0.0, 1.0); break;
            case LFO_FREQUENCY: voice.lfoFrequency = 440 * pow(2, (scale / 65536 - 6900) / 1200); break;
            case TO_PAN: voice.pan = scale / 65536 / 1000; break;       /* -0.5 to 0.5 */
            case TO_PITCH: voice.cents += scale / 65536; break;
            case TO_VOLUME: voice.gain *= pow(10, scale / 655360 / 20); break;
            }
        else if (connection.source == LFO && connection.destination == TO_PITCH)
            (wheel ? voice.wheelPitch : voice.lfoPitch) = scale / 65536;        /* cents */
        else if (connection.source == LFO && connection.destination == TO_VOLUME)
            (wheel ? voice.wheelVolume : voice.lfoVolume) = scale / 655360;     /* decibels */
        else if (connection.source == EG2 && connection.destination == TO_PITCH)
            voice.egPitch = scale / 65536;
    }
    double *const targets[] = { &voice.volume.attack, &voice.volume.decay, &voice.volume.release,
                                &voice.pitch.attack, &voice.pitch.decay, &voice.pitch.release, &voice.lfoDelay };
    for (size_t i = 0; i < std::size(targets); i++)
        *targets[i] = times[i].set ? Seconds(times[i].scale) : 0;
    voice.volume.release = std::max(voice.volume.release, CUT_TIME);
    voice.volume.Advance(0);            /* an attack that takes no time is over at once */
    voice.pitch.Advance(0);
    voices.push_back(voice);
}

void Player::State::Control(int number, int control, int value)
{
    Channel &channel = channels[number];
    switch (control)
    {
    case 0: channel.bankHigh = value; break;
    case 1: channel.modulation = value; break;
    case 6:
        if (channel.parameterHigh == 0 && channel.parameterLow == 0)
            channel.bendRange = value;
        break;
    case 7: channel.volume = value; break;
    case 10: channel.pan = value; break;
    case 11: channel.expression = value; break;
    case 32: channel.bankLow = value; break;
    case 64:
        channel.pedal = value >= 64;
        if (!channel.pedal)
            for (Voice &voice : voices)
                if (voice.channel == number && !voice.held)
                    Release(voice);
        break;
    case 98: case 99: channel.parameterHigh = channel.parameterLow = 127; break;
    case 100: channel.parameterLow = value; break;
    case 101: channel.parameterHigh = value; break;
    case 120:
        for (Voice &voice : voices)
            if (voice.channel == number)
                Cut(voice);
        break;
    case 121:
        channel.modulation = 0;
        channel.expression = 127;
        channel.pedal = false;
        channel.wheel = 0x2000;
        break;
    case 123:
        for (Voice &voice : voices)
            if (voice.channel == number)
            {
                voice.held = false;
                Release(voice);
            }
        break;
    }
}

void Player::State::Do(const Event &event)
{
    const int number = event.status & 15;
    Channel &channel = channels[number];
    switch (event.status & 0xf0)
    {
    case 0x90:
        if (event.second)
        {
            NoteOn(number, event.first, event.second);
            break;
        }
        [[fallthrough]];
    case 0x80:
        for (Voice &voice : voices)
            if (voice.channel == number && voice.key == event.first && voice.held)
            {
                voice.held = false;
                if (!channel.pedal)
                    Release(voice);
            }
        break;
    case 0xb0: Control(number, event.first, event.second); break;
    case 0xc0: channel.program = event.first; break;
    case 0xe0: channel.wheel = event.second << 7 | event.first; break;
    }
}

/* Moves all envelopes on and drops the voices that have ended. */
void Player::State::Advance(double seconds)
{
    for (Voice &voice : voices)
    {
        voice.volume.Advance(seconds);
        voice.pitch.Advance(seconds);
        voice.lfoTime += seconds;
    }
    std::erase_if(voices, [](const Voice &voice) {
        return voice.volume.stage == Envelope::OVER && voice.left + voice.right < 1e-5;
    });
}

/* Adds a voice for at most one step. Returns whether its sample goes on. */
bool Player::State::Mix(Voice &voice, float *out, int frames)
{
    const Channel &channel = channels[voice.channel];
    const double turn = voice.lfoTime - voice.lfoDelay;
    const double lfo = turn > 0 ? sin(2 * PI * voice.lfoFrequency * turn) : 0;
    const double wheel = channel.modulation / 127.0;
    const double cents = voice.cents + (channel.wheel - 0x2000) / 8192.0 * channel.bendRange * 100 +
                         voice.pitch.value * voice.egPitch + lfo * (voice.lfoPitch + wheel * voice.wheelPitch);
    const double speed = pow(2, cents / 1200) * voice.wave->rate / RATE;

    double gain = 0;
    if (voice.volume.stage != Envelope::OVER)
        gain = bank.level * voice.gain * pow(channel.volume * channel.expression / (127.0 * 127), 2) *
               pow(10, (Decibels(voice.volume) + lfo * (voice.lfoVolume + wheel * voice.wheelVolume)) / 20);
    const double pan = std::clamp((channel.pan - 64) / 127.0 + voice.pan + 0.5, 0.0, 1.0) * PI / 2;
    const double left = gain * cos(pan), right = gain * sin(pan);
    if (!voice.started)
    {
        voice.left = left;
        voice.right = right;
        voice.started = true;
    }
    const double leftStep = (left - voice.left) / STEP, rightStep = (right - voice.right) / STEP;

    const std::vector<float> &samples = voice.wave->samples;
    const Wave &settings = *voice.settings;
    const size_t loopEnd = (size_t)settings.loopStart + settings.loopLength;
    const bool loops = settings.loopLength && loopEnd <= samples.size();
    const size_t end = loops ? loopEnd : samples.size();
    for (int i = 0; i < frames; i++)
    {
        if (voice.position >= (double)end)
        {
            if (!loops)
                return false;
            voice.position = settings.loopStart + fmod(voice.position - settings.loopStart, settings.loopLength);
        }
        const size_t place = (size_t)voice.position;
        const float part = (float)(voice.position - (double)place);
        const size_t after = place + 1 < end ? place + 1 : loops ? settings.loopStart : place;
        const float sample = samples[place] + (samples[after] - samples[place]) * part;
        out[2 * i] += sample * (float)voice.left;
        out[2 * i + 1] += sample * (float)voice.right;
        voice.left += leftStep;
        voice.right += rightStep;
        voice.position += speed;
    }
    return true;
}

Player::Player(const Bank &bank, Tune tune) : m_state(new State(bank, std::move(tune))) {}
Player::~Player() = default;

/* Plays half a second of piano, bass and drums and sets the level by how loud they are. */
void Bank::FindLevel()
{
    Tune tune;
    tune.events = {
        { 0, 0xc0, 0, 0 }, { 0, 0x90, 60, 100 }, { 0, 0x90, 64, 100 }, { 0, 0x90, 67, 100 },
        { 0, 0xc1, 33, 0 }, { 0, 0x91, 36, 100 }, { 0, 0x99, 36, 100 }, { 0.25, 0x99, 38, 100 },
    };
    tune.length = 0.5;
    level = 0.1;                    /* low, so that nothing is limited */
    std::vector<int16_t> sound(Player::RATE);
    Player(*this, std::move(tune)).Render(sound.data(), Player::RATE / 2);
    double sum = 0;
    for (const int16_t sample : sound)
        sum += sample / 32768.0 * sample / 32768.0;
    const double loud = sqrt(sum / (double)sound.size());
    level = loud > 0 ? std::clamp(level * USUAL_LEVEL / loud, 0.1, 4.0) : 0.5;
}

/* Straight up to three quarters, then bent so that it never passes 1 */
static float Limit(float value)
{
    const float size = fabsf(value), bend = 0.75f;
    return size <= bend ? value : copysignf(bend + (1 - bend) * tanhf((size - bend) / (1 - bend)), value);
}

void Player::Render(int16_t *out, int frames)
{
    State &state = *m_state;
    while (frames > 0)
    {
        if (state.untilStep == 0)
        {
            state.Advance((double)STEP / RATE);
            while (state.next < state.tune.events.size() && state.tune.events[state.next].time <= state.time)
                state.Do(state.tune.events[state.next++]);
            state.untilStep = STEP;
        }
        const int count = std::min(frames, state.untilStep);
        float mix[2 * STEP] = {};
        std::erase_if(state.voices, [&](Voice &voice) { return !state.Mix(voice, mix, count); });
        for (int i = 0; i < 2 * count; i++)
            out[i] = (int16_t)lrintf(Limit(mix[i]) * 32767);
        out += 2 * count;
        frames -= count;
        state.untilStep -= count;
        state.time += (double)count / RATE;
    }
}

bool Player::IsOver() const
{
    const double after = m_state->time - m_state->tune.length;
    return after >= LAST_WAIT || (after >= 0 && m_state->voices.empty());
}

}
