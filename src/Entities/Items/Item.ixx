module;
export module Item;

import Renderer;

/// Provides game actions that collectible items can invoke.
export class ItemPickupHandler
{
public:
    virtual ~ItemPickupHandler() = default;

    virtual void GrantRetry() = 0;
};

/// A world-space collectible item.
export class Item
{
    Rectangle bounds;

protected:
    explicit Item(Rectangle bounds);

public:
    virtual ~Item() = default;

    virtual void Draw(Renderer& renderer) const = 0;
    virtual void OnPickedUp(ItemPickupHandler& handler) const = 0;

    Rectangle GetBounds() const;
    void SetPosition(Vector2 position);
};
