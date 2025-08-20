#pragma once

#include <cmath>

struct Vector2
{
    float x, y;

    Vector2 operator+(const Vector2& rhs) const { return { x + rhs.x, y + rhs.y }; }
    Vector2 operator-(const Vector2& rhs) const { return { x - rhs.x, y - rhs.y }; }
    Vector2 operator*(float s) const { return { x * s, y * s }; }
    Vector2 operator-() const { return { -x, -y }; }

    float Length() const { return std::sqrt(x * x + y * y); }
};

// 2D ‚Å‚ÌŠOÏ (torque ŒvZ‚Ég‚¤)
inline float Cross(const Vector2& a, const Vector2& b)
{
    return a.x * b.y - a.y * b.x;
}
