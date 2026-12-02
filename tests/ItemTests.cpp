#include <catch2/catch_test_macros.hpp>

import std;
import Item;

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
