export module LevelGenerator;

import std;
import Platform;
import Renderer;
import Item;

/// Generates and maintains the platforms that make up one game level.
export class LevelGenerator
{
    float windowWidth;
    float windowHeight;
    float generationAnchorX;
    float generationAnchorWidth;
    float generationAnchorY;
    std::mt19937 randomEngine;
    std::vector<Platform> platforms;
    std::vector<std::pair<std::size_t, std::unique_ptr<Item>>> items;
    bool movingPlatformsEnabled{};
    std::size_t platformsUntilNextItem{};

    void StartMovingPlatform(Platform& platform);
    void ScheduleNextItem();
    void TrySpawnItemOnPlatform(std::size_t platformIndex, float luck);

public:
    LevelGenerator(float windowWidth, float windowHeight);

    /// Restores the starting platform and clears previously generated platforms.
    void Reset();

    /// Removes the door touched by the given player bounds and reports whether one was found.
    bool RemoveTouchedDoor(Rectangle playerBounds);

    /// Generates reachable platform rows above the camera's generation limit.
    void Generate(float cameraOffset, float currentHeight, float luck);

    /// Enables horizontal movement for a subset of optional platforms.
    void EnableMovingPlatforms();

    /// Advances any moving platforms by the elapsed time.
    void Update(float deltaTime);

    /// Draws items placed on generated platforms.
    void DrawItems(Renderer& renderer) const;

    /// Returns and removes an item if it overlaps the player.
    std::unique_ptr<Item> TryCollectItem(Rectangle playerBounds);

    /// Removes platforms below the bottom edge of the visible world.
    void RemoveBelowCamera(float cameraOffset);

    /// Returns the platform collection for collision detection and rendering.
    const std::vector<Platform>& GetPlatforms() const;
};
