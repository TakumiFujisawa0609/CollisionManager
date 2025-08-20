#include "BoxCollider.h"
#include <algorithm>

bool BoxCollider::CheckCollision(const BoxCollider& other) const
{
    Vector2 aPos = pos_;
    Vector2 aSize = size_;
    Vector2 bPos = other.GetPosition();
    Vector2 bSize = other.GetSize();

    return (aPos.x < bPos.x + bSize.x &&
        aPos.x + aSize.x > bPos.x &&
        aPos.y < bPos.y + bSize.y &&
        aPos.y + aSize.y > bPos.y);
}

CollisionInfo BoxCollider::ResolveCollision(BoxCollider& other)
{
    CollisionInfo info{};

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

    if (overlapX < overlapY)
    {
        info.penetration = overlapX;

        if (aPos.x < bPos.x)
        {
            info.normal = Vector2{ -1, 0 };
            info.contactPoint = Vector2{ aMaxX, (std::max(aMinY, bMinY) + std::min(aMaxY, bMaxY)) * 0.5f };
            pos_.x -= overlapX * 0.5f;
            other.pos_.x += overlapX * 0.5f;
        }
        else
        {
            info.normal = Vector2{ 1, 0 };
            info.contactPoint = Vector2{ aMinX, (std::max(aMinY, bMinY) + std::min(aMaxY, bMaxY)) * 0.5f };
            pos_.x += overlapX * 0.5f;
            other.pos_.x -= overlapX * 0.5f;
        }
    }
    else
    {
        info.penetration = overlapY;

        if (aPos.y < bPos.y)
        {
            info.normal = Vector2{ 0, -1 };
            info.contactPoint = Vector2{ (std::max(aMinX, bMinX) + std::min(aMaxX, bMaxX)) * 0.5f, aMaxY };
            pos_.y -= overlapY * 0.5f;
            other.pos_.y += overlapY * 0.5f;
        }
        else
        {
            info.normal = Vector2{ 0, 1 };
            info.contactPoint = Vector2{ (std::max(aMinX, bMinX) + std::min(aMaxX, bMaxX)) * 0.5f, aMinY };
            pos_.y += overlapY * 0.5f;
            other.pos_.y -= overlapY * 0.5f;
        }
    }

    return info;
}