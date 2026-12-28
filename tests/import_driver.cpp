/* Runs the launcher's import code for test_launcher.py. */
#include <fstream>
#include <iostream>
#include <iterator>

#include "../windows/launcher/import.h"

int main(int count, char **arguments)
{
    const auto progress = [](double) { return true; };
    try
    {
        const std::string command = arguments[1];
        std::ifstream list(arguments[2]);
        const auto files = importer::ReadFileList({std::istreambuf_iterator<char>(list), {}});
        if (command == "import" && count == 5)
            importer::ImportGame(arguments[3], arguments[4], files, progress);
        else if (command == "check")
            std::cout << (importer::CheckGame(arguments[3], files, progress) ? "good" : "bad");
        else if (command == "copy" && count == 5)
            importer::CopyGame(arguments[3], arguments[4], progress);
        else if (command == "complete" && count == 5)
            importer::CompleteProgram(arguments[3], arguments[4]);
        return 0;
    }
    catch (const importer::Problem &problem)
    {
        std::cout << problem.what();
        return 1;
    }
}
