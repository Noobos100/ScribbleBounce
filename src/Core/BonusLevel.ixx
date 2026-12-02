export module BonusLevel;

import std;
import Renderer;
import Platform;
import Item;
import Spike;

/// Creates and updates the moving platforms used in the bonus level.
export class BonusLevel
{
    float windowWidth;
    float windowHeight;
    std::mt19937 randomEngine;
    std::vector<Platform> platforms;
    std::vector<Spike> spikes;
    std::unique_ptr<Item> endItem;

public:
    BonusLevel(float windowWidth, float windowHeight);

    /// Generates a fresh bonus route.
    void Start(std::unique_ptr<Item> endItem);

    /// Advances the bonus platforms and spikes.
    void Update(float deltaTime);

    /// Draws the bonus platforms, spikes, and end item.
    void Draw(Renderer& renderer) const;

    /// Returns whether the given bounds overlap a spike.
    bool IsPlayerTouchingSpikes(Rectangle playerBounds) const;

    /// Returns and removes the end item if it overlaps the player.
    std::unique_ptr<Item> TryCollectItem(Rectangle playerBounds);

    /// Returns the horizontal player bounds for the bonus route.
    float GetWorldWidth() const;

    /// Returns the bonus route platforms.
    const std::vector<Platform>& GetPlatforms() const;
};
