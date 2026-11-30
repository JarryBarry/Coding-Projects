#ifndef PLAYER_HPP
#define PLAYER_HPP

#include <string>
#include "game_data.hpp"

// new player with the starting stats
Player createPlayer(const std::string& name);
// true while the player has health left
bool isPlayerAlive(const Player& player);
// add health up to maxHealth; returns how much was actually healed
int healPlayer(Player& player, int amount);
// drink one potion; false (with a message) if none left or already at full health
bool usePotion(Player& player);
// put an item in the inventory
void addItem(Player& player, const Item& item);
// "Treasure", "Weapon" or "Armour"
std::string itemTypeName(ItemType type);
// print health, attack, defence, potions and gold
void displayPlayerStats(const Player& player);
// print every collected item, or a message if there are none
void displayInventory(const Player& player);

#endif
