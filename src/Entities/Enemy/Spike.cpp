module Spike;

import std;

namespace
{
    constexpr float spikeWidth = 28.f;
    constexpr float spikeLength = 56.f;
    constexpr float poleWidth = 8.f;
    constexpr float spikeSpeed = 220.f;
    constexpr int spikeSections = 7;
    constexpr Color spikeColor{75, 75, 82};
    constexpr Color poleColor{105, 105, 115};
}

Spike::Spike(
    const float centerX,
    const float windowHeight,
    const bool pointsDown,
    const float startDelay)
    : bounds{
          {centerX - spikeWidth / 2.f, pointsDown ? -spikeLength : windowHeight},
          {spikeWidth, spikeLength}},
      targetY(windowHeight / 2.f - (pointsDown ? spikeLength : 0.f)),
      startY(pointsDown ? -spikeLength : windowHeight),
      screenHeight(windowHeight),
      timeUntilStart(startDelay),
      pointsDown(pointsDown)
{
}

void Spike::Update(const float deltaTime)
{
    float remainingTime = deltaTime;
    while (remainingTime > 0.f)
    {
        if (timeUntilStart > 0.f)
        {
            const float elapsed = std::min(remainingTime, timeUntilStart);
            remainingTime -= elapsed;
            timeUntilStart -= elapsed;
            continue;
        }

        const float destination = movingInward ? targetY : startY;
        const float distance = std::abs(destination - bounds.position.y);
        const float travelTime = distance / spikeSpeed;
        if (remainingTime < travelTime)
        {
            const float direction = destination > bounds.position.y ? 1.f : -1.f;
            bounds.position.y += direction * spikeSpeed * remainingTime;
            break;
        }

        bounds.position.y = destination;
        remainingTime -= travelTime;
        movingInward = !movingInward;
    }
}

void Spike::Draw(Renderer& renderer) const
{
    const float poleTop = pointsDown ? 0.f : bounds.position.y + spikeLength;
    const float poleBottom = pointsDown ? bounds.position.y : screenHeight;
    if (poleBottom > poleTop)
    {
        renderer.DrawRectangle(
            {
                {bounds.position.x + (spikeWidth - poleWidth) / 2.f, poleTop},
                {poleWidth, poleBottom - poleTop}
            },
            poleColor);
    }

    constexpr float sectionHeight = spikeLength / static_cast<float>(spikeSections);
    for (int section = 0; section < spikeSections; ++section)
    {
        const float sectionProgress =
            static_cast<float>(section) / static_cast<float>(spikeSections - 1);
        const float sectionWidth = pointsDown
            ? spikeWidth * (1.f - sectionProgress)
            : spikeWidth * sectionProgress;
        const float sectionX = bounds.position.x + (spikeWidth - sectionWidth) / 2.f;
        renderer.DrawRectangle(
            {
                {sectionX, bounds.position.y + static_cast<float>(section) * sectionHeight},
                {sectionWidth, sectionHeight + 1.f}
            },
            spikeColor);
    }
}

Rectangle Spike::GetBounds() const
{
    return bounds;
}

bool Spike::IsLethal() const
{
    return true;
}
