#ifndef COMBAT_HPP
#define COMBAT_HPP

#include "game_data.hpp"

// the player's choices in combat; numbers match the combat menu
enum class CombatAction { Attack = 1, UsePotion, Flee };
// how one turn went: Invalid means the player chooses again
enum class TurnResult { Done, Invalid, Fled };
// how the whole fight ended
enum class CombatResult { PlayerWon, PlayerDied, PlayerFled, EnemyFled };

// run turns until someone dies or flees
CombatResult runCombat(Player& player, Enemy& enemy);
// attack minus defence plus a random variance, never below MIN_DAMAGE
int calculateDamage(int attack, int defence);
// subtract damage from a health value, stopping at 0
void applyDamage(int& health, int damage);
// print both sides' health
void displayCombatStatus(const Player& player, const Enemy& enemy);
// print the attack / potion / flee options
void displayCombatMenu();
// read the player's combat choice
CombatAction chooseCombatAction();
// carry out the player's choice
TurnResult playerTurn(Player& player, Enemy& enemy, CombatAction action);
// enemy picks an action and carries it out
TurnResult enemyTurn(Player& player, Enemy& enemy);
// roll PLAYER_FLEE_CHANCE
bool attemptFlee();

#endif
