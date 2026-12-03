export module EnemyManager;

import std;
import Enemy;
import Platform;
import Renderer;

/// Spawns, updates, draws, and removes active enemies.
export class EnemyManager
{
    float windowWidth;
    float windowHeight;
    std::mt19937 randomEngine{std::random_device{}()};
    std::vector<std::unique_ptr<Enemy>> enemies;
    float spawnTimer{};
    float nextSpawnInterval{};
    bool spawningStarted{};

    void SpawnBirds(
        float currentHeight,
        float cameraOffset,
        Vector2 targetPosition,
        float luck);
    void SpawnBadBunnies(
        float currentHeight,
        std::span<const Platform> newPlatforms,
        float luck);

public:
    EnemyManager(float windowWidth, float windowHeight);

    /// Clears all enemies and resets the spawn schedule.
    void Reset();

    /// Advances enemies and spawns them according to player height.
    void Update(
        float deltaTime,
        float currentHeight,
        float cameraOffset,
        Vector2 targetPosition,
        std::span<const Platform> newPlatforms,
        float luck);

    /// Removes enemies that have flown below the visible world.
    void RemoveBelowCamera(float cameraOffset);

    /// Returns active enemies for collision handling.
    std::vector<std::unique_ptr<Enemy>>& GetEnemies();

    /// Returns whether a lethal enemy is currently on the given platform.
    bool HasBadBunnyOnPlatform(Rectangle platformBounds) const;

    /// Draws all active enemies.
    void Draw(Renderer& renderer) const;
};
