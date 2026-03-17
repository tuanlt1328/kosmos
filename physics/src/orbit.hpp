#ifndef ORBIT_HPP
#define ORBIT_HPP

#include "common.hpp"
#include "vector2d.hpp"
#include "gravity.hpp"

class Orbiter{
public:
    Vector2D position, velocity, acceleration;
    Orbiter(Vector2D pos, Vector2D vel);
    Orbiter();
    void intrack(double amount);
    void radial(double amount);
};

class Orbit{
public:
    GravitationalField gravity;
    Orbiter orbiter;
    Orbit(Vector2D pos, Vector2D vel);
    void update();
private:
    double compute_dt() const;
};

#endif
