#include "common.hpp"
#include "vector2d.hpp"
#include "gravity.hpp"
#include "orbit.hpp"


PYBIND11_MODULE(cpp, m, py::mod_gil_not_used()) {
    m.doc() = "C++ backend of physics"; // optional module docstring

    py::class_<Vector2D>(m, "Vector2D")
        .def(py::init<double, double>())
        .def("length", &Vector2D::length)
        .def("__add__", &Vector2D::operator+)
        .def("__mul__", [](const Vector2D &v, double s) {
            return v * s;
        })
        .def("__mul__", [](const Vector2D &a, const Vector2D &b) {
            return a * b;
        })
        .def("cross", &Vector2D::cross)
        .def("__sub__", &Vector2D::operator-)
        .def("__str__", &Vector2D::str)
        .def("angle_with", &Vector2D::angle_with)
        .def("literal", &Vector2D::literal)
        .def_readwrite("x", &Vector2D::x)
        .def_readwrite("y", &Vector2D::y);

    py::class_<GravitationalField>(m, "GravitationalField")
        .def(py::init<double, double, double>())
        .def_readwrite("position", &GravitationalField::position)
        .def_readwrite("strength", &GravitationalField::strength)
        .def("get_g", &GravitationalField::get_g);
    
    py::class_<Orbiter>(m, "Orbiter")
        .def(py::init<Vector2D, Vector2D>())
        .def("intrack", &Orbiter::intrack)
        .def_readwrite("position", &Orbiter::position)
        .def_readwrite("velocity", &Orbiter::velocity)
        .def_readwrite("acceleration", &Orbiter::acceleration)
        .def("radial", &Orbiter::radial);
    
    py::class_<Orbit>(m, "Orbit")
        .def(py::init<Vector2D, Vector2D>())
        .def_readwrite("gravity", &Orbit::gravity)
        .def_readwrite("orbiter", &Orbit::orbiter)
        .def("update", &Orbit::update);
}