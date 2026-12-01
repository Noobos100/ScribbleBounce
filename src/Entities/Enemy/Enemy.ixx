export module Enemy;

import Renderer;

/// Common interface and collision state for enemies managed by EnemyManager.
export class Enemy
{
    bool hasHitPlayer{};

public:
    virtual ~Enemy() = default;

    virtual void Update(float deltaTime) = 0;
    virtual void Draw(Renderer& renderer) const = 0;
    virtual Rectangle GetBounds() const = 0;
    virtual bool IsLethal() const;

    bool HasHitPlayer() const;
    void MarkHitPlayer();
};
