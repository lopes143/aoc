#include "dec02.hpp"

int main() {
    vector<string> programs;
    if (!parse_input(programs)) return EXIT_FAILURE;

    constexpr char sequence[7] = "roygbv";

    for (string program : programs) {
        string sorted_program = sort_program(program);
        uint8_t seq_pos = 0;
        uint32_t travel_count = 0;
        for (uint32_t i=0; i<sorted_program.size(); i++) {
            uint32_t tmp_travel = 0;
            while (sequence[seq_pos]!=sorted_program[i] || tmp_travel==0) {
                seq_pos = (seq_pos+1) % 6;
                tmp_travel++;
            }
            travel_count+=tmp_travel;
        }
        
        cout << "Distance Travelled: " << travel_count << endl;
    }

    return EXIT_SUCCESS;
}