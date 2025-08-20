class Rigidbody {
public:
    Rigidbody(float inertia = 1.0f)
        : angularVelocity_(0), inertia_(inertia),
        rotation_(0), velocity_{ 0,0 } {}

    void ApplyTorque(float torque)
    {
        angularVelocity_ += torque / inertia_;
    }

    void ApplyForce(Vector2 force)
    {
        velocity_ = velocity_ + force; // 超簡易
    }

    void Update()
    {
        rotation_ += angularVelocity_;
        angularVelocity_ *= 0.98f;

        // 位置移動（オプション）
        // 速度を位置に反映するなら、Collider の位置も動かす
    }

    void SetVelocity(Vector2 v) { velocity_ = v; }
    Vector2 GetVelocity() const { return velocity_; }

    float GetRotation() const { return rotation_; }
    float GetAngularVelocity() const { return angularVelocity_; }

private:
    float angularVelocity_;
    float inertia_;
    float rotation_;
    Vector2 velocity_;
};