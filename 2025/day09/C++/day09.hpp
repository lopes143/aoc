#ifndef AOC25_DAY09
#define AOC25_DAY09

#include <iostream>
#include <fstream>
#include <vector>
#include <cstdint>
#include <cmath>
#include <algorithm>

using namespace std;

enum edge_direction {
    VERTICAL, HORIZONTAL
};

struct rectangle {
    int32_t xmin, xmax, ymin, ymax;
    uint64_t squareArea;
};

struct polygon_edge {
    int32_t x1, x2, y1, y2;
    edge_direction dir;
};

bool parse_input(vector<pair<int32_t,int32_t>> &tilesList);

vector<rectangle> compute_sort_areas(const vector<pair<int32_t,int32_t>> &tilesList);

vector<polygon_edge> create_polygon(const vector<pair<int32_t,int32_t>> &tilesList);

bool point_on_edge(const pair<int32_t,int32_t> &p, const polygon_edge &edge);

bool point_inside_or_on_polygon(const pair<int32_t,int32_t> &p, const vector<polygon_edge> &polygon_edges);

bool vertical_edge_intersects_rectangle_interior(const polygon_edge &edge, const rectangle &rect);

bool horizontal_edge_intersects_rectangle_interior(const polygon_edge &edge, const rectangle &rect);

bool is_rectangle_inside_polygon(const rectangle &rect, const vector<polygon_edge> &polygon_edges);

#endif