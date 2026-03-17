#include "orbit.hpp"

Orbiter::Orbiter(Vector2D pos, Vector2D vel){
    position = pos;
    velocity = vel;
    acceleration = Vector2D();
}

Orbiter::Orbiter(){
}

void Orbiter::intrack(double amount){
    acceleration = acceleration + velocity*(1/velocity.length())*amount;
}

void Orbiter::radial(double amount){
    acceleration = acceleration + Vector2D(-velocity.y, velocity.x)*amount;
}

Orbit::Orbit(Vector2D pos, Vector2D vel){
    gravity = GravitationalField(0,0,100);
    orbiter = Orbiter(pos, vel);
}

void Orbit::update(){
    double dt=compute_dt();
    orbiter.position = orbiter.position + orbiter.velocity*dt + orbiter.acceleration*(0.5*(dt*dt));
    Vector2D new_acceleration = gravity.get_g(orbiter.position);
    orbiter.velocity = orbiter.velocity + (orbiter.acceleration+new_acceleration)*(0.5*dt);
    orbiter.acceleration = new_acceleration;
}

double Orbit::compute_dt() const{
    double r = (orbiter.position - gravity.position).length();
    double v = orbiter.velocity.length();

    Vector2D g = gravity.get_g(orbiter.position);
    double a = g.length();

    double dt1 = 0.05 * r / max(v, 1e-6);
    double dt2 = 0.1 * sqrt(r / a);

    return min(min(dt1, dt2), 0.5);
}