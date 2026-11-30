#ifndef GAME_HPP
#define GAME_HPP

#include "game_data.hpp"

// main menu choices; numbers match the menu
enum class MenuOption { Explore = 1, ViewStats, ViewInventory, UsePotion, VisitShop, Quit };

// print the game title and a short intro
void displayTitle();
// print the main menu options
void displayMainMenu();
// print how the run went: died or quit, victories, gold, rooms, items
void displayGameSummary(const Player& player, const GameStats& stats);

#endif
