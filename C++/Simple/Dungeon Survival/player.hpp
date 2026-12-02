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
// drink the requested number of potions; false if the amount is invalid, none remain, or health is full
bool usePotion(Player& player, int amount);
// put an item in the inventory, stacking matching items
void addItem(Player& player, const Item& item);
// "Treasure", "Weapon", "Armour" or "Pouch"
std::string itemTypeName(ItemType type);
// print health, attack, defence, potions and gold
void displayPlayerStats(const Player& player);
// print every collected item, or a message if there are none
void displayInventory(const Player& player);

#endif
