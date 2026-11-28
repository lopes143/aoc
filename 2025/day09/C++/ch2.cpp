#include "day09.hpp"

int main() {
    vector<pair<int32_t,int32_t>> tilesList;
    if (!parse_input(tilesList)) return EXIT_FAILURE;

    vector<rectangle> tilesPairsSorted = compute_sort_areas(tilesList);
    vector<polygon_edge> polygon = create_polygon(tilesList);

    for (rectangle tilePair : tilesPairsSorted) {
        if (is_rectangle_inside_polygon(tilePair, polygon)) {
            cout << "Largest Rectangle area that fits inside the polygon: " 
                << tilePair.squareArea << endl;
            cout << tilePair.xmin << ',' << tilePair.ymin << endl;
            cout << tilePair.xmax << ',' << tilePair.ymax << endl;
            return EXIT_SUCCESS;
        }
    }
    
    return EXIT_SUCCESS;
}