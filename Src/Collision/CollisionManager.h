#pragma once

#include "BoxCollider.h"
#include "Rigidbody.h"
#include <memory>
#include <vector>
#include <unordered_map>

class CollisionManager
{
public:
    static CollisionManager& Instance();

    void AddCollider(std::shared_ptr<BoxCollider> collider, std::shared_ptr<Rigidbody> rb = nullptr);

    void Clear();

    void Update();

private:
    std::vector<std::shared_ptr<BoxCollider>> colliders_;
    std::unordered_map<BoxCollider*, std::shared_ptr<Rigidbody>> rigidbodies_;
};