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

void addItem(Player& player, const Item& item) {
    // adds an item to your inventory
    player.inventory.push_back(item);
}

std::string itemTypeName(ItemType type) {
    // switch on type
    switch(type){
        case ItemType::Treasure:
            return "Treasure";
        case ItemType::Weapon:
            return "Weapon";
        case ItemType::Armour:
            return "Armour";
        default:
            return "Unknown Item? How'd you get this?...";

    }
}

void displayPlayerStats([[maybe_unused]] const Player& player) {
    // TODO
    std::cout << "Player Stats\n" <<"Player Name: " << player.name << "\nCurrent Health: " << player.health 
        << "\nMax Health: " << player.maxHealth << "\nAttack Points: " << player.attack 
        << "\nDefence Points: " << player.defence << "\nPotions: " << player.potions
        << "\nGold: " << player.gold << "\n";
}

void displayInventory([[maybe_unused]] const Player& player) {
    // numbered list (i + 1), handle an empty inventory
    if(player.inventory.size() == 0){
        std::cout << "You look at your inventory and feel a tear trickle down your face, with a faint murmer"
            << " you curse the world for not giving you a starting item\n";
    }else{
        for(int i = 0; i < player.inventory.size(); i++){
            const Item& item = player.inventory[i];

            std::cout << "Item " << i + 1 << ": " << item.name << "\n"
                    << "Item Type: " << itemTypeName(item.type) << "\n";
            switch (item.type) {
                case ItemType::Treasure:
                    std::cout << "Value in Gold: " << item.value << "\n";
                    break;
                case ItemType::Weapon:
                    std::cout << "Attack Points: " << item.value << "\n";
                    break;
                case ItemType::Armour:
                    std::cout << "Defence Points: " << item.value << "\n";
                    break;
            }
        }
    }
}
