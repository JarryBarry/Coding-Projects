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
    // TODO: a small vector of possible items, pick one with rollRange
    return Item{};
}

void handleLoot([[maybe_unused]] Player& player, [[maybe_unused]] GameStats& stats) {
    // TODO
}

void handleHealingSpring([[maybe_unused]] Player& player) {
    // TODO: report how much healPlayer actually healed
}

void handleGoldFind([[maybe_unused]] Player& player, [[maybe_unused]] GameStats& stats) {
    // TODO
}
