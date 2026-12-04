#include "dec04.hpp"

int main() {
    string input;
    if (!parse_input(input)) return EXIT_FAILURE;

    uint64_t instructions = 0;


    for (size_t i=1; i<=input.size(); i++) {
        string pattern = input.substr(0, i);
        bool match = true;

        for (size_t k=0; k<input.size(); k++) {

            const size_t p = k % i;

            if (input[k]=='?' || input[k]==pattern[p]) {
                continue;
            }
            else if (pattern[p]=='?' && input[k]!='?') {
                pattern[p]=input[k];
                continue;
            }

            match = false;
            break;
        }

        if (match) {
            instructions += i;
            cout << "Match: " << input << ": " << i << endl;
            break;
        }
    }

    cout << "Sum of instructions: " << instructions << endl;
    return EXIT_SUCCESS;
}