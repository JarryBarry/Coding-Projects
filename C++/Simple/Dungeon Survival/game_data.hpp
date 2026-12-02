#ifndef GAME_DATA_HPP
#define GAME_DATA_HPP

#include <string>
#include <vector>

// --- Player starting stats ---
const int PLAYER_START_HEALTH = 100;
const int PLAYER_START_ATTACK = 12;
const int PLAYER_START_DEFENCE = 3;
const int PLAYER_START_POTIONS = 2;
const int PLAYER_START_GOLD = 0;

// --- Potions and shop ---
const int POTION_HEAL_AMOUNT = 30;
const int POTION_PRICE = 15;
const int MAX_POTIONS = 9;

// --- Combat ---
const int MIN_DAMAGE = 1;
const int DAMAGE_VARIANCE = 3;          // damage rolls up to this much above or below
const int PLAYER_FLEE_CHANCE = 50;      // percent

// --- Exploration (percent chances, must add up to 100) ---
const int ENEMY_CHANCE = 45;
const int LOOT_CHANCE = 20;
const int HEALING_CHANCE = 15;
const int GOLD_CHANCE = 15;
const int NOTHING_CHANCE = 5;

const int MIN_GOLD_FIND = 5;
const int MAX_GOLD_FIND = 20;
const int MIN_SPRING_HEAL = 10;
const int MAX_SPRING_HEAL = 25;

// --- Difficulty ---
const int VICTORIES_PER_LEVEL = 3;      // enemies get stronger every 3 wins
const int STAT_GROWTH_PERCENT = 10;     // extra stats per level above 1

// --- Enemy behaviour (decided from stats, not from the enemy type) ---
const int FLEE_HEALTH_PERCENT = 25;     // low-defence enemies run below this
const int FLEE_MAX_DEFENCE = 2;
const int REGEN_MIN_MAX_HEALTH = 80;    // big enemies regenerate
const int REGEN_HEALTH_PERCENT = 50;
const int REGEN_AMOUNT_PERCENT = 10;
const int HEAVY_MIN_ATTACK = 13;        // strong enemies sometimes hit hard
const int HEAVY_ATTACK_CHANCE = 30;
const int HEAVY_DAMAGE_PERCENT = 150;
const int DEFEND_MIN_DEFENCE = 6;       // armoured enemies sometimes brace
const int DEFEND_CHANCE = 25;

enum class ItemType { Treasure, Weapon, Armour, Pouch };

enum class EnemyType { Goblin, Skeleton, Orc, Troll };

// Something the player picked up. value = gold worth (treasure), stat bonus (weapon, armour), or potion slots (pouch)
struct Item {
    std::string name;
    ItemType type = ItemType::Treasure;
    int quantity = 1;
    int value = 0;
};

struct Player {
    std::string name;
    int health = 0;
    int maxHealth = 0;
    int attack = 0;
    int defence = 0;
    int potions = 0;
    int maxPotions = MAX_POTIONS;
    int gold = 0;
    std::vector<Item> inventory{};
};

struct Enemy {
    EnemyType type = EnemyType::Goblin;
    std::string name;
    int health = 0;
    int maxHealth = 0;
    int attack = 0;
    int defence = 0;
    int goldReward = 0;
    bool isDefending = false;           // doubles defence against the player's next attack
};

// Running totals for the end-of-game summary and difficulty
struct GameStats {
    int victories = 0;
    int escapes = 0;
    int roomsExplored = 0;
    int itemsFound = 0;
    int goldEarned = 0;
};

#endif
