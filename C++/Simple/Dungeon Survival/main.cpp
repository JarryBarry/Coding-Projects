#include <iostream>
#include <random>
#include <string>

#include "exploration.hpp"
#include "game.hpp"
#include "game_data.hpp"
#include "input_utils.hpp"
#include "player.hpp"
#include "random_utils.hpp"
#include "shop.hpp"

int main() {
    // a different game each run; use a fixed number like seedRandom(42) to repeat a test
    seedRandom(std::random_device{}());

    displayTitle();
    Player player = createPlayer(readLine("Enter your name:"));
    GameStats stats;

    // menu loop - stops on Quit or when the player dies
    MenuOption choice = MenuOption::Explore;
    while (choice != MenuOption::Quit && isPlayerAlive(player)) {
        displayMainMenu();
        choice = static_cast<MenuOption>(readNumber("Select an option:",
                                                    static_cast<int>(MenuOption::Explore),
                                                    static_cast<int>(MenuOption::Quit)));

        switch (choice) {
            case MenuOption::Explore: explore(player, stats); break;
            case MenuOption::ViewStats: displayPlayerStats(player); break;
            case MenuOption::ViewInventory: displayInventory(player); break;
            case MenuOption::UsePotion:
                if (player.potions > 0) {
                    int amount = readNumber("How many potions to use:", 1, player.potions);
                    usePotion(player, amount);
                } else {
                    usePotion(player, 0);
                }
                break;
            case MenuOption::VisitShop: visitShop(player); break;
            case MenuOption::Quit: std::cout << "You leave the dungeon.\n"; break;
            default: std::cout << "How did you get here?\n"; break;
        }
    }

    displayGameSummary(player, stats);
    return 0;
}
