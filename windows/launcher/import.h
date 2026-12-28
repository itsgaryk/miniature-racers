/*
 * Takes the game's files from the player's own copy, checks each one, and completes the program.
 * Plain C++ without Windows, so that the tests can run it anywhere.
 */
#pragma once

#include <filesystem>
#include <functional>
#include <stdexcept>
#include <string>
#include <vector>

namespace importer
{

/* Something is wrong with the player's copy or this computer. The text is for the player. */
struct Problem : std::runtime_error
{
    using std::runtime_error::runtime_error;
};

struct Cancelled : std::exception
{
};

/* Called with 0 to 1. Returns false to stop. */
using Progress = std::function<bool(double)>;

struct GameFile
{
    std::string source;     /* path on the disc */
    std::string target;     /* path in the game's folder */
    size_t size;
    std::string sha1;
};

/* Reads importer/files.csv. */
std::vector<GameFile> ReadFileList(const std::string &csv);

/* Copies the files from a disc image, a zip of one, a cue sheet, or the disc or a copy of it. */
void ImportGame(const std::filesystem::path &source, const std::filesystem::path &folder,
                const std::vector<GameFile> &files, const Progress &progress);

/* Whether all the files are in the game's folder and undamaged. */
bool CheckGame(const std::filesystem::path &folder, const std::vector<GameFile> &files, const Progress &progress);

/* Copies a game that an earlier launcher keeps in another folder, with its settings and saves.
   micro.eng comes last, so a copy that was cut short has none. */
void CopyGame(const std::filesystem::path &from, const std::filesystem::path &to, const Progress &progress);

/* Throws a Problem if the parts beside the launcher are missing, as when it runs inside its zip. */
void CheckParts(const std::filesystem::path &parts);

/* Makes micro.exe in the game's folder out of the parts beside the launcher and the player's
   MICRO.ENG, and copies ddraw.dll there, and models of the characters (windows/display/models.cpp) if
   somebody added a folder of them. Does nothing if they are up to date. */
void CompleteProgram(const std::filesystem::path &parts, const std::filesystem::path &folder);

std::string Sha1(const std::string &data);

}
