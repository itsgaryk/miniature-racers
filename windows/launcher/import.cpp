#include "import.h"

#include <zlib.h>

#include <algorithm>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <map>
#include <memory>
#include <optional>
#include <sstream>

namespace fs = std::filesystem;

namespace importer
{

/* ------------------------------------------------------------------------------------------ */
/* Files and numbers                                                                          */
/* ------------------------------------------------------------------------------------------ */

static uint32_t Number(const std::string &data, size_t at, int bytes = 4)
{
    if (at + bytes > data.size())
        throw Problem("The file is damaged: it ends too early.");
    uint32_t value = 0;
    for (int i = bytes - 1; i >= 0; i--)
        value = value << 8 | (unsigned char)data[at + i];
    return value;
}

static std::string Upper(std::string text)
{
    for (char &c : text)
        if (c >= 'a' && c <= 'z')
            c -= 32;
    return text;
}

/* The extension in capitals. */
static std::string Kind(const fs::path &path)
{
    const auto kind = path.extension().u8string();
    return Upper(std::string(kind.begin(), kind.end()));
}

static std::optional<std::string> ReadWhole(const fs::path &path)
{
    std::ifstream file(path, std::ios::binary);
    if (!file)
        return std::nullopt;
    std::ostringstream data;
    data << file.rdbuf();
    return data.str();
}

static void WriteWhole(const fs::path &path, const std::string &data)
{
    std::error_code error;
    fs::create_directories(path.parent_path(), error);
    std::ofstream file(path, std::ios::binary | std::ios::trunc);
    file.write(data.data(), data.size());
    file.close();
    if (!file)
        throw Problem("A file could not be written. The disk may be full, or the game may still be running.");
}

std::string Sha1(const std::string &data)
{
    uint32_t h[5] = {0x67452301, 0xefcdab89, 0x98badcfe, 0x10325476, 0xc3d2e1f0};
    const auto turn = [](uint32_t value, int bits) { return value << bits | value >> (32 - bits); };
    const auto block = [&](const unsigned char *p) {
        uint32_t w[80];
        for (int i = 0; i < 16; i++)
            w[i] = (uint32_t)p[i * 4] << 24 | p[i * 4 + 1] << 16 | p[i * 4 + 2] << 8 | p[i * 4 + 3];
        for (int i = 16; i < 80; i++)
            w[i] = turn(w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16], 1);
        uint32_t a = h[0], b = h[1], c = h[2], d = h[3], e = h[4];
        for (int i = 0; i < 80; i++)
        {
            const uint32_t mix = i < 20   ? ((b & c) | (~b & d)) + 0x5a827999
                                 : i < 40 ? (b ^ c ^ d) + 0x6ed9eba1
                                 : i < 60 ? ((b & c) | (b & d) | (c & d)) + 0x8f1bbcdc
                                          : (b ^ c ^ d) + 0xca62c1d6;
            const uint32_t next = turn(a, 5) + mix + e + w[i];
            e = d;
            d = c;
            c = turn(b, 30);
            b = a;
            a = next;
        }
        h[0] += a;
        h[1] += b;
        h[2] += c;
        h[3] += d;
        h[4] += e;
    };
    const auto *bytes = (const unsigned char *)data.data();
    size_t at = 0;
    for (; at + 64 <= data.size(); at += 64)
        block(bytes + at);
    unsigned char last[128] = {};
    const size_t left = data.size() - at, length = left < 56 ? 64 : 128;
    memcpy(last, bytes + at, left);
    last[left] = 0x80;
    for (int i = 0; i < 8; i++)
        last[length - 1 - i] = (unsigned char)((uint64_t)data.size() * 8 >> (i * 8));
    for (size_t i = 0; i < length; i += 64)
        block(last + i);
    std::string text;
    for (uint32_t value : h)
        for (int i = 28; i >= 0; i -= 4)
            text += "0123456789abcdef"[value >> i & 15];
    return text;
}

std::vector<GameFile> ReadFileList(const std::string &csv)
{
    std::vector<GameFile> files;
    std::istringstream lines(csv);
    std::string line, size;
    std::getline(lines, line);      /* the names of the columns */
    while (std::getline(lines, line))
    {
        while (!line.empty() && (line.back() == '\r' || line.back() == ' '))
            line.pop_back();
        std::istringstream fields(line);
        GameFile file;
        if (std::getline(fields, file.source, ',') && std::getline(fields, file.target, ',') &&
            std::getline(fields, size, ',') && std::getline(fields, file.sha1))
        {
            file.size = std::stoul(size);
            files.push_back(file);
        }
    }
    return files;
}

/* ------------------------------------------------------------------------------------------ */
/* The player's copy                                                                          */
/* ------------------------------------------------------------------------------------------ */

struct Source
{
    virtual ~Source() = default;
    /* The contents of a file by its path on the disc, in capitals. */
    virtual std::optional<std::string> Read(const std::string &name) = 0;
};

/* A disc in the drive, or a folder copied from one. */
struct FolderSource : Source
{
    std::map<std::string, fs::path> files;

    explicit FolderSource(const fs::path &folder)
    {
        for (const auto &entry :
             fs::recursive_directory_iterator(folder, fs::directory_options::skip_permission_denied))
            if (entry.is_regular_file())
            {
                const auto name = entry.path().lexically_relative(folder).generic_u8string();
                files[Upper(std::string(name.begin(), name.end()))] = entry.path();
            }
    }
    std::optional<std::string> Read(const std::string &name) override
    {
        const auto found = files.find(name);
        return found == files.end() ? std::nullopt : ReadWhole(found->second);
    }
};

static const size_t SECTOR_DATA = 2048;
static const size_t RAW_SECTOR = 2352;
static const size_t VOLUME_SECTOR = 16;     /* describes the disc */
static const size_t START_SIZE = (VOLUME_SECTOR + 1) * RAW_SECTOR;

/* How a disc image stores its sectors. */
struct Layout
{
    size_t sector = 0, offset = 0;
    uint32_t sectors = 0;           /* in the data track */
};

/* Finds the layout from the first START_SIZE bytes, or nothing if this is not a disc with files. */
static std::optional<Layout> FindLayout(const std::string &start)
{
    static const std::string SYNC("\0\xff\xff\xff\xff\xff\xff\xff\xff\xff\xff\0", 12);
    Layout layout;
    layout.sector = SECTOR_DATA;
    if (start.size() > 15 && start.compare(0, SYNC.size(), SYNC) == 0)
    {
        layout.sector = RAW_SECTOR;
        layout.offset = start[15] == 1 ? 16 : 24;       /* mode 1, or mode 2 form 1 */
    }
    const size_t volume = VOLUME_SECTOR * layout.sector + layout.offset;
    if (start.size() < volume + SECTOR_DATA || start.compare(volume, 6, "\x01" "CD001"))
        return std::nullopt;
    layout.sectors = Number(start, volume + 80);
    return layout;
}

struct DiscSource : Source
{
    struct Extent
    {
        uint32_t sector, size;
    };
    std::ifstream image;
    Layout layout;
    std::map<std::string, Extent> files;

    DiscSource(const fs::path &path, const Layout &layout) : image(path, std::ios::binary), layout(layout)
    {
        const std::string volume = ReadExtent({VOLUME_SECTOR, SECTOR_DATA});
        List({Number(volume, 158), Number(volume, 166)}, "", 0);
    }

    std::string ReadExtent(Extent extent)
    {
        if (extent.sector > layout.sectors || extent.size / SECTOR_DATA > layout.sectors)
            throw Problem("The disc image is damaged.");
        std::string data(extent.size, '\0');
        uint32_t sector = extent.sector;
        for (size_t done = 0; done < data.size(); done += SECTOR_DATA, sector++)
        {
            image.seekg((std::streamoff)sector * layout.sector + layout.offset);
            image.read(&data[done], std::min(SECTOR_DATA, data.size() - done));
        }
        if (!image)
            throw Problem("The disc image is cut short.");
        return data;
    }

    void List(Extent extent, const std::string &prefix, int depth)
    {
        if (depth > 8)
            throw Problem("The disc image is damaged.");
        const std::string data = ReadExtent(extent);
        for (size_t at = 0; at < data.size();)
        {
            const size_t length = Number(data, at, 1);
            if (length == 0)        /* records do not cross sectors, so go to the next one */
            {
                at = (at / SECTOR_DATA + 1) * SECTOR_DATA;
                continue;
            }
            const std::string record = data.substr(at, length);
            at += length;
            const Extent file = {Number(record, 2), Number(record, 10)};
            const size_t nameLength = Number(record, 32, 1);
            std::string name = record.substr(33, nameLength);
            if (name.size() == 1 && (unsigned char)name[0] < 2)     /* this folder and its parent */
                continue;
            name = Upper(prefix + name.substr(0, name.find(';')));
            if (record[25] & 2)
                List(file, name + "/", depth + 1);
            else
                files[name] = file;
        }
    }

    std::optional<std::string> Read(const std::string &name) override
    {
        const auto found = files.find(name);
        if (found == files.end())
            return std::nullopt;
        return ReadExtent(found->second);
    }
};

static std::unique_ptr<Source> OpenImage(const fs::path &path)
{
    std::ifstream file(path, std::ios::binary);
    std::string start(START_SIZE, '\0');
    file.read(start.data(), start.size());
    start.resize(file.gcount());
    const auto layout = FindLayout(start);
    if (!layout)
        return nullptr;
    return std::make_unique<DiscSource>(path, *layout);
}

static bool IsImage(const std::string &kind)
{
    return kind == ".IMG" || kind == ".BIN" || kind == ".ISO";
}

/* -- zip files -- */

static const char DAMAGED_ZIP[] = "The zip file is damaged or incomplete.";
static const uint32_t IN_ZIP64 = 0xffffffff;    /* the real number is elsewhere: larger than 4 GB */

struct ZipEntry
{
    std::string name;
    uint32_t method, packed, size, header;
};

static std::vector<ZipEntry> ReadZipEntries(std::ifstream &file)
{
    file.seekg(0, std::ios::end);
    const std::streamoff length = file.tellg();
    std::string tail(std::min<std::streamoff>(std::max<std::streamoff>(length, 0), 22 + 65535), '\0');
    file.seekg(length - (std::streamoff)tail.size());
    file.read(tail.data(), tail.size());
    const size_t end = tail.rfind("PK\5\6");
    if (!file || end == std::string::npos)
        throw Problem(DAMAGED_ZIP);
    const uint32_t size = Number(tail, end + 12);
    if (size > length)
        throw Problem(DAMAGED_ZIP);
    std::string table(size, '\0');
    file.seekg(Number(tail, end + 16));
    if (!file.read(table.data(), table.size()))
        throw Problem(DAMAGED_ZIP);

    std::vector<ZipEntry> entries;
    for (size_t at = 0; at + 46 <= table.size() && table.compare(at, 4, "PK\1\2") == 0;)
    {
        const size_t name = Number(table, at + 28, 2);
        const ZipEntry entry = {table.substr(at + 46, name), Number(table, at + 10, 2), Number(table, at + 20),
                                Number(table, at + 24), Number(table, at + 42)};
        if (Number(table, at + 8, 2) & 1)
            throw Problem("The zip file has a password. Extract it first, then choose the disc image.");
        if (entry.packed != IN_ZIP64 && entry.size != IN_ZIP64 && entry.header != IN_ZIP64)
            entries.push_back(entry);
        at += 46 + name + Number(table, at + 30, 2) + Number(table, at + 32, 2);
    }
    return entries;
}

/* Receives a disc image from the start and keeps only its data track: the music behind it is not
   needed. */
struct DataTrack
{
    const fs::path &target;
    const Progress &progress;
    std::ofstream image = {};
    std::string start = {};
    uint64_t written = 0, wanted = 0;

    /* Returns whether more is needed. */
    bool Take(const char *data, size_t size)
    {
        if (!wanted)
        {
            start.append(data, size);
            if (start.size() < START_SIZE)
                return true;
            const auto layout = FindLayout(start);
            if (!layout)
                return false;
            wanted = std::max<uint64_t>((uint64_t)layout->sectors * layout->sector, 1);
            image.open(target, std::ios::binary | std::ios::trunc);
            data = start.data();
            size = start.size();
        }
        size = std::min<uint64_t>(size, wanted - written);
        image.write(data, size);
        written += size;
        if (!image)
            throw Problem("The disc image could not be unpacked. The disk may be full: this needs about 1 GB.");
        if (!progress((double)written / wanted))
            throw Cancelled();
        return written < wanted;
    }
};

/* Returns false if the entry is not a disc image with files. */
static bool UnpackImage(std::ifstream &file, const ZipEntry &entry, const fs::path &target, const Progress &progress)
{
    std::string header(30, '\0');
    file.clear();
    file.seekg(entry.header);
    if (!file.read(header.data(), header.size()) || header.compare(0, 4, "PK\3\4"))
        throw Problem(DAMAGED_ZIP);
    file.seekg(Number(header, 26, 2) + Number(header, 28, 2), std::ios::cur);
    if (entry.method != 0 && entry.method != Z_DEFLATED)
        throw Problem("This zip file is packed in an unusual way. Extract it first, then choose the disc image.");

    struct Inflater
    {
        z_stream stream = {};
        Inflater() { inflateInit2(&stream, -MAX_WBITS); }
        ~Inflater() { inflateEnd(&stream); }
    } inflater;
    z_stream &stream = inflater.stream;
    DataTrack track{target, progress};
    std::vector<char> input(1 << 18), output(1 << 20);
    uint32_t left = entry.packed;
    bool more = true;
    while (more && left)
    {
        const uint32_t size = std::min<uint32_t>(left, input.size());
        if (!file.read(input.data(), size))
            throw Problem(DAMAGED_ZIP);
        left -= size;
        if (entry.method == 0)
        {
            more = track.Take(input.data(), size);
            continue;
        }
        stream.next_in = (Bytef *)input.data();
        stream.avail_in = size;
        do
        {
            stream.next_out = (Bytef *)output.data();
            stream.avail_out = output.size();
            const int result = inflate(&stream, Z_NO_FLUSH);
            if (result != Z_OK && result != Z_STREAM_END && result != Z_BUF_ERROR)
                throw Problem(DAMAGED_ZIP);
            more = track.Take(output.data(), output.size() - stream.avail_out) && result != Z_STREAM_END;
        } while (more && stream.avail_out == 0);
    }
    if (track.written < track.wanted)
        throw Problem("The disc image in the zip file is cut short.");
    track.image.close();
    return track.wanted != 0;
}

/* -- any of them -- */

/* The names of the images that a cue sheet lists. They lie beside it. */
static std::vector<fs::path> ImagesInCue(const fs::path &cue)
{
    std::vector<fs::path> images;
    std::istringstream lines(ReadWhole(cue).value_or(""));
    std::string line;
    while (std::getline(lines, line))
    {
        const std::string upper = Upper(line);
        const size_t start = upper.find("FILE "), end = upper.rfind(" BINARY");
        if (start == std::string::npos || end == std::string::npos || end < start + 5)
            continue;
        std::string name = line.substr(start + 5, end - start - 5);
        std::erase(name, '"');
        name = name.substr(name.find_last_of("\\/") + 1);
        images.push_back(cue.parent_path() / fs::path(std::u8string(name.begin(), name.end())));
    }
    return images;
}

static const char NOT_THE_GAME[] = "This is not a disc of Micro Machines V3. Choose the disc image (.cue, .img, .bin "
                                   "or .iso), a zip of it, or any file on the disc itself.";

static std::unique_ptr<Source> OpenSource(const fs::path &path, const fs::path &unpacked, const Progress &progress)
{
    std::error_code error;
    if (fs::is_directory(path, error))
        return std::make_unique<FolderSource>(path);
    const std::string kind = Kind(path);
    if (kind == ".ZIP")
    {
        std::ifstream file(path, std::ios::binary);
        for (const ZipEntry &entry : ReadZipEntries(file))
            if (IsImage(Kind(fs::path(entry.name))) && UnpackImage(file, entry, unpacked, progress))
                return OpenImage(unpacked);
        throw Problem("There is no disc image in this zip file.");
    }
    if (kind == ".CUE")
    {
        for (const fs::path &image : ImagesInCue(path))
            if (auto source = OpenImage(image))
                return source;
        throw Problem("The disc image that belongs to this .cue file is not beside it, or is damaged.");
    }
    if (IsImage(kind))
        if (auto source = OpenImage(path))
            return source;
    /* A file on the disc, some of which end in .BIN too: look for the disc's folder around it. */
    fs::path folder = path.parent_path();
    for (int i = 0; i < 4; i++, folder = folder.parent_path())
        for (const char *levels : {"LEVELS", "levels", "Levels"})
            if (fs::is_directory(folder / levels, error))
                return std::make_unique<FolderSource>(folder);
    throw Problem(NOT_THE_GAME);
}

/* ------------------------------------------------------------------------------------------ */
/* Import and check                                                                           */
/* ------------------------------------------------------------------------------------------ */

static double TotalSize(const std::vector<GameFile> &files)
{
    double total = 0;
    for (const GameFile &file : files)
        total += file.size;
    return total;
}

void ImportGame(const fs::path &path, const fs::path &folder, const std::vector<GameFile> &files,
                const Progress &progress)
{
    struct Temporary
    {
        fs::path path;
        ~Temporary()
        {
            std::error_code ignored;
            fs::remove(path, ignored);
        }
    } unpacked{folder / "import.tmp"};      /* comes before the source, which has it open */
    std::error_code error;
    fs::create_directories(folder, error);

    const double unpacking = Kind(path) == ".ZIP" ? 0.7 : 0.0;
    const auto source = OpenSource(path, unpacked.path, [&](double part) { return progress(part * unpacking); });
    if (!source)
        throw Problem(NOT_THE_GAME);
    const double total = TotalSize(files);
    double done = 0;
    size_t missing = 0, different = 0;
    std::string example;
    for (const GameFile &file : files)
    {
        const auto data = source->Read(file.source);
        if (data && data->size() == file.size && Sha1(*data) == file.sha1)
            WriteWhole(folder / file.target, *data);
        else
        {
            (data ? different : missing)++;
            if (example.empty())
                example = file.source;
        }
        done += file.size;
        if (!progress(unpacking + (1 - unpacking) * done / total))
            throw Cancelled();
    }
    if (missing == files.size())
        throw Problem(NOT_THE_GAME);
    if (missing || different)
        throw Problem(std::to_string(missing + different) + " of " + std::to_string(files.size()) +
                      " files are missing or differ from the English disc (the first is " + example +
                      "). Only the English version works for now.");
}

bool CheckGame(const fs::path &folder, const std::vector<GameFile> &files, const Progress &progress)
{
    std::error_code error;
    for (const GameFile &file : files)
        if (fs::file_size(folder / file.target, error) != file.size || error)
            return false;
    const double total = TotalSize(files);
    double done = 0;
    for (const GameFile &file : files)
    {
        const auto data = ReadWhole(folder / file.target);
        if (!data || Sha1(*data) != file.sha1)
            return false;
        done += file.size;
        if (!progress(done / total))
            throw Cancelled();
    }
    return true;
}

void CopyGame(const fs::path &from, const fs::path &to, const Progress &progress)
{
    std::vector<std::pair<int, fs::path>> files;    /* the player's own files are in the first group */
    for (const auto &entry : fs::recursive_directory_iterator(from))
    {
        const fs::path name = entry.path().lexically_relative(from);
        if (entry.is_regular_file() && name != "import.tmp" && name != "mm3.log")
            files.push_back({name == "micro.eng" ? 2 : name.has_parent_path() ? 1 : 0, name});
    }
    std::sort(files.begin(), files.end());
    for (size_t i = 0; i < files.size(); i++)
    {
        if (!progress((double)i / files.size()))
            throw Cancelled();
        const auto data = ReadWhole(from / files[i].second);
        if (!data)
            throw Problem("A file of the earlier game could not be read. Close the game if it is still running.");
        WriteWhole(to / files[i].second, *data);
    }
}

/* ------------------------------------------------------------------------------------------ */
/* The program                                                                                */
/* ------------------------------------------------------------------------------------------ */

static void WriteIfChanged(const fs::path &path, const std::string &data)
{
    const auto present = ReadWhole(path);
    if (!present || *present != data)
        WriteWhole(path, data);
}

/* tools/release.py describes and writes micro.fill. */
static std::string Fill(std::string program, const std::string &fill, const std::string &original)
{
    static const std::string MAGIC("MRFILL1\0", 8);
    const Problem damaged("Files of the launcher are damaged. Extract the whole zip again.");
    if (fill.compare(0, MAGIC.size(), MAGIC))
        throw damaged;
    size_t at = MAGIC.size() + 20;
    uint32_t left = Number(fill, at);
    for (at += 4; left; left--, at += 12)
    {
        const uint32_t place = Number(fill, at), source = Number(fill, at + 4), size = Number(fill, at + 8);
        if ((uint64_t)place + size > program.size() || (uint64_t)source + size > original.size())
            throw damaged;
        program.replace(place, size, original, source, size);
    }
    left = Number(fill, at);
    for (at += 4; left; left--, at += 5)
    {
        const uint32_t place = Number(fill, at);
        if (place >= program.size())
            throw damaged;
        program[place] = (char)Number(fill, at + 4, 1);
    }
    std::string sha1;
    for (size_t i = MAGIC.size(); i < MAGIC.size() + 20; i++)
        for (int shift : {4, 0})
            sha1 += "0123456789abcdef"[(unsigned char)fill[i] >> shift & 15];
    if (Sha1(program) != sha1)
        throw damaged;
    return program;
}

void CheckParts(const fs::path &parts)
{
    std::error_code error;
    for (const char *name : {"micro.part", "micro.fill", "ddraw.dll"})
        if (!fs::exists(parts / name, error))
            throw Problem("Files of the launcher are missing. Extract the whole zip, then start the launcher again.");
}

void CompleteProgram(const fs::path &parts, const fs::path &folder)
{
    CheckParts(parts);
    const auto part = ReadWhole(parts / "micro.part"), fill = ReadWhole(parts / "micro.fill"),
               display = ReadWhole(parts / "ddraw.dll"), original = ReadWhole(folder / "micro.eng");
    if (!part || !fill || !display)
        throw Problem("Files of the launcher could not be read. Extract the whole zip again.");
    if (!original)
        throw Problem("micro.eng is missing from the game's folder. Import the game again.");
    WriteIfChanged(folder / "micro.exe", Fill(*part, *fill, *original));
    WriteIfChanged(folder / "ddraw.dll", *display);
    std::error_code error;
    for (const auto &entry : fs::directory_iterator(parts / "characters", error))
        if (entry.path().extension() == ".model")
        {
            const auto model = ReadWhole(entry.path());
            if (!model)
                throw Problem("Files of the launcher could not be read. Extract the whole zip again.");
            WriteIfChanged(folder / "characters" / entry.path().filename(), *model);
        }
}

}
