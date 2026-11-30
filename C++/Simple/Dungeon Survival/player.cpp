#include "player.hpp"

#include <algorithm>
#include <iostream>
#include <string>

Player createPlayer([[maybe_unused]] const std::string& name) {
    // TODO: fill every field from the PLAYER_START_ constants
    return Player{};
}

bool isPlayerAlive([[maybe_unused]] const Player& player) {
    // TODO
    return false;
}

int healPlayer([[maybe_unused]] Player& player, [[maybe_unused]] int amount) {
    // TODO: cap at maxHealth, return the difference
    return 0;
}

bool usePotion([[maybe_unused]] Player& player) {
    // TODO: check potions left and full health first, then heal POTION_HEAL_AMOUNT
    return false;
}

void addItem([[maybe_unused]] Player& player, [[maybe_unused]] const Item& item) {
    // TODO
}

std::string itemTypeName([[maybe_unused]] ItemType type) {
    // TODO: switch on type
    return "";
}

void displayPlayerStats([[maybe_unused]] const Player& player) {
    // TODO
}

void displayInventory([[maybe_unused]] const Player& player) {
    // TODO: numbered list (i + 1), handle an empty inventory
}
