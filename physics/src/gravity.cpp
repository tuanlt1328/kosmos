#include "gravity.hpp"

GravitationalField::GravitationalField(double x, double y, double s){
    position.x = x;
    position.y = y;
    strength = s;
}

Vector2D GravitationalField::get_g(Vector2D pos) const{
    Vector2D dxy = position - pos;
    return dxy*(-strength/pow(dxy.length(), 3));
}