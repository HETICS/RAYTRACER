#include "geometry/triangle.h"

#include <utility>

Triangle::Triangle(const Vector& a, const Vector& b, const Vector& c, std::shared_ptr<const Material> material)
    : _a(a), _b(b), _c(c), _normal((b - a).cross(c - a).normalised()), _material(std::move(material)) {}

// Moller-Trumbore: solve O + tD = A + u(B - A) + v(C - A) for t, u and v with Cramer's rule.
// The point is inside the triangle when u >= 0, v >= 0 and u + v <= 1.
std::optional<HitInfo> Triangle::hit(const Ray& ray) const {
    Vector edge1 = _b - _a;
    Vector edge2 = _c - _a;

    Vector p = ray.direction().cross(edge2);
    double determinant = edge1.dot(p);
    if (determinant == 0.0) {
        return std::nullopt;
    }
    double inverse = 1.0 / determinant;

    Vector s = ray.origin() - _a;
    double u = s.dot(p) * inverse;
    if (u < 0.0 || u > 1.0) {
        return std::nullopt;
    }

    Vector q = s.cross(edge1);
    double v = ray.direction().dot(q) * inverse;
    if (v < 0.0 || u + v > 1.0) {
        return std::nullopt;
    }

    double t = edge2.dot(q) * inverse;
    if (t <= 0.0) {
        return std::nullopt;
    }

    return HitInfo{t, ray.at(t), _normal, _material.get()};
}
