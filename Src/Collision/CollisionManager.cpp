#include "CollisionManager.h"

CollisionManager& CollisionManager::Instance()
{
    static CollisionManager instance;
    return instance;
}

void CollisionManager::AddCollider(std::shared_ptr<BoxCollider> collider, std::shared_ptr<Rigidbody> rb)
{
    colliders_.push_back(collider);
    if (rb)
        rigidbodies_[collider.get()] = rb;
}

void CollisionManager::Clear()
{
    colliders_.clear();
    rigidbodies_.clear();
}

void CollisionManager::Update()
{
    for (size_t i = 0; i < colliders_.size(); ++i)
    {
        for (size_t j = i + 1; j < colliders_.size(); ++j)
        {
            auto a = colliders_[i];
            auto b = colliders_[j];

            if (a->CheckCollision(*b))
            {
                CollisionInfo info = a->ResolveCollision(*b);

                auto itA = rigidbodies_.find(a.get());
                auto itB = rigidbodies_.find(b.get());

                // 中心座標
                Vector2 centerA = a->GetPosition() + a->GetSize() * 0.5f;
                Vector2 centerB = b->GetPosition() + b->GetSize() * 0.5f;

                // 衝突点から中心までのベクトル
                Vector2 rA = info.contactPoint - centerA;
                Vector2 rB = info.contactPoint - centerB;

                // Rigidbody があるなら相対速度を取得
                Vector2 vA = itA != rigidbodies_.end() ? itA->second->GetVelocity() : Vector2{ 0,0 };
                Vector2 vB = itB != rigidbodies_.end() ? itB->second->GetVelocity() : Vector2{ 0,0 };

                Vector2 relativeVelocity = vA - vB;

                // 法線方向の速度だけ抽出
                float normalSpeed = relativeVelocity.x * info.normal.x + relativeVelocity.y * info.normal.y;

                // 相対速度がめり込み方向なら衝突インパルスを生成
                if (normalSpeed < -0.01f)
                {
                    Vector2 force = info.normal * (-normalSpeed * 0.5f); // 反発係数=0.5

                    if (itA != rigidbodies_.end())
                    {
                        itA->second->ApplyForce(force);
                        float torque = Cross(rA, force);
                        itA->second->ApplyTorque(torque);
                    }

                    if (itB != rigidbodies_.end())
                    {
                        itB->second->ApplyForce(-force);
                        float torque = Cross(rB, -force);
                        itB->second->ApplyTorque(torque);
                    }
                }
            }
        }
    }
}