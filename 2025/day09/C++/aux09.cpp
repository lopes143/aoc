#include "day09.hpp"

bool parse_input(vector<pair<int32_t,int32_t>> &tilesList) {
    ifstream file("../input.txt");
    if (!file) return false;

    int x, y;
    char comma;
    while (file >> x >> comma >> y) {
        tilesList.emplace_back(y, x);
    }

    return true;
}

vector<rectangle> compute_sort_areas(const vector<pair<int32_t,int32_t>> &tilesList) {
    vector<rectangle> out;
    for (size_t i=0; i<tilesList.size(); i++) {
        for (size_t j=i+1; j<tilesList.size(); j++) {
            rectangle pair;
            pair.xmin = min(tilesList[i].first, tilesList[j].first);
            pair.xmax = max(tilesList[i].first, tilesList[j].first);
            pair.ymin = min(tilesList[i].second, tilesList[j].second);
            pair.ymax = max(tilesList[i].second, tilesList[j].second);
            uint64_t width  = static_cast<uint64_t>(abs(pair.xmin - pair.xmax)) + 1;
            uint64_t height = static_cast<uint64_t>(abs(pair.ymin - pair.ymax)) + 1;
            pair.squareArea = width * height;
            out.emplace_back(pair);
        }
    }

    sort(out.begin(), out.end(),
        [](const rectangle &a, const rectangle &b) {
            return a.squareArea > b.squareArea;
        }
    );

    return out;
}

vector<polygon_edge> create_polygon(const vector<pair<int32_t,int32_t>> &tilesList) {
    vector<polygon_edge> out;
    size_t list_size = tilesList.size();
    for (size_t i=0; i<list_size; i++) {
        pair<int32_t,int32_t> point1 = tilesList[i];
        pair<int32_t,int32_t> point2 = tilesList[(i+1)%list_size];
        
        polygon_edge edge {point1.first, point2.first, point1.second, point2.second};
        if (point1.first==point2.first) edge.dir = HORIZONTAL;
        else if (point1.second==point2.second) edge.dir = VERTICAL;
        
        out.push_back(edge);
    }

    return out;
}

bool point_on_edge(const pair<int32_t,int32_t> &p, const polygon_edge &edge) {
    if (edge.dir == VERTICAL) {
        return p.second == edge.y1 &&
               p.first >= min(edge.x1, edge.x2) &&
               p.first <= max(edge.x1, edge.x2);
    }
    else if (edge.dir == HORIZONTAL) {
        return p.first == edge.x1 &&
               p.second >= min(edge.y1, edge.y2) &&
               p.second <= max(edge.y1, edge.y2);
    }
    return false;
}

bool point_inside_or_on_polygon(const pair<int32_t,int32_t> &p, const vector<polygon_edge> &polygon_edges) {
    int32_t crossings = 0;

    for (const polygon_edge edge : polygon_edges) {

        // Boundary points are considered inside
        if (point_on_edge(p, edge)) {
            return true;
        }

        // Only cast horizontal ray (that cross vertical edges)
        if (edge.dir == VERTICAL) {
            int32_t xmin = min(edge.x1, edge.x2);
            int32_t xmax = max(edge.x1, edge.x2);

            // Half-open interval prevents double-counting vertices
            if (edge.y1 > p.second && xmin <= p.first && p.first < xmax) {
                crossings++;
            }
        }
    }

    return crossings % 2 == 1;
}

bool horizontal_edge_intersects_rectangle_interior(const polygon_edge &edge, const rectangle &rect) {
    int32_t x = edge.x1;

    int32_t ymin = min(edge.y1, edge.y2);
    int32_t ymax = max(edge.y1, edge.y2);

    return rect.xmin < x && x < rect.xmax && ymax > rect.ymin && ymin < rect.ymax;
}

bool vertical_edge_intersects_rectangle_interior(const polygon_edge &edge, const rectangle &rect) {
    int32_t y = edge.y1;

    int32_t xmin = min(edge.x1, edge.x2);
    int32_t xmax = max(edge.x1, edge.x2);

    return rect.ymin < y && y < rect.ymax && xmax > rect.xmin && xmin < rect.xmax;
}

bool is_rectangle_inside_polygon(const rectangle &rect, const vector<polygon_edge> &polygon_edges) {
    // 1. Check all four corners
   vector<pair<int32_t,int32_t>> corners = {
        {rect.xmin, rect.ymin},
        {rect.xmin, rect.ymax},
        {rect.xmax, rect.ymin},
        {rect.xmax, rect.ymax}
    };

    for (const pair<int32_t,int32_t> &corner : corners) {
        if (!point_inside_or_on_polygon(corner, polygon_edges)) {
            return false;
        }
    }

    // 2. Check that no polygon edge crosses the rectangle interior
    for (const polygon_edge &edge : polygon_edges) {

        if (edge.dir == VERTICAL) {
            if (vertical_edge_intersects_rectangle_interior(edge, rect)) {
                return false;
            }
        }
        else if (edge.dir == HORIZONTAL) {
            if (horizontal_edge_intersects_rectangle_interior(edge, rect)) {
                return false;
            }
        }
    }

    return true;
}