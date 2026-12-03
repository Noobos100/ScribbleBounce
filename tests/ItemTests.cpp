#include <catch2/catch_test_macros.hpp>

import std;
import Item;

namespace
{
    class RecordingPickupHandler final : public ItemPickupHandler
    {
    public:
        ItemEffect lastEffect{};

        void ApplyItemEffect(
            const ItemEffect effect,
            std::optional<float>) override
        {
            lastEffect = effect;
        }
    };
}

TEST_CASE("Item rarity coefficients add up to 1")
{
    const auto itemDefinitions = GetItemDefinitions();
    float totalRarityCoefficient{};
    for (const auto& definition : itemDefinitions)
        totalRarityCoefficient += definition.rarityCoefficient;

    CHECK(totalRarityCoefficient == 1.f);
}

TEST_CASE("Four-leaf clover stays out of the random item pool")
{
    const auto& clover = GetItemDefinition(ItemType::FourLeafClover);

    CHECK(clover.effect == ItemEffect::IncreaseLuck);
    CHECK(clover.rarityCoefficient == 0.f);
}

TEST_CASE("Luck increases the chance of rarer non-clover items")
{
    constexpr std::size_t sampleCount = 10000;
    std::mt19937 baselineEngine{42};
    std::mt19937 luckyEngine{42};
    RecordingPickupHandler pickupHandler;
    std::size_t baselineRareItems{};
    std::size_t luckyRareItems{};

    for (std::size_t index = 0; index < sampleCount; ++index)
    {
        const auto baselineItem = Item::CreateRandom(baselineEngine, {}, 0.f);
        baselineItem->OnPickedUp(pickupHandler);
        if (pickupHandler.lastEffect == ItemEffect::GrantInvincibility)
        {
            ++baselineRareItems;
        }

        const auto luckyItem = Item::CreateRandom(luckyEngine, {}, 1.f);
        luckyItem->OnPickedUp(pickupHandler);
        if (pickupHandler.lastEffect == ItemEffect::GrantInvincibility)
        {
            ++luckyRareItems;
        }
    }

    CHECK(luckyRareItems > baselineRareItems);
}

TEST_CASE("Random items never include four-leaf clovers")
{
    constexpr std::size_t sampleCount = 10000;
    std::mt19937 randomEngine{42};
    RecordingPickupHandler pickupHandler;
    bool foundClover{};

    for (std::size_t index = 0; index < sampleCount; ++index)
    {
        const auto item = Item::CreateRandom(randomEngine, {}, 1.f);
        item->OnPickedUp(pickupHandler);
        if (pickupHandler.lastEffect == ItemEffect::IncreaseLuck)
        {
            foundClover = true;
            break;
        }
    }

    CHECK_FALSE(foundClover);
}
