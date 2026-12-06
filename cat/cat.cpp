#include <iostream>
#include <fstream>
#include <string>
#include <filesystem>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cout << "No path to file" << '\n';
        return 1;
    }

    for (size_t i = 1; i < argc; ++i) {
        std::string path = argv[i];
        bool fileExist = std::filesystem::exists(path);

        if (!fileExist) {
            std::cout << "File '" << path << "' not exist" << '\n';
            continue;
        }

        std::ifstream file(path);
        std::string content;

        while (file >> content) {
            std::cout << content << '\n';
        }

        file.close();
    }
}