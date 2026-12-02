#include "game.hpp"

#include <iostream>

void displayTitle() {
    // display game title
    std::cout << "Dungeon Survival\n";
    std::cout << "A Text-Based Roguelike: Collect and Stack Items\n";
}

void displayMainMenu() {
    // display main menu options
    std::cout << "Choose your next move:\n"
              << static_cast<int>(MenuOption::Explore) << ". Explore\n"
              << static_cast<int>(MenuOption::ViewStats) << ". View Stats\n"
              << static_cast<int>(MenuOption::ViewInventory) << ". View Inventory\n"
              << static_cast<int>(MenuOption::UsePotion) << ". Use Potion\n"
              << static_cast<int>(MenuOption::VisitShop) << ". Visit Shop\n"
              << static_cast<int>(MenuOption::Quit) << ". Quit\n";
}

void displayGameSummary([[maybe_unused]] const Player& player, [[maybe_unused]] const GameStats& stats) {
    // TODO
}
