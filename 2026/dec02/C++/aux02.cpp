#include "dec02.hpp"

bool parse_input(vector<string> &programs) {
    ifstream file("../input.txt");
    if (!file) return false;

    string line;
    while(getline(file, line)) {
        programs.push_back(line);
    }

    return true;
}

int translate_letter_to_index(const char &letter) {
    switch (letter) {
        case 'r':
            return 6;
        case 'o':
            return 1;
        case 'y':
            return 2;
        case 'g':
            return 3;
        case 'b':
            return 4;
        case 'v':
            return 5;
        default:
            return 0;
    }
}

string sort_program(const string &program) {
    string new_program = program;
    sort(new_program.begin(), new_program.end(), 
    [](const char &a, const char &b) {
        return translate_letter_to_index(a) > translate_letter_to_index(b);
    });

    return new_program;
}