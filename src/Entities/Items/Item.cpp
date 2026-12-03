module Item;

import std;

namespace
{
    constexpr std::array itemDefinitions{
        ItemDefinition{
            .type = ItemType::Heart,
            .effect = ItemEffect::GrantRetry,
            .rarityCoefficient = .19f,
            .size = {.x = 20.f, .y = 20.f}
        },
        ItemDefinition{
            .type = ItemType::PurpleShoes,
            .effect = ItemEffect::JumpBoost,
            .effectDurationSeconds = 15.f,
            .rarityCoefficient = .38f,
            .size = {.x = 22.f, .y = 16.f}
        },
        ItemDefinition{
            .type = ItemType::Anvil,
            .effect = ItemEffect::SuppressJump,
            .effectDurationSeconds = 10.f,
            .rarityCoefficient = .285f,
            .size = {.x = 24.f, .y = 24.f}
        },
        ItemDefinition{
            .type = ItemType::YellowStar,
            .effect = ItemEffect::GrantInvincibility,
            .effectDurationSeconds = 10.f,
            .rarityCoefficient = .145f,
            .size = {.x = 24.f, .y = 24.f}
        },
        ItemDefinition{
            .type = ItemType::FourLeafClover,
            .effect = ItemEffect::IncreaseLuck,
            // on ne peut avoir les trèfles que dans les niv bonus
            .rarityCoefficient = 0,
            .size = {.x = 24.f, .y = 24.f}
        }
    };
}

std::span<const ItemDefinition> GetItemDefinitions()
{
    return itemDefinitions;
}

const ItemDefinition& GetItemDefinition(const ItemType type)
{
    const auto definition = std::ranges::find(
        itemDefinitions,
        type,
        &ItemDefinition::type);
    if (definition != itemDefinitions.end())
        return *definition;
    throw std::invalid_argument("Unknown item type.");
}

std::unique_ptr<Item> Item::CreateRandom(
    std::mt19937& randomEngine,
    const Vector2 position,
    const float luck)
{
    const float boundedLuck = std::clamp(luck, 0.f, 1.f);
    const float rarityExponent = 1.f - boundedLuck;
    std::vector<const ItemDefinition*> eligibleDefinitions;
    std::vector<double> weights;
    eligibleDefinitions.reserve(itemDefinitions.size());
    weights.reserve(itemDefinitions.size());
    for (const auto& definition : itemDefinitions)
    {
        if (definition.type == ItemType::FourLeafClover)
            continue;

        eligibleDefinitions.push_back(&definition);
        weights.push_back(std::pow(definition.rarityCoefficient, rarityExponent));
    }

    std::discrete_distribution<std::size_t> itemDistribution(
        weights.begin(),
        weights.end());
    const auto& definition = *eligibleDefinitions[itemDistribution(randomEngine)];
    return std::make_unique<Item>(definition.type, position);
}

Item::Item(const ItemType type, const Vector2 position)
    : bounds{position, GetItemDefinition(type).size},
      definition(GetItemDefinition(type))
{
}

void Item::Draw(Renderer& renderer) const
{
    const auto position = bounds.position;
    switch (definition.type)
    {
        case ItemType::Heart:
        {
            constexpr Color heartColor{255, 105, 180};
            renderer.DrawCircle({position.x + 6.f, position.y + 6.f}, 6.f, heartColor);
            renderer.DrawCircle({position.x + 14.f, position.y + 6.f}, 6.f, heartColor);
            renderer.DrawRectangle(
                {.position = {position.x + 3.f, position.y + 5.f}, .size = {14.f, 8.f}},
                heartColor);
            renderer.DrawRectangle(
                {.position = {position.x + 4.f, position.y + 12.f}, .size = {12.f, 3.f}},
                heartColor);
            renderer.DrawRectangle(
                {.position = {position.x + 6.f, position.y + 15.f}, .size = {8.f, 2.f}},
                heartColor);
            renderer.DrawRectangle(
                {.position = {position.x + 8.f, position.y + 17.f}, .size = {4.f, 2.f}},
                heartColor);
            break;
        }
        case ItemType::PurpleShoes:
        {
            constexpr Color purple{145, 55, 210};
            constexpr Color highlight{205, 135, 255};
            renderer.DrawRectangle({{position.x + 2.f, position.y + 10.f}, {17.f, 4.f}}, purple);
            renderer.DrawRectangle({{position.x + 7.f, position.y + 6.f}, {10.f, 5.f}}, purple);
            renderer.DrawRectangle({{position.x + 5.f, position.y + 14.f}, {16.f, 2.f}}, highlight);
            renderer.DrawRectangle({{position.x + 7.f, position.y + 3.f}, {4.f, 5.f}}, highlight);
            renderer.DrawRectangle({{position.x + 2.f, position.y + 11.f}, {4.f, 3.f}}, highlight);
            break;
        }
        case ItemType::Anvil:
        {
            constexpr Color iron{90, 100, 110};
            constexpr Color highlight{175, 185, 195};
            renderer.DrawRectangle({{position.x + 3.f, position.y + 4.f}, {18.f, 7.f}}, iron);
            renderer.DrawRectangle({{position.x + 7.f, position.y + 11.f}, {10.f, 6.f}}, iron);
            renderer.DrawRectangle({{position.x + 3.f, position.y + 17.f}, {18.f, 4.f}}, iron);
            renderer.DrawRectangle({{position.x + 5.f, position.y + 5.f}, {14.f, 2.f}}, highlight);
            break;
        }
        case ItemType::YellowStar:
        {
            constexpr Color gold{255, 190, 0};
            constexpr Color highlight{255, 240, 100};
            renderer.DrawRectangle({{position.x + 10.f, position.y}, {4.f, 7.f}}, gold);
            renderer.DrawRectangle({{position.x + 8.f, position.y + 6.f}, {8.f, 5.f}}, gold);
            renderer.DrawRectangle({{position.x + 3.f, position.y + 9.f}, {18.f, 5.f}}, gold);
            renderer.DrawRectangle({{position.x, position.y + 12.f}, {24.f, 4.f}}, gold);
            renderer.DrawRectangle({{position.x + 4.f, position.y + 16.f}, {16.f, 4.f}}, gold);
            renderer.DrawRectangle({{position.x + 6.f, position.y + 20.f}, {5.f, 4.f}}, gold);
            renderer.DrawRectangle({{position.x + 13.f, position.y + 20.f}, {5.f, 4.f}}, gold);
            renderer.DrawRectangle({{position.x + 11.f, position.y + 3.f}, {2.f, 7.f}}, highlight);
            break;
        }
        case ItemType::FourLeafClover:
        {
            constexpr Color green{35, 155, 65};
            constexpr Color highlight{95, 205, 105};
            renderer.DrawRectangle({{position.x + 11.f, position.y + 15.f}, {3.f, 8.f}}, green);
            renderer.DrawCircle({position.x + 7.f, position.y + 7.f}, 5.f, green);
            renderer.DrawCircle({position.x + 17.f, position.y + 7.f}, 5.f, highlight);
            renderer.DrawCircle({position.x + 7.f, position.y + 17.f}, 5.f, highlight);
            renderer.DrawCircle({position.x + 17.f, position.y + 17.f}, 5.f, green);
            renderer.DrawCircle({position.x + 12.f, position.y + 12.f}, 2.f, green);
            break;
        }
    }
}

void Item::OnPickedUp(ItemPickupHandler& handler) const
{
    handler.ApplyItemEffect(definition.effect, definition.effectDurationSeconds);
}

bool Item::Overlaps(const Rectangle otherBounds) const
{
    return bounds.position.x < otherBounds.position.x + otherBounds.size.x &&
        bounds.position.x + bounds.size.x > otherBounds.position.x &&
        bounds.position.y < otherBounds.position.y + otherBounds.size.y &&
        bounds.position.y + bounds.size.y > otherBounds.position.y;
}

Rectangle Item::GetBounds() const
{
    return bounds;
}

void Item::SetPosition(const Vector2 position)
{
    bounds.position = position;
}
