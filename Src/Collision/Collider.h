// Collider.h
#pragma once

enum class PhysicsMode
{
    Static,   // 物理演算しない（固定）
    Dynamic   // 物理演算する（押し戻される）
};

struct Vector2
{
    float x;
    float y;

};

class Collider
{
public:
    virtual ~Collider() = default;

    virtual bool CheckCollision(const Collider& other) const = 0;

    virtual Vector2 GetPosition() const = 0;

    // ★追加：物理モード取得
    virtual PhysicsMode GetPhysicsMode() const = 0;
};