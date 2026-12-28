/* Plays standard MIDI files with the instruments of a DLS file. Uses no Windows functions, so that
   tests/test_synth.py can run it on any computer. */
#pragma once

#include <cstddef>
#include <cstdint>
#include <memory>
#include <vector>

namespace synth
{

/* A connection between an instrument's controls, as in the DLS file */
struct Connection
{
    uint16_t source, control, destination;
    int32_t scale;
};

struct Wave
{
    std::vector<float> samples;     /* -1 to 1 */
    double rate = 0;
    int unity = 60;                 /* the key that plays it at its own rate */
    double fineTune = 0;            /* cents */
    double gain = 1;
    uint32_t loopStart = 0, loopLength = 0;     /* length 0: no loop */
};

struct Region
{
    int lowKey = 0, highKey = 127, lowVelocity = 0, highVelocity = 127;
    int group = 0;                  /* notes of one group cut each other off */
    bool overlaps = false;          /* the same key may sound twice */
    uint32_t wave = 0;
    bool ownSample = false;         /* the settings below replace the wave's */
    Wave sample;
    std::vector<Connection> articulation;
};

struct Instrument
{
    uint32_t bank = 0, program = 0;
    bool drums = false;
    std::vector<Region> regions;
};

struct Bank
{
    std::vector<Wave> waves;
    std::vector<Instrument> instruments;
    double level = 1;               /* evens out how loud different files are */

    bool Load(const uint8_t *data, size_t size);
    const Instrument *Find(bool drums, uint32_t bank, uint32_t program) const;

private:
    void FindLevel();
};

struct Event
{
    double time;                    /* seconds */
    uint8_t status, first, second;
};

struct Tune
{
    std::vector<Event> events;
    double length = 0;              /* seconds */

    bool Load(const uint8_t *data, size_t size);
};

/* Turns one tune into sound. */
class Player
{
public:
    static constexpr int RATE = 44100;

    Player(const Bank &bank, Tune tune);
    ~Player();
    /* Writes stereo samples. */
    void Render(int16_t *out, int frames);
    /* Whether the tune is over and has died away */
    bool IsOver() const;

private:
    struct State;
    std::unique_ptr<State> m_state;
};

}
