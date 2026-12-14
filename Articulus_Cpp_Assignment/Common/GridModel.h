#pragma once
#include "Geometry.h"
#include <vector>

class GridModel {
public:
    static const int Rows=20, Cols=20;
    GridModel(double width=800, double height=800);
    void resize(double width, double height);
    Point2D point(int row, int col) const;
    bool toggleNearest(Point2D p, double threshold);
    int nearestIndex(Point2D p, double threshold) const;
    void clear();
    bool selected(int index) const;
    std::vector<Point2D> selectedPoints() const;
    int count() const;
private:
    double width_, height_, margin_, dx_, dy_;
    std::vector<bool> selected_;
};
