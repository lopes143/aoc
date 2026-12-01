#include "dec01.hpp"

bool parse_input(map<int32_t, int32_t> &count) {
    ifstream file("../input.txt");
    if (!file) return false;

    int32_t tmp;

    while (file >> tmp)
        count[tmp]++;

    file.close();
    return true;
}