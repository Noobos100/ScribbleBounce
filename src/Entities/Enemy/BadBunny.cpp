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
    constexpr Color red{220, 30, 40};
    constexpr Color white{255, 255, 255};
    const float x = bounds.position.x;
    const float y = bounds.position.y;

    renderer.DrawRectangle({{x, y + 4.f}, {badBunnyWidth, badBunnyWidth}}, black);

    renderer.DrawRectangle({{x + 3.f, y}, {3.f, 1.f}}, black);
    renderer.DrawRectangle({{x + 2.f, y + 1.f}, {5.f, 1.f}}, black);
    renderer.DrawRectangle({{x + 1.f, y + 2.f}, {7.f, 2.f}}, black);
    renderer.DrawRectangle({{x + 12.f, y}, {3.f, 1.f}}, black);
    renderer.DrawRectangle({{x + 11.f, y + 1.f}, {5.f, 1.f}}, black);
    renderer.DrawRectangle({{x + 10.f, y + 2.f}, {7.f, 2.f}}, black);

    renderer.DrawCircle({x + 5.f, y + 9.f}, 2.f, red);
    renderer.DrawCircle({x + 13.f, y + 9.f}, 2.f, red);

    renderer.DrawRectangle({{x + 4.f, y + 14.f}, {3.f, 2.f}}, white);
    renderer.DrawRectangle({{x + 7.f, y + 16.f}, {4.f, 2.f}}, white);
    renderer.DrawRectangle({{x + 11.f, y + 14.f}, {3.f, 2.f}}, white);
}

Rectangle BadBunny::GetBounds() const
{
    return bounds;
}

bool BadBunny::IsLethal() const
{
    return true;
}
