module;
export module Heart;

import Renderer;
import Item;

/// A pink collectible that grants one retry when picked up.
export class Heart final : public Item
{
public:
    explicit Heart(Vector2 position);

    void Draw(Renderer& renderer) const override;
    void OnPickedUp(ItemPickupHandler& handler) const override;
};
