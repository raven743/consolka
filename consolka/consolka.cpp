#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <filesystem>
#include <fstream>

#define RESET   "\33[0m"
#define BLACK   "\33[30m"
#define RED     "\33[31m"
#define GREEN   "\33[32m"
#define YELLOW  "\33[33m"
#define BLUE    "\33[34m" 
#define MAGENTA "\33[35m"
#define CYAN    "\33[36m"
#define WHITE   "\33[37m"
#define BOLD    "\33[1m"

#define BG_BLACK   "\33[40m"
#define BG_RED     "\33[41m"
#define BG_GREEN   "\33[42m"
#define BG_YELLOW  "\33[43m"
#define BG_BLUE    "\33[44m"
#define BG_MAGENTA "\33[45m"
#define BG_CYAN    "\33[46m"
#define BG_WHITE   "\33[47m"

enum Command
{
    HELP, CREATE, REPLACE, SHOW, PWD, CD, DELETE, WRITE, EXIT, UNKNOW
};

std::vector<std::string>
    splitCommand(const std::string& command)
{
    std::vector<std::string> words;
    std::string word;
    std::istringstream iss(command);

    while (iss >> word)
    {
        words.push_back(word);

    }
    return words;
}

Command getCommandfromString(const std::string cmdStr)
{
    if (cmdStr == "help") return Command::HELP;
    if (cmdStr == "pwd") return Command::PWD;
    if (cmdStr == "exit") return Command::EXIT;
    if (cmdStr == "create") return Command::CREATE;
    if (cmdStr == "show") return Command::SHOW;
    if (cmdStr == "cd") return Command::CD;
    if (cmdStr == "delete") return Command::DELETE;
    if (cmdStr == "write") return Command::WRITE;
    if (cmdStr == "replace") return Command::REPLACE;
    return Command::UNKNOW;
}

void PrintCommandList()
{
    std::cout << "Available CMD command list: \n";
    std::cout << "help " << YELLOW << "- command list.\n" << RESET;
    std::cout << "pwd " << YELLOW << "- show the current folder." << RESET;
    std::cout << "write [New text document name] " << YELLOW << "- create a text document.\n" << RESET;
    std::cout << "create [New folder name] " << YELLOW << "- create a new folder.\n" << RESET;
    std::cout << "replace [Folder/Text file names] [Pathway] " << YELLOW << "- replace an object from one catalog to another.\n" << RESET;
    std::cout << "delete [Folder/Text file names] " << YELLOW << "- delete the object.\n" << RESET;
    std::cout << "show " << YELLOW << "- show the file insides.\n" << RESET;
    std::cout << "cd [folder] " << YELLOW << "- changes the current folder.\n" << RESET;
    std::cout << "exit " << YELLOW << "- exit the CMD.\n" << RESET;
}

namespace fs = std::filesystem;
int main()
{
    setlocale(LC_ALL, "");
    fs::path currentPath = fs::current_path();
    std::string input;
    std::cout << "\n\n\n";
    std::cout << WHITE;

    while (true)
    {
        std::cout << "\n=>";
        std::getline(std::cin, input);

        if (input.empty()) return 0;

        fs::path newPath;

        std::vector < std::string > cmd = splitCommand(input);
        Command cmdId = getCommandfromString(cmd[0]);
        switch (cmdId)
        {
        case Command::PWD:
            std::cout << currentPath.string() << RESET << std::endl;
            break;
        case Command::EXIT:
            std::cout << BOLD << "Work done!" << RESET << std::endl;
            return 0;
            break;
        case Command::HELP:
            PrintCommandList();
            break;
        case Command::CD:
        {
            if (cmd.size() < 2)
            {
                std::cout << RED << "Missed the folder name.\n" << RESET;
                break;
            }
            if (cmd[1] == "..")
            {
                currentPath = currentPath.parent_path();
                break;
            }
            fs::path newPath = currentPath / cmd[1];
            if (fs::is_directory(newPath))
                currentPath = newPath;
            else
                std::cout << RED << "Folder name " << cmd[1] << " not found." << RESET;
            break;
        }
        case Command::SHOW:
            try {
                for (const auto& entry : fs::directory_iterator(currentPath))
                {
                    if (entry.is_directory())
                        std::cout << BOLD << BLUE << "[Folder]" << RESET;
                    else
                        std::cout << BLUE << "[File]" << RESET;
                    std::cout << entry.path().filename().string() << RESET << std::endl;
                }
            }
            catch (...) {
                std::cout << RED << "Failed to read the folder." << RESET;
            }
            break;
        case Command::CREATE:
        {
            if (cmd.size() < 2)
            {
                std::cout << RED << "Missed the folder name.\n" << RESET;
                break;
            }
            fs::path newDirPath = currentPath / cmd[1];

            if (fs::exists(newDirPath))
            {
                std::cout << RED << "Folder " << cmd[1] << " already exists\n" << RESET;
                break;
            }
            try {
                if (fs::create_directory(newDirPath))
                {
                    std::cout << GREEN << "Folder " << cmd[1] << " created!\n" << RESET;
                }
                else
                {
                    std::cout << RED << "Failed to create the folder: " << cmd[1] << "\n" << RESET;
                }
            }
            catch (const fs::filesystem_error& e)
            {
                std::cout << RED << "Error while folder creation: " << e.what() << RESET << std::endl;
            }
            break;
        }
        case Command::DELETE:
        {
            if (cmd.size() < 2)
            {
                std::cout << RED << "Missed the folder name\n" << RESET;
                break;
            }
            fs::path deletePath = currentPath / cmd[1];

            if (!fs::exists(deletePath))
            {
                std::cout << RED << "Folder '" << cmd[1] << "' couldn't be found.\n" << RESET;
                break;
            }
            if (fs::equivalent(deletePath, currentPath))
            {
                std::cout << RED << "Can't delete this folder.\n" << RESET;
                break;
            }
            try {
                if (!fs::is_empty(deletePath))
                {
                    std::cout << YELLOW << "Folder " << cmd[1] << " is not emptyn" << RESET;
                    std::cout << RED << "Do you wish to continue? (y/n): ";

                    std::string confirmation;
                    std::getline(std::cin, confirmation);

                    if (confirmation != "y")
                    {
                        std::cout << GREEN << "Deleted!\n" << RESET;
                        break;
                    }
                }
                if (fs::remove(deletePath))
                {
                    std::cout << GREEN << "Folder " << cmd[1] << " successfully deleted\n" << RESET;
                }
                else
                {
                    std::cout << RED << "Failed to delete the folder:" << cmd[1] << "\n" << RESET;
                }
            }
            catch (const fs::filesystem_error& e)
            {
                std::cout << RED << "Error while finding the folder: " << e.what() << RESET << std::endl;
            }
            break;
        }

        case Command::WRITE:
        {
            if (cmd.size() < 2)
            {
                std::cout << RED << "Missed the file name\n" << RESET;
                break;
            }

            fs::path filePath = currentPath / cmd[1];

            if (filePath.extension().empty())
            {
                filePath += ".txt";
            }

            bool fileExists = fs::exists(filePath);

            if (fileExists)
            {
                std::cout << YELLOW << "Redacting the existing file: " << filePath.filename() << RESET << std::endl;

                std::cout << CYAN << "\n==FILE==\n" << RESET;
                try {
                    std::ifstream readFile(filePath);
                    std::string line;
                    while (std::getline(readFile, line))
                    {
                        std::cout << line << std::endl;
                    }
                    readFile.close();
                    std::cout << CYAN << "==FILE END==\n\n" << RESET;
                }
                catch (...) {
                    std::cout << RED << "Failed to read the file.\n" << RESET;
                }
            }

            std::cout << YELLOW <<
            (fileExists ? "Type in the new text (replace the existing one):\n" : "Write the new text:\n");
            std::cout << ">> " << RESET;

            std::string content;
            std::getline(std::cin, content);

            if (content.empty())
            {
                std::cout << RED << "The file is empty, it can't be saved/updated.\n" << RESET;
                break;
            }

            try {
                std::ofstream outFile(filePath);
                outFile << content;
                outFile.close();

                if (fileExists)
                    std::cout << GREEN << "File updated!\n" << RESET;
                else
                    std::cout << GREEN << "File created!\n" << RESET;
            }
            catch (const std::exception& e)
            {
                std::cout << RED << "Saving error: " << e.what() << RESET << std::endl;
            }
            break;
        }

        case Command::REPLACE:
        {
            if (cmd.size() < 3) {
                std::cout << "replace [object] [pathway]\n";
                break;
            }

            fs::path src = currentPath / cmd[1];

            std::string d = cmd[2];
            fs::path dst;
            if (d.size() == 2 && d[1] == ':') dst = d + "\\";
            else if (d.size() == 3 && d[1] == ':' && (d[2] == '\\' || d[2] == '/')) dst = d;
            else dst = currentPath / d;

            if (!fs::exists(src) || !fs::is_directory(dst)) {
                std::cout << "Pathway error.\n";
                break;
            }

            fs::path target = dst / src.filename();

            if (fs::exists(target)) {
                std::cout << "Rewrite? (y/n): ";
                std::string ans;
                std::getline(std::cin, ans);
                if (ans != "y") break;
                fs::remove_all(target);
            }

            try {
                fs::rename(src, target);
                std::cout << "OKAY\n";
            }
            catch (...) {
                std::cout << "ERROR\n";
            }
            break;
        }        default:
            std::cout << RED << "Unknown command, try using ;help;." << RESET;
        }
    }
    return 0;
}