#ifndef AOC26_DEC02
#define AOC26_DEC02

#include <iostream>
#include <fstream>
#include <cstdint>
#include <vector>
#include <algorithm>

using namespace std;

bool parse_input(vector<string> &programs);

int translate_letter_to_index(const char &letter);

string sort_program(const string &program);

#endif