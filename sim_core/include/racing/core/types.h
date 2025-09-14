#pragma once
#include <cstdint>
#include <cmath>

namespace racing::core {

// --------- Scalar and basic units ---------
using Scalar = float;                // simulation math type
using Tick   = std::uint32_t;        // simulation tick index

inline constexpr Scalar kTickRate = 120.0f;
inline constexpr Scalar kDt       = static_cast<Scalar>(1.0f) / kTickRate;

inline constexpr Scalar kEps      = 1e-6f;
inline constexpr Scalar kPi       = 3.14159265358979323846f;
inline constexpr Scalar kTau      = 2.0f * kPi;

inline constexpr Scalar deg2rad(const Scalar d) { return d * (kPi / 180.0f); }
inline constexpr Scalar rad2deg(const Scalar r) { return r * (180.0f / kPi); }

// --------- Identifiers ---------
using EntityId = std::uint32_t;
using PlayerId = std::uint32_t;

inline constexpr EntityId kInvalidEntity = static_cast<EntityId>(0);
inline constexpr PlayerId kInvalidPlayer = static_cast<PlayerId>(0);

// --------- Small vector math (keep minimal) ---------
struct Vec2 {
  Scalar x{};
  Scalar y{};
};

inline constexpr Vec2 make_vec2(Scalar x, Scalar y) { return Vec2{x, y}; }

inline constexpr Vec2 operator+(Vec2 a, Vec2 b) { return {a.x + b.x, a.y + b.y}; }
inline constexpr Vec2 operator-(Vec2 a, Vec2 b) { return {a.x - b.x, a.y - b.y}; }
inline constexpr Vec2 operator*(Vec2 v, Scalar s) { return {v.x * s, v.y * s}; }
inline constexpr Vec2 operator*(Scalar s, Vec2 v) { return {v.x * s, v.y * s}; }
inline constexpr Vec2 operator/(Vec2 v, Scalar s) { return {v.x / s, v.y / s}; }
inline constexpr bool operator==(Vec2 v1, Vec2 v2) { return v1.x == v2.x && v1.y == v2.y; }

inline constexpr Scalar dot(Vec2 a, Vec2 b) { return a.x * b.x + a.y * b.y; }
inline constexpr Scalar cross(Vec2 a, Vec2 b) { return a.x * b.y - a.y * b.x; }

inline Scalar length(Vec2 v) { return std::sqrt(dot(v, v)); }
inline Vec2   normalize(Vec2 v) {
  const Scalar l = length(v);
  return (l > kEps) ? (v / l) : Vec2{0, 0};
}
inline Vec2 perp_left(Vec2 v)  { return Vec2{-v.y, v.x}; }   // 90° CCW
inline Vec2 perp_right(Vec2 v) { return Vec2{ v.y,-v.x}; }   // 90° CW

} // namespace racing::core
