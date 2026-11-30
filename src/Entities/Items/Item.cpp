module Item;

Item::Item(const Rectangle bounds)
    : bounds(bounds)
{
}

Rectangle Item::GetBounds() const
{
    return bounds;
}

void Item::SetPosition(const Vector2 position)
{
    bounds.position = position;
}
