#ifndef SHOP_HPP
#define SHOP_HPP

#include "game_data.hpp"

// shop loop: buy potions or leave
void visitShop(Player& player);
// print gold, potion price and potions held
void displayShop(const Player& player);
// ask how many, check gold and player.maxPotions, confirm, then buy
void buyPotions(Player& player);

#endif
