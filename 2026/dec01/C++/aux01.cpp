#include "dec01.hpp"

bool parse_input(vector<int32_t> &orders) {
    ifstream file("../input.txt");
    if (!file) return false;

    uint32_t tmp;

    while (file >> tmp) {
        orders.push_back(tmp);
    }
    file.close();
    return true;
}