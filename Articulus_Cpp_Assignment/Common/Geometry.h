#pragma once
#include <vector>
#include <cmath>
#include <limits>

struct Point2D { double x, y; };
struct Circle { double x, y, radius; bool valid=false; };

inline double distance(Point2D a, Point2D b) {
    return std::hypot(a.x-b.x, a.y-b.y);
}
