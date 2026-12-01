#include <iostream>
#include <vector>

int main() {
    int year = 2026;
    bool leap_year;
    std::vector<int> month_days;
    month_days.reserve(12);

    if ((year % 100 != 0 && year % 4 == 0) || (year % 100 == 0 && year % 400 == 0)) {
        leap_year = true;
    } else {
        leap_year = false;
    }

    for (int i = 1; i < 13; ++i) {
        if (i < 8 && i != 2) {
            if (i % 2 == 0) {
                month_days.push_back(30);
            } else {
                month_days.push_back(31);
            }
        } else if (i >= 8) {
            if (i % 2 != 0) {
                month_days.push_back(30);
            } else {
                month_days.push_back(31);
            }
        } else {
            if (leap_year) {
                month_days.push_back(29);
            } else {
                month_days.push_back(28);
            }
        }
    }


}