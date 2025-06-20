#pragma once
#include "Collider.h"

class BoxCollider : public Collider
{
public:
    BoxCollider(const Vector2& pos, const Vector2& size, PhysicsMode mode = PhysicsMode::Dynamic)
        : pos_(pos), size_(size), physicsMode_(mode) {}

    bool CheckCollision(const Collider& other) const override;
    Vector2 GetPosition() const override { return pos_; }
    Vector2 GetSize() const { return size_; }
    void SetPosition(Vector2 pos) { pos_ = pos; }

    void ResolveCollision(BoxCollider& other);

    PhysicsMode GetPhysicsMode() const override { return physicsMode_; }
    void SetPhysicsMode(PhysicsMode mode) { physicsMode_ = mode; }

private:
    Vector2 pos_;
    Vector2 size_;
    PhysicsMode physicsMode_;
};