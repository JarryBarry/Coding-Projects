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
    newPlayer.maxPotions = MAX_POTIONS;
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

bool usePotion(Player& player, int amount) {
    // check potions left, requested amount and full health first
    if (amount < 1) {
        std::cout << "You must use at least one potion.\n";
        return false;
    }

    if (player.potions < 1) {
        std::cout << "You have no potions left.\n";
        return false;
    }

    if (amount > player.potions) {
        std::cout << "You only have " << player.potions
                  << " potion" << (player.potions == 1 ? "" : "s")
                  << " left.\n";
        return false;
    }

    if (player.health == player.maxHealth) {
        std::cout << "You are already at full health; using potions would be a waste.\n";
        return false;
    }

    player.potions -= amount;

    int actualHealing = healPlayer(player, amount * POTION_HEAL_AMOUNT);

    std::cout << "You used " << amount << " potion"
              << (amount == 1 ? "" : "s") << " and restored "
              << actualHealing << " health. You have "
              << player.potions << " left.\n";
    return true;
}

void addItem(Player& player, const Item& item) {
    Item incomingItem = item;
    if (incomingItem.quantity < 1) {
        incomingItem.quantity = 1;
    }

    for (Item& existingItem : player.inventory) {
        if (existingItem.name == incomingItem.name
            && existingItem.type == incomingItem.type
            && existingItem.value == incomingItem.value) {
            existingItem.quantity += incomingItem.quantity;

            if (incomingItem.type == ItemType::Pouch) {
                player.maxPotions += incomingItem.quantity * incomingItem.value;
            }
            return;
        }
    }

    player.inventory.push_back(incomingItem);

    if (incomingItem.type == ItemType::Pouch) {
        player.maxPotions += incomingItem.quantity * incomingItem.value;
    }
}

std::string itemTypeName(ItemType type) {
    switch (type) {
        case ItemType::Treasure:
            return "Treasure";
        case ItemType::Weapon:
            return "Weapon";
        case ItemType::Armour:
            return "Armour";
        case ItemType::Pouch:
            return "Pouch";
        default:
            return "Unknown Item";
    }
}

void displayPlayerStats(const Player& player) {
    std::cout << "Player Stats\n"
              << "Player Name: " << player.name << "\n"
              << "Current Health: " << player.health << "\n"
              << "Max Health: " << player.maxHealth << "\n"
              << "Attack Points: " << player.attack << "\n"
              << "Defence Points: " << player.defence << "\n"
              << "Potions: " << player.potions << "/" << player.maxPotions << "\n"
              << "Gold: " << player.gold << "\n";
}

void displayInventory(const Player& player) {
    std::cout << "\n========== INVENTORY ==========";

    if (player.inventory.empty()) {
        std::cout << "\n\nYou look at your inventory and feel a tear "
                  << "trickle down your face.\n"
                  << "With a faint murmur, you curse the world "
                  << "for not giving you a starting item.\n";
        return;
    }

    int totalItems = 0;

    for (std::size_t i = 0; i < player.inventory.size(); i++) {
        const Item& item = player.inventory[i];

        totalItems += item.quantity;

        std::cout << "\n" << i + 1 << ". " << item.name
                  << " x" << item.quantity << "\n"
                  << "   Type: " << itemTypeName(item.type) << "\n";

        switch (item.type) {
            case ItemType::Treasure:
                std::cout << "   Value: "
                          << item.value << " Gold per item\n";
                break;
            case ItemType::Weapon:
                std::cout << "   Attack: +"
                          << item.value << " per item\n";
                break;
            case ItemType::Armour:
                std::cout << "   Defence: +"
                          << item.value << " per item\n";
                break;
            case ItemType::Pouch:
                std::cout << "   Potion capacity: +"
                          << item.value << " slot per pouch\n";
                break;
        }
    }

    std::cout << "\n-------------------------------\n"
              << "Unique item types: " << player.inventory.size() << "\n"
              << "Total items collected: " << totalItems << "\n"
              << "===============================\n";
}

