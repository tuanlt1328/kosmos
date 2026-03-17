#ifndef GRAVITY_HPP
#define GRAVITY_HPP

#include "vector2d.hpp"
#include "common.hpp"

class GravitationalField{
public:
    Vector2D position;
    double strength;
    GravitationalField(double x = 0, double y = 0, double s = 1);
    Vector2D get_g(Vector2D pos) const;
};

#endif
