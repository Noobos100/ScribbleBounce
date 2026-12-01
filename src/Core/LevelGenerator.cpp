module LevelGenerator;

import std;

LevelGenerator::LevelGenerator(const float windowWidth, const float windowHeight)
    : windowWidth(windowWidth),
      windowHeight(windowHeight),
      generationAnchorX(windowWidth / 2.f - 60.f),
      generationAnchorWidth(120.f),
      generationAnchorY(540.f),
      randomEngine(std::random_device{}())
{
    Reset();
}

void LevelGenerator::Reset()
{
    constexpr float startPlatformTop = 540.f;
    constexpr float startPlatformWidth = 120.f;
    const float startPlatformX = windowWidth / 2.f - startPlatformWidth / 2.f;

    platforms.clear();
    items.clear();
    platforms.emplace_back(startPlatformX, startPlatformTop, startPlatformWidth, 16.f);
    generationAnchorX = startPlatformX;
    generationAnchorWidth = startPlatformWidth;
    generationAnchorY = startPlatformTop;
    movingPlatformsEnabled = false;
    ScheduleNextItem();
    TrySpawnItemOnPlatform(0);
}

void LevelGenerator::ScheduleNextItem()
{
    // un objet apparaît une fois tous les 30 à 40 plateformes.
    std::uniform_int_distribution<std::size_t> intervalDistribution(30, 40);
    platformsUntilNextItem = intervalDistribution(randomEngine);
}

void LevelGenerator::TrySpawnItemOnPlatform(const std::size_t platformIndex)
{
    if (platformsUntilNextItem > 1)
    {
        --platformsUntilNextItem;
        return;
    }

    const auto itemDefinitions = GetItemDefinitions();
    std::vector<double> weights;
    weights.reserve(itemDefinitions.size());
    for (const auto& definition : itemDefinitions)
        weights.push_back(definition.rarityCoefficient);

    std::discrete_distribution<std::size_t> itemDistribution(
        weights.begin(),
        weights.end());
    const auto& definition = itemDefinitions[itemDistribution(randomEngine)];
    auto item = std::make_unique<Item>(definition.type, Vector2{});
    const auto platformBounds = platforms[platformIndex].GetBounds();
    const auto itemSize = item->GetBounds().size;
    item->SetPosition({
        platformBounds.position.x + (platformBounds.size.x - itemSize.x) / 2.f,
        platformBounds.position.y - itemSize.y
    });
    items.emplace_back(platformIndex, std::move(item));
    ScheduleNextItem();
}

bool LevelGenerator::RemoveTouchedDoor(const Rectangle playerBounds)
{
    const auto entrancePlatform = std::ranges::find_if(
        platforms,
        [playerBounds](const Platform& platform)
        {
            return platform.TouchesDoor(playerBounds);
        });
    if (entrancePlatform == platforms.end())
        return false;

    entrancePlatform->RemoveDoor();
    return true;
}

void LevelGenerator::StartMovingPlatform(Platform& platform)
{
    constexpr float movementRange = 80.f;
    constexpr float movementSpeed = 70.f;
    const float platformX = platform.GetBounds().position.x;
    const float platformWidth = platform.GetBounds().size.x;
    const float minimumX = std::max(0.f, platformX - movementRange);
    const float maximumX = std::min(
        windowWidth - platformWidth,
        platformX + movementRange);
    std::uniform_int_distribution directionDistribution(0, 1);
    const float direction = directionDistribution(randomEngine) == 0 ? -1.f : 1.f;
    platform.StartHorizontalMovement(minimumX, maximumX, direction * movementSpeed);
}

void LevelGenerator::Generate(const float cameraOffset, const float currentHeight)
{
    const float generationLimit = windowHeight * 0.35f - cameraOffset - 120.f;
    std::bernoulli_distribution shouldMove(0.5);

    while (generationAnchorY > generationLimit)
    {
        const float platformWidth = std::min(
            windowWidth,
            std::max(70.f, 95.f - cameraOffset * 0.015f));

        std::uniform_real_distribution gapDistribution(100.f, 150.f);
        const float platformGap = gapDistribution(randomEngine);
        const float platformY = generationAnchorY - platformGap;

        const float maxX = std::max(0.f, windowWidth - platformWidth);
        constexpr float maximumHorizontalOffset = 220.f;
        constexpr float clearanceForStandingPlayer = 60.f;
        std::vector<std::pair<float, float>> reachableRanges;

        const float rightMinX = std::max(
            0.f,
            generationAnchorX + generationAnchorWidth + clearanceForStandingPlayer);
        const float rightMaxX = std::min(maxX, generationAnchorX + maximumHorizontalOffset);
        if (rightMinX <= rightMaxX)
            reachableRanges.emplace_back(rightMinX, rightMaxX);

        const float leftMinX = std::max(0.f, generationAnchorX - maximumHorizontalOffset);
        const float leftMaxX = std::min(
            maxX,
            generationAnchorX - platformWidth - clearanceForStandingPlayer);
        if (leftMinX <= leftMaxX)
            reachableRanges.emplace_back(leftMinX, leftMaxX);

        float pathPlatformX{};
        if (!reachableRanges.empty())
        {
            std::uniform_int_distribution<std::size_t> rangeDistribution(
                0,
                reachableRanges.size() - 1);
            const auto [minimumX, maximumX] =
                reachableRanges[rangeDistribution(randomEngine)];
            std::uniform_real_distribution xDistribution(minimumX, maximumX);
            pathPlatformX = xDistribution(randomEngine);
        }
        else
        {
            pathPlatformX = std::clamp(
                generationAnchorX +
                    (generationAnchorX < maxX / 2.f ? 1.f : -1.f) *
                        maximumHorizontalOffset,
                0.f,
                maxX);
        }

        platforms.emplace_back(pathPlatformX, platformY, platformWidth, 16.f, true);
        TrySpawnItemOnPlatform(platforms.size() - 1);
        if (movingPlatformsEnabled && shouldMove(randomEngine))
            StartMovingPlatform(platforms.back());
        std::vector rowPlatformIndices{platforms.size() - 1};

        generationAnchorX = pathPlatformX;
        generationAnchorWidth = platformWidth;
        generationAnchorY = platformY;

        std::uniform_int_distribution<std::size_t> extraPlatformCountDistribution(0, 1);
        const auto extraPlatformCount = extraPlatformCountDistribution(randomEngine);
        std::vector rowPlatformXs{pathPlatformX};
        std::uniform_real_distribution extraXDistribution(0.f, maxX);

        for (std::size_t index = 0; index < extraPlatformCount; ++index)
        {
            std::optional<float> extraPlatformX;
            for (int attempt = 0; attempt < 64; ++attempt)
            {
                const float candidateX = extraXDistribution(randomEngine);
                const bool hasSpace = std::ranges::all_of(
                    rowPlatformXs,
                    [candidateX, platformWidth](const float existingX)
                    {
                        return std::abs(candidateX - existingX) >= platformWidth + 50.f;
                    });
                if (hasSpace)
                {
                    extraPlatformX = candidateX;
                    break;
                }
            }

            if (extraPlatformX)
            {
                platforms.emplace_back(*extraPlatformX, platformY, platformWidth, 16.f, true);
                TrySpawnItemOnPlatform(platforms.size() - 1);
                if (movingPlatformsEnabled && shouldMove(randomEngine))
                    StartMovingPlatform(platforms.back());
                rowPlatformXs.push_back(*extraPlatformX);
                rowPlatformIndices.push_back(platforms.size() - 1);
            }
        }

        if (extraPlatformCount > 0 && currentHeight > 1500.f)
        {
            std::bernoulli_distribution shouldSpawnDoor(0.1);
            if (shouldSpawnDoor(randomEngine))
            {
                std::vector<std::size_t> movingPlatformIndices;
                std::ranges::copy_if(
                    rowPlatformIndices,
                    std::back_inserter(movingPlatformIndices),
                    [this](const std::size_t platformIndex)
                    {
                        return platforms[platformIndex].IsMoving();
                    });

                if (!movingPlatformIndices.empty())
                {
                    std::uniform_int_distribution<std::size_t> platformDistribution(
                        0,
                        movingPlatformIndices.size() - 1);
                    platforms[movingPlatformIndices[platformDistribution(randomEngine)]]
                        .AddDoor();
                }
            }
        }
    }
}

void LevelGenerator::EnableMovingPlatforms()
{
    movingPlatformsEnabled = true;
}

void LevelGenerator::Update(const float deltaTime)
{
    for (auto& platform : platforms)
        platform.Update(deltaTime);

    for (auto& [platformIndex, item] : items)
    {
        const auto platformBounds = platforms[platformIndex].GetBounds();
        const auto itemSize = item->GetBounds().size;
        item->SetPosition({
            platformBounds.position.x + (platformBounds.size.x - itemSize.x) / 2.f,
            platformBounds.position.y - itemSize.y
        });
    }
}

void LevelGenerator::DrawItems(Renderer& renderer) const
{
    for (const auto& [platformIndex, item] : items)
        item->Draw(renderer);
}

std::unique_ptr<Item> LevelGenerator::TryCollectItem(const Rectangle playerBounds)
{
    const auto item = std::ranges::find_if(
        items,
        [playerBounds](const auto& platformItem)
        {
            const auto itemBounds = platformItem.second->GetBounds();
            return playerBounds.position.x < itemBounds.position.x + itemBounds.size.x &&
                playerBounds.position.x + playerBounds.size.x > itemBounds.position.x &&
                playerBounds.position.y < itemBounds.position.y + itemBounds.size.y &&
                playerBounds.position.y + playerBounds.size.y > itemBounds.position.y;
        });
    if (item == items.end())
        return {};

    auto collectedItem = std::move(item->second);
    items.erase(item);
    return collectedItem;
}

void LevelGenerator::RemoveBelowCamera(const float cameraOffset)
{
    const float cameraBottom = windowHeight - cameraOffset;
    constexpr auto removedPlatform = std::numeric_limits<std::size_t>::max();
    std::vector<std::size_t> retainedPlatformIndices(platforms.size(), removedPlatform);
    std::vector<Platform> retainedPlatforms;
    retainedPlatforms.reserve(platforms.size());

    for (std::size_t index = 0; index < platforms.size(); ++index)
    {
        if (platforms[index].GetBounds().position.y <= cameraBottom)
        {
            retainedPlatformIndices[index] = retainedPlatforms.size();
            retainedPlatforms.push_back(std::move(platforms[index]));
        }
    }

    std::erase_if(
        items,
        [&retainedPlatformIndices, removedPlatform](const auto& platformItem)
        {
            return retainedPlatformIndices[platformItem.first] == removedPlatform;
        });
    for (auto& [platformIndex, item] : items)
        platformIndex = retainedPlatformIndices[platformIndex];

    platforms = std::move(retainedPlatforms);
}

const std::vector<Platform>& LevelGenerator::GetPlatforms() const
{
    return platforms;
}
