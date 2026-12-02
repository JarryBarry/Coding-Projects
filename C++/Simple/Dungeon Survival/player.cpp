#include "player.hpp"

#include <algorithm>
#include <iostream>
#include <string>

Player createPlayer([[maybe_unused]] const std::string& name) {
    // fill every field from the PLAYER_START_ constants
    Player newPlayer{};
    newPlayer.name = name;
    newPlayer.health = PLAYER_START_HEALTH;
    newPlayer.maxHealth = PLAYER_START_HEALTH;
    newPlayer.attack = PLAYER_START_ATTACK;
    newPlayer.defence = PLAYER_START_DEFENCE;
    newPlayer.potions = PLAYER_START_POTIONS;
    newPlayer.gold = PLAYER_START_GOLD;
    return newPlayer;
}

bool isPlayerAlive([[maybe_unused]] const Player& player) {
    return player.health != 0;
}

int healPlayer([[maybe_unused]] Player& player, [[maybe_unused]] int amount) {
    // cap at maxHealth, return the difference
    if(player.health + amount > player.maxHealth){
        int difference = player.maxHealth - player.health;
        player.health = player.maxHealth;
        return difference;
    }
    player.health = player.health + amount;
    return amount;
}

bool usePotion([[maybe_unused]] Player& player) {
    // check potions left and full health first, then heal POTION_HEAL_AMOUNT
    if(player.potions < 1){
        std::cout << "You have no potions left.\n";
        return false;
    }else if(player.health == player.maxHealth){
        std::cout << "You are already at full health this would just be a waste.\n";
        return false;
    }
    player.potions = player.potions - 1;
    std::cout << "You've used a potion you have " << player.potions << " left.\n";
    healPlayer(player, POTION_HEAL_AMOUNT);
    return true;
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
    std::cout << "Player Stats\n" <<"Player Name: " << player.name << "\nCurrent Health: " << player.health 
        << "\nMax Health: " << player.maxHealth << "\nAttack Points: " << player.attack 
        << "\nDefence Points: " << player.defence << "\nPotions: " << player.potions
        << "\nGold: " << player.gold << "\n";
}

void displayInventory([[maybe_unused]] const Player& player) {
    // TODO: numbered list (i + 1), handle an empty inventory
}
