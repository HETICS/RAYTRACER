#pragma once

#include <memory>
#include <optional>

#include "geometry/hit_info.h"
#include "geometry/ray.h"
#include "geometry/shape.h"
#include "material/material.h"
#include "math/vector.h"

// A flat triangle with corners a, b and c. Its normal is (b - a) x (c - a): with our axes,
// it faces the viewer who sees the corners go clockwise.
class Triangle : public Shape {
  public:
    Triangle(const Vector& a, const Vector& b, const Vector& c, std::shared_ptr<const Material> material);

    std::optional<HitInfo> hit(const Ray& ray) const override;

  private:
    Vector _a;
    Vector _b;
    Vector _c;
    Vector _normal;
    std::shared_ptr<const Material> _material;
};
