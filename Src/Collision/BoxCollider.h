#pragma once
#include "Vector2.h"

enum class PhysicsMode
{
    Static,
    Dynamic
};

struct CollisionInfo
{
    Vector2 contactPoint;
    Vector2 normal;
    float penetration;
};

class BoxCollider
{
public:
    BoxCollider(const Vector2& pos, const Vector2& size, PhysicsMode mode = PhysicsMode::Dynamic)
        : pos_(pos), size_(size), physicsMode_(mode) {}

    bool CheckCollision(const BoxCollider& other) const;

    CollisionInfo ResolveCollision(BoxCollider& other);

    Vector2 GetPosition() const { return pos_; }
    void SetPosition(const Vector2& pos) { pos_ = pos; }
    Vector2 GetSize() const { return size_; }
    PhysicsMode GetPhysicsMode() const { return physicsMode_; }

    Vector2 GetCenterPosition() const {
        return pos_ + size_ * 0.5f;
    }
private:
    Vector2 pos_;
    Vector2 size_;
    PhysicsMode physicsMode_;
};