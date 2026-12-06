#ifndef AOC26_DEC05
#define AOC26_DEC05

#include <iostream>
#include <fstream>
#include <sstream>
#include <iterator>
#include <vector>
#include <set>
#include <cstdint>

using namespace std;

enum operation_type {INSERT, MULT, DIV, SUBS, OCT, BKSP};

struct operation {
    operation_type op;
    int64_t n1 = 0;
    int64_t n2 = 0;
};

bool to_int(string_view s, int64_t &out);
bool parse_op(string_view tok, operation &op);
bool parse_input(vector<operation> &input);
int64_t apply_op(const operation &op, int64_t num);
int64_t subs(const int64_t num, const int64_t from, const int64_t to);
int64_t octal(const int64_t num);

#endif