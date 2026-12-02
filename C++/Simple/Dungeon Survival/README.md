# Dungeon Survival

A turn-based terminal RPG in C++17. The player explores rooms, fights enemies, collects items, buys potions and tries to survive as the enemies get stronger. Structs, enums and free functions; no classes, no saving.

## Build and run

```
g++ -std=c++17 -Wall -Wextra -O2 *.cpp -o dungeon_survival
./dungeon_survival
```

## Files

| File | Purpose |
|---|---|
| `game_data.hpp` | `Item`, `Player`, `Enemy`, `GameStats`, `ItemType`, `EnemyType` and every balance constant |
| `input_utils.hpp/.cpp` | Validated input helpers (copied from Student Manager) |
| `random_utils.hpp/.cpp` | The shared random generator: `seedRandom`, `rollRange`, `rollChance` |
| `player.hpp/.cpp` | Create, heal, potions, inventory, stats display |
| `enemy.hpp/.cpp` | `EnemyAction`, difficulty, creating enemies, how enemies decide what to do |
| `combat.hpp/.cpp` | `CombatAction`, `TurnResult`, `CombatResult`, the fight loop and damage |
| `exploration.hpp/.cpp` | `ExploreEvent`, rooms, loot, healing springs, gold, encounters and rewards |
| `shop.hpp/.cpp` | Buying potions |
| `game.hpp/.cpp` | `MenuOption`, title, main menu, end-of-game summary |
| `main.cpp` | Seed, create player, menu loop, summary |

## Include map

Every module header includes only `game_data.hpp` (plus `<string>` in `player.hpp`). Module headers never include each other, so there are no include loops; the `.cpp` files pull in the other modules they call.

| File | Includes | Why |
|---|---|---|
| `game_data.hpp` | `<string>`, `<vector>` | names, `inventory` |
| `input_utils.hpp` | `<cstdlib>`, `<iostream>`, `<limits>`, `<string>` | the `readNumber` template body lives in the header |
| `random_utils.hpp` | nothing | only `int`, `unsigned int`, `bool` |
| `player.hpp` | `<string>`, `game_data.hpp` | `createPlayer(name)`, `itemTypeName`, `Player`, `Item` |
| `enemy.hpp`, `combat.hpp`, `exploration.hpp`, `shop.hpp`, `game.hpp` | `game_data.hpp` | the structs in their declarations |
| `random_utils.cpp` | `<random>` | `std::mt19937`, `std::uniform_int_distribution` |
| `player.cpp` | `<algorithm>`, `<iostream>`, `<string>` | `std::min` for capping health, printing |
| `enemy.cpp` | `<string>`, `random_utils.hpp` | enemy names, random type and actions |
| `combat.cpp` | `<algorithm>`, `<iostream>`, `enemy.hpp`, `input_utils.hpp`, `player.hpp`, `random_utils.hpp` | enemy decisions, reading the choice, potions, rolls |
| `exploration.cpp` | `<iostream>`, `<vector>`, `combat.hpp`, `enemy.hpp`, `player.hpp`, `random_utils.hpp` | loot list, fights, creating enemies, healing and items, rolls |
| `shop.cpp` | `<iostream>`, `input_utils.hpp` | reading amounts and confirming |
| `game.cpp` | `<iostream>` | printing |
| `main.cpp` | `<iostream>`, `<random>`, `<string>`, `exploration.hpp`, `game.hpp`, `game_data.hpp`, `input_utils.hpp`, `player.hpp`, `random_utils.hpp`, `shop.hpp` | everything the menu calls; `std::random_device` for the seed |

## Call map

````
main
├── seedRandom
├── displayTitle
├── readLine → createPlayer
├── menu loop: isPlayerAlive, displayMainMenu, readNumber
│   ├── Explore → explore
│   │   ├── rollExploreEvent → rollRange
│   │   ├── handleEnemyEncounter
│   │   │   ├── getDifficultyLevel, randomEnemyType → rollRange, createEnemy
│   │   │   ├── runCombat
│   │   │   │   ├── displayCombatStatus, displayCombatMenu
│   │   │   │   ├── chooseCombatAction → readNumber
│   │   │   │   ├── playerTurn
│   │   │   │   │   ├── calculateDamage → rollRange
│   │   │   │   │   ├── applyDamage
│   │   │   │   │   ├── usePotion(amount) → healPlayer
│   │   │   │   │   └── attemptFlee → rollChance
│   │   │   │   ├── enemyTurn
│   │   │   │   │   ├── chooseEnemyAction → healthPercent, rollChance
│   │   │   │   │   └── calculateDamage, applyDamage
│   │   │   │   └── isPlayerAlive, isEnemyAlive
│   │   │   └── awardVictory (on PlayerWon)
│   │   ├── handleLoot → rollLoot → rollRange, addItem
│   │   ├── handleHealingSpring → rollRange, healPlayer
│   │   └── handleGoldFind → rollRange
│   ├── View stats → displayPlayerStats
│   ├── View inventory → displayInventory → itemTypeName
│   ├── Use potion → read amount → usePotion(amount) → healPlayer
│   ├── Shop → visitShop → displayShop, readNumber, buyPotions → readNumber, readYesNo
│   └── Quit
└── displayGameSummary
````

## Game design (starting values, tune in `game_data.hpp`)

**Enemies** (base stats at difficulty level 1; each level above 1 adds `STAT_GROWTH_PERCENT`)

| Type | Health | Attack | Defence | Gold | Appears from level | Behaviour its stats cause |
|---|---|---|---|---|---|---|
| Goblin | 30 | 8 | 2 | 8 | 1 | Flees when low (low defence) |
| Skeleton | 35 | 9 | 6 | 12 | 1 | Braces (high defence) |
| Orc | 40 | 13 | 3 | 18 | 2 | Heavy attacks (high attack) |
| Troll | 85 | 11 | 4 | 30 | 3 | Regenerates (high max health) |

**Enemy decision rules** (`chooseEnemyAction`, checked in this order, first match wins). They test stats, never the type, so a scaled-up Skeleton can start heavy-attacking too:

1. **Flee**: health at or below `FLEE_HEALTH_PERCENT` and defence at or below `FLEE_MAX_DEFENCE`
2. **Regenerate**: max health at least `REGEN_MIN_MAX_HEALTH` and health below `REGEN_HEALTH_PERCENT`; heals `REGEN_AMOUNT_PERCENT` of max health
3. **Heavy attack**: attack at least `HEAVY_MIN_ATTACK`, `HEAVY_ATTACK_CHANCE` percent of the time; damage × `HEAVY_DAMAGE_PERCENT` / 100
4. **Defend**: defence at least `DEFEND_MIN_DEFENCE`, `DEFEND_CHANCE` percent of the time; sets `isDefending`
5. **Attack** otherwise

**Combat**: damage = attack − defence ± `DAMAGE_VARIANCE`, never below `MIN_DAMAGE`. Using a potion with none left (or at full health) is `TurnResult::Invalid`: the player chooses again and the enemy doesn't get a free turn. A failed flee uses the turn.

**Exploration**: Enemy 45 %, loot 20 %, healing spring 15 %, gold 15 %, nothing 5 %. Loot can include Treasure, Weapons, Armour and Pouches. Pouches stack and each pouch adds one potion slot to `player.maxPotions`.

**Potions**: The player may choose how many potions to use at once. Each potion restores `POTION_HEAL_AMOUNT`; healing is capped at max health, and only the requested potions are consumed.

**Difficulty level**: `1 + victories / VICTORIES_PER_LEVEL`.

## Acceptance checklist

- [X] Player has health, max health, attack, defence, potions, gold and an inventory
- [ ] Several enemy types with different health, attack, defence and gold reward
- [ ] Enemies behave differently because of their stats
- [ ] In combat the player can attack, use a potion and try to flee
- [ ] The enemy responds each turn
- [ ] Damage takes defence into account
- [ ] Health never goes below 0
- [ ] Player death ends the game
- [ ] Enemy death ends the fight and pays gold
- [ ] Invalid combat actions handled (no potions, full health, bad input)
- [ ] Combat always ends properly (win, die, player flees, enemy flees)
- [ ] Exploring gives random enemies, loot, healing and gold
- [ ] View inventory, use potions, collect and track items
- [ ] Gold from defeating enemies
- [ ] Shop sells potions; not enough gold and the potion limit handled
- [ ] Victories tracked
- [ ] Difficulty increases with victories
- [ ] Invalid menu input handled
- [ ] Closed input (Ctrl+D / Ctrl+Z) exits cleanly
- [ ] Quitting shows the summary and exits cleanly

## Build order

Compile, run and try to break the program after each step before moving on. While testing, swap the seed in `main` for a fixed one (`seedRandom(42);`) so a scripted run repeats exactly.

- [X] 1. `seedRandom`, `rollRange`, `rollChance`
      → test: a temporary loop in `main` printing 20 rolls of `rollRange(1, 6)` and `rollChance(50)`
- [X] 2. `createPlayer`, `isPlayerAlive`, `displayPlayerStats`, `displayTitle`, `displayMainMenu`
      → test: invalid menu input, closed input, Quit (until `isPlayerAlive` is written the loop ends immediately)
- [X] 3. `healPlayer`, `usePotion(player, amount)`
      → test: full health, no potions, invalid amounts, multiple potions, healing capped at max health
- [X] 4. `itemTypeName`, `addItem`, `displayInventory`
      → test: empty inventory, one item, several
- [ ] 5. `displayShop`, `buyPotions`, `visitShop`
      → test: no gold, exactly enough gold, at `player.maxPotions` (give yourself gold and add Pouches temporarily)
- [ ] 6. `getDifficultyLevel`, `healthPercent`, `randomEnemyType`, `createEnemy`, `isEnemyAlive`
      → test: print an enemy of each type at levels 1, 2 and 5
- [ ] 7. `calculateDamage`, `applyDamage`
      → test: defence higher than attack, damage bigger than health left
- [ ] 8. `displayCombatStatus`, `displayCombatMenu`, `chooseCombatAction`, `attemptFlee`, `playerTurn`, `enemyTurn` (plain Attack only), `runCombat`
      → test: win, die, flee, potion with none left
- [ ] 9. `chooseEnemyAction`, then the other actions in `enemyTurn`
      → test: each enemy type shows its behaviour
- [ ] 10. `awardVictory`, `handleEnemyEncounter`
- [ ] 11. `rollExploreEvent`, `rollLoot`, `handleLoot`, `handleHealingSpring`, `handleGoldFind`, `explore`
      → test: explore many times; every event shows up; difficulty rises after 3 wins
- [ ] 12. `displayGameSummary`
      → test: after quitting and after dying

## Stretch ideas

Critical hits, equipment (weapons and armour already carry a `value` bonus), a boss after a set number of victories, status effects, a difficulty choice at the start.

## Known limitations

- Typing `5abc` where a number is expected is read as `5`; the rest of the line is ignored.
- Weapons and armour are collected and listed but don't change stats yet (equipment is a stretch idea).
- There is no win condition yet: the run ends when the player dies or quits.
- The same seed repeats a game on one compiler, but `std::uniform_int_distribution` can give different numbers on a different compiler.
- No saving between runs (not required).
