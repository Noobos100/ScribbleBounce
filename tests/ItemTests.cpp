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

TEST_CASE("Item rarity coefficients add up to at least 0.99")
{
    const auto itemDefinitions = GetItemDefinitions();
    float totalRarityCoefficient{};
    for (const auto& definition : itemDefinitions)
        totalRarityCoefficient += definition.rarityCoefficient;

    std::cout << "Total rarity coefficient is " << totalRarityCoefficient << std::endl;
    CHECK(totalRarityCoefficient <= 1);
    CHECK(totalRarityCoefficient >= .99f);
}

TEST_CASE("Four-leaf clover increases luck")
{
    const auto& clover = GetItemDefinition(ItemType::FourLeafClover);

    CHECK(clover.effect == ItemEffect::IncreaseLuck);
    CHECK(clover.rarityCoefficient > 0.f);
}

TEST_CASE("Luck increases the chance of rarer items")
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
        if (pickupHandler.lastEffect == ItemEffect::GrantInvincibility ||
            pickupHandler.lastEffect == ItemEffect::IncreaseLuck)
        {
            ++baselineRareItems;
        }

        const auto luckyItem = Item::CreateRandom(luckyEngine, {}, 1.f);
        luckyItem->OnPickedUp(pickupHandler);
        if (pickupHandler.lastEffect == ItemEffect::GrantInvincibility ||
            pickupHandler.lastEffect == ItemEffect::IncreaseLuck)
        {
            ++luckyRareItems;
        }
    }

    CHECK(luckyRareItems > baselineRareItems);
}
