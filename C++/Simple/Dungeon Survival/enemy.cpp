#include "enemy.hpp"

#include <string>
#include "random_utils.hpp"

int getDifficultyLevel([[maybe_unused]] int victories) {
    // TODO: 1 + victories / VICTORIES_PER_LEVEL
    return -1;
}

EnemyType randomEnemyType([[maybe_unused]] int difficultyLevel) {
    // TODO: level 1 Goblin/Skeleton, level 2 adds Orc, level 3+ adds Troll
    return EnemyType::Goblin;
}

Enemy createEnemy([[maybe_unused]] EnemyType type, [[maybe_unused]] int difficultyLevel) {
    // TODO: switch on type for base stats (README table), then apply STAT_GROWTH_PERCENT
    return Enemy{};
}

bool isEnemyAlive([[maybe_unused]] const Enemy& enemy) {
    // TODO
    return false;
}

int healthPercent([[maybe_unused]] int health, [[maybe_unused]] int maxHealth) {
    // TODO: watch out for integer division and maxHealth of 0
    return -1;
}

EnemyAction chooseEnemyAction([[maybe_unused]] const Enemy& enemy) {
    // TODO: check the rules in README order: Flee, Regenerate, HeavyAttack, Defend, else Attack
    return EnemyAction::Attack;
}
