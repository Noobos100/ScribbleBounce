module;
export module Item;

import std;
import Renderer;

export enum class ItemType
{
    Heart,
    PurpleShoes,
    Anvil,
    YellowStar,
    FourLeafClover
};

export enum class ItemEffect
{
    GrantRetry,
    JumpBoost,
    SuppressJump,
    GrantInvincibility,
    IncreaseLuck
};

export struct ItemDefinition
{
    ItemType type;
    ItemEffect effect;
    std::optional<float> effectDurationSeconds;
    float rarityCoefficient;
    Vector2 size;
};

export std::span<const ItemDefinition> GetItemDefinitions();
export const ItemDefinition& GetItemDefinition(ItemType type);

/// Provides game actions that collectible items can invoke.
export class ItemPickupHandler
{
public:
    virtual ~ItemPickupHandler() = default;

    virtual void ApplyItemEffect(
        ItemEffect effect,
        std::optional<float> durationSeconds) = 0;
};

/// A world-space collectible item defined by data rather than a dedicated subclass.
export class Item
{
    Rectangle bounds;
    const ItemDefinition& definition;

public:
    Item(ItemType type, Vector2 position);

    static std::unique_ptr<Item> CreateRandom(
        std::mt19937& randomEngine,
        Vector2 position,
        float luck = 0.f);

    void Draw(Renderer& renderer) const;
    void OnPickedUp(ItemPickupHandler& handler) const;
    bool Overlaps(Rectangle otherBounds) const;

    Rectangle GetBounds() const;
    void SetPosition(Vector2 position);
};
