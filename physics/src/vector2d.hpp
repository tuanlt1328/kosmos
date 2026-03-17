#ifndef VECTOR2D_HPP
#define VECTOR2D_HPP

#include "common.hpp"
#include <sstream>

class Vector2D {
public:
    double x, y;
    Vector2D(double xx = 0, double yy = 0);
    double length() const;
    Vector2D operator+(Vector2D other) const;
    Vector2D operator*(double other) const;
    double operator*(Vector2D other) const;
    double cross(Vector2D other) const;
    Vector2D operator-(Vector2D other) const;
    string str() const;
    double angle_with(Vector2D other) const;
    pair<double, double> literal();
};

#endif