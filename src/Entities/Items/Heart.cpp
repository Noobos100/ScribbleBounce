module Heart;

import Item;
import Renderer;

Heart::Heart(const Vector2 position)
    : Item({position, {20.f, 20.f}})
{
}

void Heart::Draw(Renderer& renderer) const
{
    constexpr Color heartColor{255, 105, 180};
    const auto bounds = GetBounds();
    const auto position = bounds.position;

    renderer.DrawCircle({position.x + 6.f, position.y + 6.f}, 6.f, heartColor);
    renderer.DrawCircle({position.x + 14.f, position.y + 6.f}, 6.f, heartColor);
    renderer.DrawRectangle(
        {{position.x + 3.f, position.y + 5.f}, {14.f, 8.f}},
        heartColor);
    renderer.DrawRectangle(
        {{position.x + 4.f, position.y + 12.f}, {12.f, 3.f}},
        heartColor);
    renderer.DrawRectangle(
        {{position.x + 6.f, position.y + 15.f}, {8.f, 2.f}},
        heartColor);
    renderer.DrawRectangle(
        {{position.x + 8.f, position.y + 17.f}, {4.f, 2.f}},
        heartColor);
}

void Heart::OnPickedUp(ItemPickupHandler& handler) const
{
    handler.GrantRetry();
}
