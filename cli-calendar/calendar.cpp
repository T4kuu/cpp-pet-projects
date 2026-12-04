#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

void print_centered(const std::string& text, int width) {
    int padding = std::max(0, width - static_cast<int>(text.length())) / 2;

    std::cout << std::string(padding, ' ')
              << text << '\n';
}

int main() {
    int year = 2026;
    bool leap_year;
    std::vector<int> months;
    std::vector<std::string> months_name = {"January", "February", "March", "April", "May", "June", "July", "August", "September", "October", "November", "December"};
    months.reserve(12);

    if ((year % 100 != 0 && year % 4 == 0) || (year % 100 == 0 && year % 400 == 0)) {
        leap_year = true;
    } else {
        leap_year = false;
    }

    for (int i = 1; i < 13; ++i) {
        if (i < 8 && i != 2) {
            if (i % 2 == 0) {
                months.push_back(30);
            } else {
                months.push_back(31);
            }
        } else if (i >= 8) {
            if (i % 2 != 0) {
                months.push_back(30);
            } else {
                months.push_back(31);
            }
        } else {
            if (leap_year) {
                months.push_back(29);
            } else {
                months.push_back(28);
            }
        }
    }
    
    int month_index = 0;
    for (int month : months) {
        // std::cout << std::setw(20) << months_name[month_index] << '\n';
        print_centered(months_name[month_index], 20);
        ++month_index;

        for (int i = 1; i < month + 1; ++i) {
            if (i < 10) {
                std::cout << ' ';
            }
            
            std::cout << i;

            if (i % 7 != 0) {
                std::cout << ' ';
            }

            if (i % 7 == 0 && i != month) {
                std::cout << '\n';
            }
        }

        std::cout << '\n';
    }
}