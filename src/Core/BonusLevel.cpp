module BonusLevel;

import std;

BonusLevel::BonusLevel(const float windowWidth, const float windowHeight)
    : windowWidth(windowWidth),
      windowHeight(windowHeight),
      randomEngine(std::random_device{}())
{
}

void BonusLevel::Start(std::unique_ptr<Item> endItem)
{
    constexpr float platformWidth = 64.f;
    constexpr float platformHeight = 16.f;
    constexpr float minimumPlatformSpacing = 160.f;
    constexpr float maximumPlatformSpacing = 250.f;
    constexpr float minimumPlatformTop = 300.f;
    constexpr float maximumPlatformTop = 540.f;

    platforms.clear();
    spikes.clear();
    this->endItem = std::move(endItem);
    platforms.emplace_back(38.f, 540.f, platformWidth, platformHeight);
    std::uniform_int_distribution platformCountDistribution(10, 15 );
    std::uniform_real_distribution spacingDistribution(
        minimumPlatformSpacing,
        maximumPlatformSpacing
    );
    std::uniform_real_distribution heightChangeDistribution(-180.f, 180.f);
    std::uniform_int_distribution directionDistribution(0, 1);
    float platformX = platforms.front().GetBounds().position.x;
    float platformTop = platforms.front().GetBounds().position.y;
    const int movingPlatformCount = platformCountDistribution(randomEngine);
    for (int index = 0; index < movingPlatformCount; ++index)
    {
        constexpr float platformMovementRange = 18.f;
        constexpr float platformMovementSpeed = 50.f;
        platformX += spacingDistribution(randomEngine);
        platformTop = std::clamp(
            platformTop + heightChangeDistribution(randomEngine),
            minimumPlatformTop,
            maximumPlatformTop
        );
        platforms.emplace_back(platformX, platformTop, platformWidth, platformHeight);

        const float minimumY = std::max(300.f, platformTop - platformMovementRange);
        const float maximumY = std::min(700.f, platformTop + platformMovementRange);
        const float direction = directionDistribution(randomEngine) == 0 ? -1.f : 1.f;
        platforms.back().StartVerticalMovement(
            minimumY,
            maximumY,
            direction * platformMovementSpeed);
    }

    for (std::size_t index = 1; index < platforms.size(); ++index)
    {
        constexpr float spikeWaveInterval = 1.5f;
        const auto previousBounds = platforms[index - 1].GetBounds();
        const auto platformBounds = platforms[index].GetBounds();
        const float gapCenterX =
            (previousBounds.position.x + previousBounds.size.x + platformBounds.position.x) / 2.f;
        const float startDelay = static_cast<float>(index - 1) * spikeWaveInterval;
        spikes.emplace_back(gapCenterX, windowHeight, true, startDelay);
        spikes.emplace_back(gapCenterX, windowHeight, false, startDelay);
    }

    if (this->endItem)
    {
        const auto lastPlatformBounds = platforms.back().GetBounds();
        const auto itemSize = this->endItem->GetBounds().size;
        this->endItem->SetPosition({
            lastPlatformBounds.position.x + (lastPlatformBounds.size.x - itemSize.x) / 2.f,
            lastPlatformBounds.position.y - itemSize.y
        });
    }
}

void BonusLevel::Update(const float deltaTime)
{
    for (auto& platform : platforms)
        platform.Update(deltaTime);

    for (auto& spike : spikes)
        spike.Update(deltaTime);

    if (endItem && !platforms.empty())
    {
        const auto platformBounds = platforms.back().GetBounds();
        const auto itemSize = endItem->GetBounds().size;
        endItem->SetPosition({
            platformBounds.position.x + (platformBounds.size.x - itemSize.x) / 2.f,
            platformBounds.position.y - itemSize.y
        });
    }
}

void BonusLevel::Draw(Renderer& renderer) const
{
    for (const auto& platform : platforms)
        platform.Draw(renderer);

    for (const auto& spike : spikes)
        spike.Draw(renderer);

    if (endItem)
        endItem->Draw(renderer);
}

bool BonusLevel::IsPlayerTouchingSpikes(const Rectangle playerBounds) const
{
    return std::ranges::any_of(
        spikes,
        [playerBounds](const Spike& spike)
        {
            const auto spikeBounds = spike.GetBounds();
            return spikeBounds.position.x < playerBounds.position.x + playerBounds.size.x &&
                spikeBounds.position.x + spikeBounds.size.x > playerBounds.position.x &&
                spikeBounds.position.y < playerBounds.position.y + playerBounds.size.y &&
                spikeBounds.position.y + spikeBounds.size.y > playerBounds.position.y;
        });
}

std::unique_ptr<Item> BonusLevel::TryCollectItem(const Rectangle playerBounds)
{
    if (!endItem)
        return {};

    if (!endItem->Overlaps(playerBounds))
        return {};

    return std::exchange(endItem, {});
}

float BonusLevel::GetWorldWidth() const
{
    if (platforms.empty())
        return windowWidth;

    const auto [position, size] = platforms.back().GetBounds();
    return position.x + size.x + windowWidth;
}

const std::vector<Platform>& BonusLevel::GetPlatforms() const
{
    return platforms;
}
