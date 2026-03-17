#include "vector2d.hpp"

Vector2D::Vector2D(double xx, double yy){
    x = xx;
    y = yy;
}

double Vector2D::length() const{
    return sqrt(x*x+y*y);
}

Vector2D Vector2D::operator+(Vector2D other) const{
    Vector2D newvector;
    newvector.x = x + other.x;
    newvector.y = y + other.y;
    return newvector;
}

Vector2D Vector2D::operator*(double other) const{
    Vector2D newvector;
    newvector.x = x * other;
    newvector.y = y * other;
    return newvector;
}

double Vector2D::operator*(Vector2D other) const{
    return x*other.x + y*other.y;
}

double Vector2D::cross(Vector2D other) const{
    return x*other.y - y*other.x;
}

Vector2D Vector2D::operator-(Vector2D other) const{
    Vector2D newvector(x*-1, y*-1);
    return newvector + other;
}

string Vector2D::str() const{
    stringstream ss;
    ss << '(' << x << ',' << y << ')';
    return ss.str();
}

double Vector2D::angle_with(Vector2D other) const{
    Vector2D self(x, y);
    double c = self.cross(other);
    double sn = c/(self.length()*other.length());
    return asin(sn);
}

pair<double, double> Vector2D::literal(){
    return make_pair(x, y);
}
