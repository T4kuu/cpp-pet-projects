#include <iostream>
#include <fstream>
#include <filesystem>
#include <string>
#include <vector>
#include <iterator>
#include <iomanip>
#include <algorithm>
#include <cctype>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cout << "No path to file" << '\n';
        return 1;
    }

    std::string path = argv[1];
    bool fileExist = std::filesystem::exists(path);

    if (!fileExist) {
        std::cout << "File '" << path << "' not exist" << '\n';
        return 1;
    }

    std::ifstream file(path, std::ios::binary);

    std::vector<unsigned char> bytes((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());

    std::cout << "Offset" << std::setw(15) << "Hexadecimal" << std::setw(54) << "ASCII" << '\n';
    std::cout << std::setw(76) << std::setfill('-') << '\n';

    for (size_t i = 0; i < bytes.size(); i += 16) {
        auto start = bytes.begin() + i;
        auto end = bytes.begin() + std::min(i + 16, bytes.size());

        std::vector<unsigned char> bytes_chunk(start, end);

        std::cout << std::setw(8) << std::setfill('0') << std::hex << i << "  ";

        for (auto c : bytes_chunk) {
            std::cout << std::setw(2) << std::setfill('0') << std::hex << static_cast<int>(c) << ' ';
        }

        if (bytes_chunk.size() < 16) {
            std::cout << std::setw(47 - (bytes_chunk.size() * 3 - 1) + 2) << std::setfill(' ');
        } else {
            std::cout << std::setw(2) << std::setfill(' ');
        }

        for (auto c : bytes_chunk) {
            if (std::isprint(c)) {
                std::cout << c;
            } else {
                std::cout << '.';
            }
        }

        std::cout << '\n';
    }

    file.close();
}