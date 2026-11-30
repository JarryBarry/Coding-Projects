#include "combat.hpp"

#include <algorithm>
#include <iostream>
#include "enemy.hpp"
#include "input_utils.hpp"
#include "player.hpp"
#include "random_utils.hpp"

CombatResult runCombat([[maybe_unused]] Player& player, [[maybe_unused]] Enemy& enemy) {
    // TODO: loop; Invalid -> ask again without an enemy turn; check deaths after each side
    return CombatResult::PlayerDied;
}

int calculateDamage([[maybe_unused]] int attack, [[maybe_unused]] int defence) {
    // TODO
    return 0;
}

void applyDamage([[maybe_unused]] int& health, [[maybe_unused]] int damage) {
    // TODO
}

void displayCombatStatus([[maybe_unused]] const Player& player, [[maybe_unused]] const Enemy& enemy) {
    // TODO
}

void displayCombatMenu() {
    // TODO
}

CombatAction chooseCombatAction() {
    // TODO: readNumber over the CombatAction range, then static_cast
    return CombatAction::Attack;
}

TurnResult playerTurn([[maybe_unused]] Player& player, [[maybe_unused]] Enemy& enemy, [[maybe_unused]] CombatAction action) {
    // TODO: switch on action; an attack doubles defence if enemy.isDefending, then resets it
    return TurnResult::Done;
}

TurnResult enemyTurn([[maybe_unused]] Player& player, [[maybe_unused]] Enemy& enemy) {
    // TODO: switch on chooseEnemyAction(enemy)
    return TurnResult::Done;
}

bool attemptFlee() {
    // TODO
    return false;
}
