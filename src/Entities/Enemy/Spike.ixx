export module Spike;

import Enemy;
import Renderer;

/// A directional spike that advances from a screen edge toward its center.
export class Spike final : public Enemy
{
    Rectangle bounds;
    float targetY;
    float startY;
    float screenHeight;
    float timeUntilStart;
    bool pointsDown;
    bool movingInward{true};

public:
    Spike(float centerX, float windowHeight, bool pointsDown, float startDelay);

    void Update(float deltaTime) override;
    void Draw(Renderer& renderer) const override;
    Rectangle GetBounds() const override;
    bool IsLethal() const override;
};
