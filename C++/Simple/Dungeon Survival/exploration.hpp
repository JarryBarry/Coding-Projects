#ifndef EXPLORATION_HPP
#define EXPLORATION_HPP

#include "game_data.hpp"

// what the player finds in a room
enum class ExploreEvent { EnemyEncounter, Loot, HealingSpring, Gold, Nothing };

// enter a new room and handle whatever is in it
void explore(Player& player, GameStats& stats);
// pick an event using the exploration chance constants
ExploreEvent rollExploreEvent();
// create an enemy for the current difficulty, fight it, handle the result
void handleEnemyEncounter(Player& player, GameStats& stats);
// give the enemy's gold and count the victory
void awardVictory(Player& player, GameStats& stats, const Enemy& enemy);
// pick a random item to find
Item rollLoot();
// find an item and add it to the inventory
void handleLoot(Player& player, GameStats& stats);
// heal a random amount
void handleHealingSpring(Player& player);
// find a random amount of gold
void handleGoldFind(Player& player, GameStats& stats);

#endif
