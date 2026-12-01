module BadBunny;

import std;

namespace
{
    constexpr float badBunnyWidth = 18.f;
    constexpr float badBunnyHeight = 22.f;
    constexpr float badBunnySpeed = 35.f;
}

BadBunny::BadBunny(const Rectangle platformBounds)
    : bounds{
          {
              platformBounds.position.x + (platformBounds.size.x - badBunnyWidth) / 2.f,
              platformBounds.position.y - badBunnyHeight
          },
          {badBunnyWidth, badBunnyHeight}
      },
      patrolMinimumX(platformBounds.position.x),
      patrolMaximumX(std::max(
          platformBounds.position.x,
          platformBounds.position.x + platformBounds.size.x - badBunnyWidth))
{
}

void BadBunny::Update(const float deltaTime)
{
    bounds.position.x += direction * badBunnySpeed * deltaTime;

    if (bounds.position.x <= patrolMinimumX)
    {
        bounds.position.x = patrolMinimumX;
        direction = 1.f;
    }
    else if (bounds.position.x >= patrolMaximumX)
    {
        bounds.position.x = patrolMaximumX;
        direction = -1.f;
    }
}

void BadBunny::Draw(Renderer& renderer) const
{
    constexpr Color black{0, 0, 0};
    renderer.DrawRectangle(
        {{bounds.position.x, bounds.position.y + 4.f}, {badBunnyWidth, badBunnyWidth}},
        black);

    const float leftEarX = direction > 0.f
        ? bounds.position.x + 2.f
        : bounds.position.x + 10.f;
    const float rightEarX = direction > 0.f
        ? bounds.position.x + 10.f
        : bounds.position.x + 2.f;
    renderer.DrawRectangle(
        {{leftEarX, bounds.position.y}, {5.f, 7.f}},
        black);
    renderer.DrawRectangle(
        {{rightEarX, bounds.position.y}, {5.f, 7.f}},
        black);
}

Rectangle BadBunny::GetBounds() const
{
    return bounds;
}

bool BadBunny::IsLethal() const
{
    return true;
}
