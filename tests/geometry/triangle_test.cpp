#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include <memory>
#include <optional>

#include "colour/colour.h"
#include "geometry/hit_info.h"
#include "geometry/ray.h"
#include "geometry/triangle.h"
#include "material/flat_shader.h"
#include "math/vector.h"
#include "test_helpers.h"

static std::shared_ptr<const Material> green() {
    return std::make_shared<FlatShader>(Colour(0, 1, 0));
}

// A triangle in the plane z = 5, seen from an eye at (0, 0, -1): bottom left, top, bottom right.
static Triangle facingTheEye() {
    return Triangle(Vector(-1, -1, 5), Vector(0, 1, 5), Vector(1, -1, 5), green());
}

TEST_CASE("a ray through the inside of a triangle hits it in its plane", "[triangle]") {
    Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));

    std::optional<HitInfo> hit = facingTheEye().hit(ray);

    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->t, Catch::Matchers::WithinAbs(6, tolerance));
    requireVectorsEqual(hit->point, Vector(0, 0, 5));
}

// (B - A) x (C - A) = (1, 2, 0) x (2, 0, 0) = (0, 0, -4), so the unit normal is (0, 0, -1).
TEST_CASE("the normal is (B - A) x (C - A), with length 1", "[triangle]") {
    std::optional<HitInfo> hit = facingTheEye().hit(Ray(Vector(0, 0, -1), Vector(0, 0, 1)));

    REQUIRE(hit.has_value());
    requireVectorsEqual(hit->normal, Vector(0, 0, -1));
}

TEST_CASE("a hit carries the triangle's material", "[triangle]") {
    std::shared_ptr<const Material> material = green();
    Triangle triangle(Vector(-1, -1, 5), Vector(0, 1, 5), Vector(1, -1, 5), material);

    std::optional<HitInfo> hit = triangle.hit(Ray(Vector(0, 0, -1), Vector(0, 0, 1)));

    REQUIRE(hit.has_value());
    REQUIRE(hit->material == material.get());
}

// The ray meets the plane z = 5 at (2, 0, 5), right of the corner at x = 1.
TEST_CASE("a ray that meets the plane outside the triangle misses it", "[triangle]") {
    REQUIRE_FALSE(facingTheEye().hit(Ray(Vector(2, 0, -1), Vector(0, 0, 1))).has_value());
}

// The ray meets the plane z = 5 at (0.5, 0.5, 5); the right edge, from (0, 1) to (1, -1), crosses y = 0.5 at x = 0.25.
TEST_CASE("a ray that meets the plane beside a sloping edge misses it", "[triangle]") {
    REQUIRE_FALSE(facingTheEye().hit(Ray(Vector(0.5, 0.5, -1), Vector(0, 0, 1))).has_value());
}

TEST_CASE("a triangle behind the ray's origin is missed", "[triangle]") {
    REQUIRE_FALSE(facingTheEye().hit(Ray(Vector(0, 0, 10), Vector(0, 0, 1))).has_value());
}

TEST_CASE("a ray parallel to the triangle misses it", "[triangle]") {
    REQUIRE_FALSE(facingTheEye().hit(Ray(Vector(0, 0, -1), Vector(1, 0, 0))).has_value());
}

// Directions are not unit vectors (ADR 9): with D = (0, 0, 2), the plane is reached at t = 3.
TEST_CASE("t is measured in lengths of the ray's direction", "[triangle]") {
    std::optional<HitInfo> hit = facingTheEye().hit(Ray(Vector(0, 0, -1), Vector(0, 0, 2)));

    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->t, Catch::Matchers::WithinAbs(3, tolerance));
    requireVectorsEqual(hit->point, Vector(0, 0, 5));
}
