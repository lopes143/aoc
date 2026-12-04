#include "dec04.hpp"

int main() {
    vector<string> input;
    if (!parse_input(input)) return EXIT_FAILURE;

    uint64_t instructions = 0;

    for (string barcode : input) {
        for (size_t i=1; i<=barcode.size(); i++) {
            string pattern = barcode.substr(0, i);
            bool match = true;

            for (size_t k=0; k<barcode.size(); k++) {

                const size_t p = k % i;

                if (barcode[k]=='?' || barcode[k]==pattern[p]) {
                    continue;
                }
                else if (pattern[p]=='?' && barcode[k]!='?') {
                    pattern[p]=barcode[k];
                    continue;
                }

                match = false;
                break;
            }

            if (match) {
                instructions += i;
                cout << "Match: " << barcode << ": " << i << endl;
                break;
            }
        }
    }

    cout << "Sum of instructions: " << instructions << endl;
    return EXIT_SUCCESS;
}