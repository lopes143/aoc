#include "dec05.hpp"

int main() {
    vector<operation> ops;
    if (!parse_input(ops)) return EXIT_FAILURE;

    set<int64_t> numbers = {0};
    set<int64_t> frontier = {0};

    while (1) {
        set<int64_t> next;

        for (const int64_t num : frontier) {
            for (const operation &op : ops) {
                int64_t next_num = apply_op(op, num);
                if (next_num < 10000 && !numbers.contains(next_num)) next.insert(next_num);
            }
        }
                
        if (next.empty()) break;
        numbers.insert(next.begin(), next.end());
        frontier.swap(next);
    }

    int64_t sum = 0;
    for (const int64_t num : numbers) {
        sum += num;
    }

    cout << "Sum: " << sum << endl;
    return EXIT_SUCCESS;
}