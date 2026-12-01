export module BadBunny;

import Enemy;
import Renderer;

/// A patrolling enemy that walks along the platform it spawned on.
export class BadBunny : public Enemy
{
    Rectangle bounds;
    float patrolMinimumX;
    float patrolMaximumX;
    float direction{1.f};

public:
    explicit BadBunny(Rectangle platformBounds);

    void Update(float deltaTime) override;
    void Draw(Renderer& renderer) const override;
    Rectangle GetBounds() const override;
    bool IsLethal() const override;
};
