#include "exploration.hpp"

#include <iostream>
#include <vector>
#include "combat.hpp"
#include "enemy.hpp"
#include "player.hpp"
#include "random_utils.hpp"

void explore([[maybe_unused]] Player& player, [[maybe_unused]] GameStats& stats) {
    // TODO: count the room, switch on rollExploreEvent()
}

ExploreEvent rollExploreEvent() {
    // TODO: roll 1 to 100 and compare against running totals of the chances
    return ExploreEvent::Nothing;
}

void handleEnemyEncounter([[maybe_unused]] Player& player, [[maybe_unused]] GameStats& stats) {
    // TODO: switch on the CombatResult from runCombat
}

void awardVictory([[maybe_unused]] Player& player, [[maybe_unused]] GameStats& stats, [[maybe_unused]] const Enemy& enemy) {
    // TODO
}

Item rollLoot() {
    std::vector<Item> lootItems = {
        {"Gold Ring", ItemType::Treasure, 1, 10},
        {"Iron Sword", ItemType::Weapon, 1, 3},
        {"Leather Armour", ItemType::Armour, 1, 2},
        {"Pouch", ItemType::Pouch, 1, 1}
    };

    int index = rollRange(0, static_cast<int>(lootItems.size()) - 1);
    return lootItems[index];
}

void handleLoot(Player& player, GameStats& stats) {
    Item item = rollLoot();
    addItem(player, item);
    stats.itemsFound++;

    std::cout << "You found " << item.name << ".\n";
    if (item.type == ItemType::Pouch) {
        std::cout << "It increases your potion capacity to "
                  << player.maxPotions << ".\n";
    }
}

void handleHealingSpring([[maybe_unused]] Player& player) {
    // TODO: report how much healPlayer actually healed
}

void handleGoldFind([[maybe_unused]] Player& player, [[maybe_unused]] GameStats& stats) {
    // TODO
}
