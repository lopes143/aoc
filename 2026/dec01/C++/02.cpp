#include "dec01.hpp"

int main() {
    vector<int32_t> input;
    if (!parse_input(input)) return EXIT_FAILURE;

    map<int32_t, int32_t> count;
    for (int32_t num : input) {
        count[num]++;
    }

    vector<pair<int32_t, int32_t>> sort_values;
    for (auto num : count) {
        sort_values.emplace_back(num); //num is already a pair!!!
    }

    sort(sort_values.begin(), sort_values.end(), 
    [](const pair<int32_t, int32_t> &a, const pair<int32_t, int32_t> &b) {
            return a.second < b.second; //changed here compared to challenge 1
        });

    int32_t vals[3] = {sort_values[0].first, sort_values[1].first, sort_values[2].first};
    int32_t mult = vals[0]*vals[1]*vals[2];

    cout << "Three smallest values are: " << vals[0] << " " << vals[1] << " " << vals[2] << "\n";
    cout << "The mmultiplication is: " << mult << endl;


    return EXIT_SUCCESS;
}