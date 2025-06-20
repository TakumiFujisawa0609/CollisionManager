#include "BoxCollider.h"
#include <algorithm>
#include <cmath>

bool BoxCollider::CheckCollision(const Collider& other) const
{
    const BoxCollider* box = dynamic_cast<const BoxCollider*>(&other);
    if (!box) return false;

    Vector2 aPos = pos_;
    Vector2 aSize = size_;
    Vector2 bPos = box->GetPosition();
    Vector2 bSize = box->GetSize();

    return (aPos.x < bPos.x + bSize.x &&
        aPos.x + aSize.x > bPos.x &&
        aPos.y < bPos.y + bSize.y &&
        aPos.y + aSize.y > bPos.y);
}

// BoxCollider.cpp
void BoxCollider::ResolveCollision(BoxCollider& other)
{
    // 自分と相手のモード確認
    bool aDynamic = (physicsMode_ == PhysicsMode::Dynamic);
    bool bDynamic = (other.physicsMode_ == PhysicsMode::Dynamic);

    if (!aDynamic && !bDynamic)
    {
        // 両方Staticなら押し戻さない
        return;
    }

    // 既存計算
    Vector2 aPos = pos_;
    Vector2 aSize = size_;
    Vector2 bPos = other.GetPosition();
    Vector2 bSize = other.GetSize();

    float aMinX = aPos.x;
    float aMaxX = aPos.x + aSize.x;
    float aMinY = aPos.y;
    float aMaxY = aPos.y + aSize.y;

    float bMinX = bPos.x;
    float bMaxX = bPos.x + bSize.x;
    float bMinY = bPos.y;
    float bMaxY = bPos.y + bSize.y;

    float overlapX = std::min(aMaxX, bMaxX) - std::max(aMinX, bMinX);
    float overlapY = std::min(aMaxY, bMaxY) - std::max(aMinY, bMinY);

    // 軸を選ぶ
    if (overlapX < overlapY)
    {
        if (aDynamic && bDynamic)
        {
            float half = overlapX * 0.5f;
            if (aPos.x < bPos.x) { pos_.x -= half; other.pos_.x += half; }
            else { pos_.x += half; other.pos_.x -= half; }
        }
        else if (aDynamic)
        {
            float move = overlapX;
            if (aPos.x < bPos.x) pos_.x -= move;
            else                 pos_.x += move;
        }
        else if (bDynamic)
        {
            float move = overlapX;
            if (bPos.x < aPos.x) other.pos_.x -= move;
            else                 other.pos_.x += move;
        }
    }
    else
    {
        if (aDynamic && bDynamic)
        {
            float half = overlapY * 0.5f;
            if (aPos.y < bPos.y) { pos_.y -= half; other.pos_.y += half; }
            else { pos_.y += half; other.pos_.y -= half; }
        }
        else if (aDynamic)
        {
            float move = overlapY;
            if (aPos.y < bPos.y) pos_.y -= move;
            else                 pos_.y += move;
        }
        else if (bDynamic)
        {
            float move = overlapY;
            if (bPos.y < aPos.y) other.pos_.y -= move;
            else                 other.pos_.y += move;
        }
    }
}