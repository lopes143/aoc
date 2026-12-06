#include "dec05.hpp"

vector<string> words(string const &input) {
    istringstream buffer(input);
    vector<string> ret ((istream_iterator<std::string>(buffer)),
                        istream_iterator<std::string>());
    return ret;
}

#include <charconv>
#include <string_view>

bool to_int(string_view s, int64_t &out) {
    if (s.empty()) return false;
    auto [ptr, ec] = from_chars(s.data(), s.data() + s.size(), out);
    return ec == errc{} && ptr == s.data() + s.size();  // whole token consumed
}

bool parse_op(string_view tok, operation &op) {
    if (tok.size() < 3 || tok.front() != '[' || tok.back() != ']') return false;
    tok.remove_prefix(1);
    tok.remove_suffix(1);

    if (tok == "oct")  { op.op = operation_type::OCT;  return true; }
    if (tok == "bksp") { op.op = operation_type::BKSP; return true; }

    if (auto arrow = tok.find("->"); arrow != string_view::npos) {
        op.op = operation_type::SUBS;
        return to_int(tok.substr(0, arrow), op.n1)
            && to_int(tok.substr(arrow + 2), op.n2);
    }

    char c = tok.front();
    string_view num = tok;
    if (c == '*' || c == '/') num.remove_prefix(1);
    if (!to_int(num, op.n1)) return false;

    switch (c) {
        case '*': op.op = operation_type::MULT; break;
        case '/': op.op = operation_type::DIV;  break;
        default:  op.op = operation_type::INSERT; break;
    }
    return true;
}

int64_t apply_op(const operation &op, int64_t num) {
    switch (op.op) {
        //INSERT, MULT, DIV, SUBS, OCT, BKSP
        case INSERT: return num * 10 + op.n1;
        case MULT:   return num * op.n1;
        case DIV:    return num / op.n1;
        case SUBS:   return subs(num, op.n1, op.n2);
        case OCT:    return octal(num);
        case BKSP:   return num / 10;
    }
    return num;
}

bool parse_input(vector<operation> &input) {
    ifstream file("../input.txt");
    if (!file) return false;

    string line;
    getline(file, line);

    vector<string> ops = words(line);

    for (string op : ops) {
        operation parsed{};
        if (!parse_op(op, parsed)) {
            cerr << "bad token: " << op << '\n';
            return false;
        }
        input.push_back(parsed);
    }

    return true;
}

int64_t subs(const int64_t num, const int64_t from, const int64_t to) {
    int64_t result = 0, place = 1, rest = num;
    do {
        int64_t digit = rest % 10;
        if (digit == from)
            digit = to;
        result += digit * place;
        place *= 10;
        rest /= 10;
    }
    while (rest > 0);
    return result;
}

int64_t octal(const int64_t num) {
    int64_t result = 0, place = 1, rest = num;
    do {
        result += (rest % 8) * place;
        place *= 10;
        rest /= 8;
    }
    while (rest > 0);
    return result;
}