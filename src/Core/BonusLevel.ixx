export module BonusLevel;

import std;
import Renderer;
import Platform;
import Item;

/// Creates and updates the moving platforms used in the bonus level.
export class BonusLevel
{
    float windowWidth;
    std::mt19937 randomEngine;
    std::vector<Platform> platforms;
    std::unique_ptr<Item> endItem;

public:
    explicit BonusLevel(float windowWidth);

    /// Generates a fresh bonus route.
    void Start(std::unique_ptr<Item> endItem);

    /// Advances the bonus platforms.
    void Update(float deltaTime);

    /// Draws the bonus platforms and end item.
    void Draw(Renderer& renderer) const;

    /// Returns and removes the end item if it overlaps the player.
    std::unique_ptr<Item> TryCollectItem(Rectangle playerBounds);

    /// Returns the horizontal player bounds for the bonus route.
    float GetWorldWidth() const;

    /// Returns the bonus route platforms.
    const std::vector<Platform>& GetPlatforms() const;
};
