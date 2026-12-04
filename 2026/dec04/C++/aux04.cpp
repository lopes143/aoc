#include "dec04.hpp"

bool parse_input(vector<string> &input) {
    ifstream file("../input.txt");
    if (!file) return false;

    string line;
    while (getline(file, line)) {
        input.push_back(line);
    }

    return true;
}

bool parse_input(string &input) {
    ifstream file("../input.txt");
    if (!file) return false;

    string line;
    while (getline(file, line)) {
        input += line;
    }

    return true;
}