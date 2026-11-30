module Bird;

import std;

namespace
{
    constexpr float birdSpeed = 260.f;
}

Bird::Bird(const Vector2 spawnPosition, const Vector2 targetPosition)
    : position(spawnPosition)
{
    const float differenceX = targetPosition.x - spawnPosition.x;
    const float differenceY = targetPosition.y - spawnPosition.y;
    const float distance = std::hypot(differenceX, differenceY);

    if (distance > 0.f)
    {
        velocity = {
            differenceX / distance * birdSpeed,
            differenceY / distance * birdSpeed
        };
    }
    else
    {
        velocity = {0.f, birdSpeed};
    }
}

void Bird::Update(const float deltaTime)
{
    position.x += velocity.x * deltaTime;
    position.y += velocity.y * deltaTime;
}

void Bird::Draw(Renderer& renderer) const
{
    renderer.DrawRectangle(GetBounds(), {110, 75, 45});
    renderer.DrawCircle(
        {position.x + size.x * 0.72f, position.y + size.y * 0.35f},
        size.y * 0.3f,
        {145, 95, 55});
    renderer.DrawCircle(
        {position.x + size.x * 0.8f, position.y + size.y * 0.27f},
        2.f,
        {255, 255, 255});
}

Rectangle Bird::GetBounds() const
{
    return {position, size};
}
