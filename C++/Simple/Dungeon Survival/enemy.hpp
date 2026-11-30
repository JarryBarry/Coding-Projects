#ifndef ENEMY_HPP
#define ENEMY_HPP

#include "game_data.hpp"

// what an enemy decides to do on its turn
enum class EnemyAction { Attack, HeavyAttack, Defend, Regenerate, Flee };

// difficulty level from the number of victories, starting at 1
int getDifficultyLevel(int victories);
// pick an enemy type that is allowed at this difficulty level
EnemyType randomEnemyType(int difficultyLevel);
// build an enemy from its type's base stats, scaled up by difficulty
Enemy createEnemy(EnemyType type, int difficultyLevel);
// true while the enemy has health left
bool isEnemyAlive(const Enemy& enemy);
// percentage of health left, 0 to 100
int healthPercent(int health, int maxHealth);
// choose this turn's action from the enemy's current stats
EnemyAction chooseEnemyAction(const Enemy& enemy);

#endif
