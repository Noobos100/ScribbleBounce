module;
export module Bird;

import Enemy;
import Renderer;

/// A flying enemy aimed at a fixed world-space target when it is created.
export class Bird : public Enemy
{
    Vector2 position;
    Vector2 velocity;
    Vector2 size{32.f, 24.f};

public:
    Bird(Vector2 spawnPosition, Vector2 targetPosition);

    /// Advances the bird along its fixed flight path.
    void Update(float deltaTime) override;

    /// Draws the bird in world coordinates.
    void Draw(Renderer& renderer) const override;

    /// Returns the bird's world-space collision bounds.
    Rectangle GetBounds() const override;
};
