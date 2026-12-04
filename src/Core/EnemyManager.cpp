module EnemyManager;

import Bird;
import BadBunny;
import std;

EnemyManager::EnemyManager(const float windowWidth, const float windowHeight)
    : windowWidth(windowWidth),
      windowHeight(windowHeight)
{
}

void EnemyManager::Reset()
{
    enemies.clear();
    spawnTimer = 0.f;
    nextSpawnInterval = 0.f;
    spawningStarted = false;
}

void EnemyManager::SpawnBirds(
    const float currentHeight,
    const float cameraOffset,
    const Vector2 targetPosition,
    const float luck)
{
    const float spawnY = -cameraOffset;
    constexpr float birdWidth = 32.f;
    const float maximumSpawnX = std::max(0.f, windowWidth - birdWidth);
    std::uniform_real_distribution spawnXDistribution(0.f, maximumSpawnX);
    const auto spawnBird = [this, targetPosition, spawnY, &spawnXDistribution]
    {
        enemies.push_back(std::make_unique<Bird>(
            Vector2{spawnXDistribution(randomEngine), spawnY},
            targetPosition));
    };

    std::bernoulli_distribution spawnPairDistribution(0.25);
    if (spawnPairDistribution(randomEngine))
    {
        spawnBird();
        spawnBird();
    }
    else
    {
        spawnBird();
    }

    constexpr float heightAtMinimumInterval = 6000.f;
    const float spawnProgress = std::clamp(
        (currentHeight - 2000.f) / (heightAtMinimumInterval - 2000.f),
        0.f,
        1.f);
    const float boundedLuck = std::clamp(luck, 0.f, 1.f);
    const float spawnIntervalMultiplier = 1.f + boundedLuck;
    const float minimumInterval = (5.f - spawnProgress) * spawnIntervalMultiplier;
    const float maximumInterval = (8.f - 4.f * spawnProgress) * spawnIntervalMultiplier;
    std::uniform_real_distribution intervalDistribution(minimumInterval, maximumInterval);
    nextSpawnInterval = intervalDistribution(randomEngine);
    spawnTimer = 0.f;
}

void EnemyManager::Update(
    const float deltaTime,
    const float currentHeight,
    const float cameraOffset,
    const Vector2 targetPosition,
    const std::span<const Platform> newPlatforms,
    const float luck)
{
    if (currentHeight >= 2000.f)
    {
        if (!spawningStarted)
        {
            spawningStarted = true;
            SpawnBirds(currentHeight, cameraOffset, targetPosition, luck);
        }
        else
        {
            spawnTimer += deltaTime;
            if (spawnTimer >= nextSpawnInterval)
                SpawnBirds(currentHeight, cameraOffset, targetPosition, luck);
        }
    }

    SpawnBadBunnies(currentHeight, newPlatforms, luck);

    for (const auto& enemy : enemies)
        enemy->Update(deltaTime);
}

void EnemyManager::SpawnBadBunnies(
    const float currentHeight,
    const std::span<const Platform> newPlatforms,
    const float luck)
{
    if (currentHeight < 2000.f)
        return;

    constexpr float baseBadBunnyChance = 0.2f;
    const float badBunnyChance =
        baseBadBunnyChance * (1.f - std::clamp(luck, 0.f, 1.f));
    std::bernoulli_distribution shouldSpawnBadBunny(badBunnyChance);

    for (const auto& platform : newPlatforms)
    {
        const auto platformBounds = platform.GetBounds();
        if (platform.IsMoving())
            continue;

        if (shouldSpawnBadBunny(randomEngine))
            enemies.push_back(std::make_unique<BadBunny>(platformBounds));
    }
}

void EnemyManager::RemoveBelowCamera(const float cameraOffset)
{
    const float cameraBottom = windowHeight - cameraOffset;
    std::erase_if(
        enemies,
        [cameraBottom](const std::unique_ptr<Enemy>& enemy)
        {
            return enemy->GetBounds().position.y > cameraBottom;
        });
}

std::vector<std::unique_ptr<Enemy>>& EnemyManager::GetEnemies()
{
    return enemies;
}

bool EnemyManager::HasBadBunnyOnPlatform(const Rectangle platformBounds) const
{
    constexpr float verticalTolerance = 0.1f;
    const float platformRight = platformBounds.position.x + platformBounds.size.x;

    return std::ranges::any_of(
        enemies,
        [platformBounds, platformRight](const std::unique_ptr<Enemy>& enemy)
        {
            if (!enemy->IsLethal())
                return false;

            const auto enemyBounds = enemy->GetBounds();
            const float enemyBottom = enemyBounds.position.y + enemyBounds.size.y;
            const float enemyRight = enemyBounds.position.x + enemyBounds.size.x;
            return std::abs(enemyBottom - platformBounds.position.y) <= verticalTolerance &&
                enemyBounds.position.x < platformRight &&
                enemyRight > platformBounds.position.x;
        });
}

void EnemyManager::Draw(Renderer& renderer) const
{
    for (const auto& enemy : enemies)
        enemy->Draw(renderer);
}
