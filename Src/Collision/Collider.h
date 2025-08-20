#pragma once
#include "Vector2.h"

enum class PhysicsMode
{
    Static,
    Dynamic
};

class Collider
{
public:
    virtual ~Collider() = default;

    virtual bool CheckCollision(const Collider& other) const = 0;
    virtual Vector2 GetPosition() const = 0;
    virtual PhysicsMode GetPhysicsMode() const = 0;
};
