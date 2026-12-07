/**
 * @file RPG_World.c
 * @author Aniel Serrano
 * @brief Handles the RPG open world
 * @version 0.1
 * @date 2026-10-21
 */

#include "RPG_World.h"
#include "RPG_Assets.h"
#include "RPG_Colors.h"
#include "RPG_Subfunctions.h"
#include "quest.h"
#include <stdio.h>

// Stores the player's quests and their progress
Quest QuestLog[Max_Quest] = {0};

/**
 * @brief Show the world menu.
 */
void showWorldMenu(void) {
    printf("\n%s%s=== WORLD MENU ===%s\n", RPG_BOLD, RPG_GOLD, RPG_RESET);
    printf("%s1. Village%s\n", RPG_HEALTH, RPG_RESET);
    printf("%s2. Forest%s\n", RPG_FOREST, RPG_RESET);
    printf("%s3. Cave%s\n", RPG_DAMAGE, RPG_RESET);
    printf("%s0. Exit Game%s\n", RPG_GRAY, RPG_RESET);
    printf("%sChoose a location: %s", RPG_ICE, RPG_RESET);
}

/**
 * @brief Gets the player's location choice.
 * @return The number the players enters
 */
int getWorldChoice(void) {
    int choice;

    scanf("%d", &choice);

    return choice;
}

/**
 * @brief Shows the village options.
 */
void showVillageMenu(void) {
    printf("\n%s%s=== VILLAGE MENU ===%s\n", RPG_BOLD, RPG_GOLD, RPG_RESET);

    printf("%sWelcome to the %sVillage!%s\n\n", RPG_IVORY, RPG_GOLD, RPG_RESET);

    printf("1. %sRest%s\n", RPG_HEALTH, RPG_RESET);
    printf("2. %sShop%s\n", RPG_CURRENCY, RPG_RESET);
    printf("3. %sQuest Board%s\n", RPG_MAGIC, RPG_RESET);
    printf("4. %sChurch%s\n", RPG_HOLY, RPG_RESET);
    printf("5. %sSkill Tree%s\n", RPG_AMBER, RPG_RESET);
    printf("%s0. Leave Village%s\n", RPG_GRAY, RPG_RESET);
    printf("%sChoose an option: %s", RPG_ICE, RPG_RESET);
}

/**
 * @brief Shows the shop menu.
 */
void showShopMenu(void) {
    printf("\n%s%s=== VILLAGE SHOP ===%s\n", RPG_BOLD, RPG_GOLD, RPG_RESET);

    printf(
        "%sWelcome adventurer! Take a look around.%s\n", RPG_IVORY, RPG_RESET
    );

    printf("\n%s--- Consumables ---%s\n", RPG_HEALTH, RPG_RESET);

    printf(
        "1. Buy %sHP Potion%s - %s10 Gold%s\n",
        RPG_HEALTH,
        RPG_RESET,
        RPG_CURRENCY,
        RPG_RESET
    );

    printf(
        "2. Buy %sMP Potion%s - %s10 Gold%s\n",
        RPG_MANA,
        RPG_RESET,
        RPG_CURRENCY,
        RPG_RESET
    );

    printf(
        "3. Buy %sIce Flask%s - %s20 Gold%s\n",
        RPG_ICE,
        RPG_RESET,
        RPG_CURRENCY,
        RPG_RESET
    );

    printf(
        "4. Buy %sCleansing Potion%s - %s50 Gold%s\n",
        RPG_IVORY,
        RPG_RESET,
        RPG_CURRENCY,
        RPG_RESET
    );

    printf("\n%s--- Spell Scrolls ---%s\n", RPG_MAGIC, RPG_RESET);

    printf(
        "5. Buy %sCheck%s - %s200 Gold%s\n",
        RPG_SILVER,
        RPG_RESET,
        RPG_CURRENCY,
        RPG_RESET
    );

    printf(
        "6. Buy %sFireBolt%s - %s200 Gold%s\n",
        RPG_FIRE,
        RPG_RESET,
        RPG_CURRENCY,
        RPG_RESET
    );

    printf(
        "7. Buy %sStone Skin%s - %s200 Gold%s\n",
        RPG_EARTH,
        RPG_RESET,
        RPG_CURRENCY,
        RPG_RESET
    );

    printf(
        "8. Buy %sPoison Shot%s - %s200 Gold%s\n",
        RPG_POISON,
        RPG_RESET,
        RPG_CURRENCY,
        RPG_RESET
    );

    printf(
        "9. Buy %sIcy Spray%s - %s200 Gold%s\n",
        RPG_ICE,
        RPG_RESET,
        RPG_CURRENCY,
        RPG_RESET
    );

    printf(
        "10. Buy %sInner Fire%s - %s200 Gold%s\n",
        RPG_AMBER,
        RPG_RESET,
        RPG_CURRENCY,
        RPG_RESET
    );

    printf(
        "11. Buy %sSlime Shot%s - %s200 Gold%s\n",
        RPG_SLIME,
        RPG_RESET,
        RPG_CURRENCY,
        RPG_RESET
    );

    printf(
        "12. Buy %sMagic Missile%s - %s200 Gold%s\n",
        RPG_MAGIC,
        RPG_RESET,
        RPG_CURRENCY,
        RPG_RESET
    );

    printf(
        "13. Buy %sHeal%s - %s200 Gold%s\n",
        RPG_HEALTH,
        RPG_RESET,
        RPG_CURRENCY,
        RPG_RESET
    );

    printf("\n%s0. Leave Shop%s\n", RPG_GRAY, RPG_RESET);
}

/**
 * @brief Lets the player buy items.
 */
void buyShopItem(World* const Game, int itemID, int price) {

    // Check if the player has enough gold
    if (Game->Hero.stats.gold < price) {
        printf("%sYou do not have enough gold!%s\n", RPG_DAMAGE, RPG_RESET);
        return;
    }

    // Check if the player already owns the item
    for (int i = 0; i < 10; i++) {
        if (Game->Hero.item.item_id[i] == itemID &&
            Game->Hero.item.item_stackable[i] == 1) {

            Game->Hero.item.item_amount[i]++;

            Game->Hero.stats.gold = Game->Hero.stats.gold - price;

            printf("%sPurchase successful!\n%s", RPG_HEALTH, RPG_RESET);

            printf(
                "Gold remaining: %s%d%s\n",
                RPG_CURRENCY,
                Game->Hero.stats.gold,
                RPG_RESET
            );
            return;
        }
    }

    // Find an empty inventory slot
    for (int i = 0; i < 10; i++) {
        if (Game->Hero.item.item_id[i] == 0) {
            Game->Hero.item.item_id[i] = itemID;
            Game->Hero.item.item_id[i + 1] = 0;
            Game->Hero.item.item_amount[i] = 1;
            Game->Hero.item.item_stackable[i] = 1;

            Game->Hero.stats.gold = Game->Hero.stats.gold - price;

            printf("Purchase successful!\n");
            printf("Gold remaining: %d\n", Game->Hero.stats.gold);
            return;
        }
    }

    printf("Your inventory is full!\n");
}

/**
 * @brief Lets the player use the village shop.
 */
void visitShop(World* const Game) {
    int shopChoice = -1;

    // Keep the shop open until the player leaves
    while (shopChoice != 0) {
        showShopMenu();

        printf(
            "Current Gold: %s%d%s\n",
            RPG_CURRENCY,
            Game->Hero.stats.gold,
            RPG_RESET
        );
        printf("\n%sChoose an option: %s", RPG_ICE, RPG_RESET);
        scanf("%d", &shopChoice);

        if (shopChoice == 1) {
            buyShopItem(Game, 1, 10);
        } else if (shopChoice == 2) {
            buyShopItem(Game, 2, 10);
        } else if (shopChoice == 3) {
            buyShopItem(Game, 3, 20);
        } else if (shopChoice == 4) {
            buyShopItem(Game, 4, 50);
        } else if (shopChoice == 5) {
            buyShopItem(Game, 5, 200);
        } else if (shopChoice == 6) {
            buyShopItem(Game, 6, 200);
        } else if (shopChoice == 7) {
            buyShopItem(Game, 7, 200);
        } else if (shopChoice == 8) {
            buyShopItem(Game, 8, 50);
        } else if (shopChoice == 9) {
            buyShopItem(Game, 9, 200);
        } else if (shopChoice == 10) {
            buyShopItem(Game, 10, 200);
        } else if (shopChoice == 11) {
            buyShopItem(Game, 11, 200);
        } else if (shopChoice == 12) {
            buyShopItem(Game, 12, 200);
        } else if (shopChoice == 13) {
            buyShopItem(Game, 13, 200);
        } else if (shopChoice == 0) {
            printf("%sYou left the Shop.%s\n", RPG_GRAY, RPG_RESET);
        } else {
            printf("%sInvalid shop option.%s\n", RPG_DAMAGE, RPG_RESET);
        }
    }
}

/**
 * @brief Lets the player check the quest board.
 */
void visitQuestBoard(void) {
    int questChoice;

    printf("\n%s%S=== QUEST BOARD ===%S\n", RPG_BOLD, RPG_GOLD, RPG_RESET);
    printf(
        "1. %sAccept%s Slay %sFire Wolf%s Quest\n",
        RPG_MAGIC,
        RPG_RESET,
        RPG_FIRE,
        RPG_RESET
    );
    printf("2. Accept %sHunt The Mad Bunny%s Quest\n", RPG_DAMAGE, RPG_RESET);
    printf("3. Accept %sSlime On The Rise%s Quest\n", RPG_SLIME, RPG_RESET);
    printf("%s0. Back%s\n", RPG_GRAY, RPG_RESET);
    printf("\n%sChoose an option: %s", RPG_ICE, RPG_RESET);

    scanf("%d", &questChoice);

    // Accept the fire wolf quest
    if (questChoice == 1) {
        acceptQuest(1, QuestLog);

    } else if (questChoice == 0) {
        printf("%sYou left the Quest Board.%s\n", RPG_GRAY, RPG_RESET);
    } else {
        printf("%sInvalid quest option.%s\n", RPG_DAMAGE, RPG_RESET);
    }
}

/**
 * @brief Shows the church menu
 */
void showChurchMenu() {
    printf("\n%s%s=== VILLAGE CHURCH ===%s\n", RPG_BOLD, RPG_GOLD, RPG_RESET);

    printf(
        "%sWelcome adventurer. Need a moment to pray?%s\n", RPG_IVORY, RPG_RESET
    );

    printf(
        "1. %sPray%s %s(Save/Load)%s\n",
        RPG_HOLY,
        RPG_RESET,
        RPG_SILVER,
        RPG_RESET
    );

    printf(
        "2. %sDrink%s the %sHoly Water%s %s(Remove Debuffs)%s - %s5 Gold%s\n",
        RPG_ICE,
        RPG_RESET,
        RPG_HOLY,
        RPG_RESET,
        RPG_SILVER,
        RPG_RESET,
        RPG_CURRENCY,
        RPG_RESET
    );

    printf("\n%s0. Leave Church%s\n", RPG_GRAY, RPG_RESET);
}

/**
 * @brief Allows the player to drink the holy water and cleanse debuffs
 *
 * @param poor Whether or not the player paid for the holy water
 */
void drinkHolyWater(World* const Game, int poor) {

    printf("After a small donation ");
    // Check if the player is poor
    if (poor == 1) {
        printf("%s(From The Priestess)%s ", RPG_IVORY, RPG_RESET);
    }
    printf("you are cleansed!\n");

    Game->Hero.debuff.burn = 0;
    Game->Hero.debuff.chill = 0;
    Game->Hero.debuff.poison = 0;
    Game->Hero.debuff.slime = 0;
    Game->Hero.buff.cleanse += 10;
}

/**
 * @brief Allows the player to visit the church
 */
void visitChurch(World* const Game) {
    int churchChoice = -1;

    // Keep the church open until the player leaves
    while (churchChoice != 0) {
        showChurchMenu();

        printf(
            "Current Gold: %s%d%s\n",
            RPG_CURRENCY,
            Game->Hero.stats.gold,
            RPG_RESET
        );

        // Player choice
        printf("\n%sChoose an option: %s", RPG_ICE, RPG_RESET);
        churchChoice = getWorldChoice();

        // If the player chooses pray
        if (churchChoice == 1) {
            // Send them to the save menu
            save_menu(Game, 1);
        }
        // If the player chooses drink the holy water
        else if (churchChoice == 2) {
            // Check if they have enough money
            if (Game->Hero.stats.gold >= 5) {
                // eat 5 gold
                Game->Hero.stats.gold -= 5;
                // cleanse the player
                drinkHolyWater(Game, 0);
            }
            // If they don't have enough money
            else {
                // Call them poor
                printf(
                    "Upon seeing your poverty %sThe Priestess%s decided to "
                    "grant you a free drink\n",
                    RPG_IVORY,
                    RPG_RESET
                );
                // Assign them as poor and cleanse them
                drinkHolyWater(Game, 1);
            }
        } else if (churchChoice == 0) {
            printf("%sYou left the Church.%s\n", RPG_GRAY, RPG_RESET);
        } else {
            printf("%sInvalid church option.%s\n", RPG_DAMAGE, RPG_RESET);
        }
    }
}

/**
 * @brief Lets the player visit the village
 */
void visitVillage(World* const Game) {
    int villageChoice = -1;

    // Keep showing the village menu until the player leaves
    while (villageChoice != 0) {
        showVillageMenu();

        scanf("%d", &villageChoice);

        if (villageChoice == 1) {
            // Restore the player's HP and MP
            Game->Hero.stats.hp = Game->Hero.stats.max_hp;
            Game->Hero.stats.mp = Game->Hero.stats.max_mp;

            printf("You rested at the %sVillage!%s\n", RPG_GOLD, RPG_RESET);

            printf(
                "Your %sHP%s and %sMP%s have been %sfully restored!%s\n",
                RPG_HEALTH,
                RPG_RESET,
                RPG_MANA,
                RPG_RESET,
                RPG_HEALTH,
                RPG_RESET
            );

        } else if (villageChoice == 2) {
            visitShop(Game);
        } else if (villageChoice == 3) {
            visitQuestBoard();
        } else if (villageChoice == 4) {
            visitChurch(Game);
        } else if (villageChoice == 5) {
            skill_tree(Game);
        } else if (villageChoice == 0) {
            printf("%sYou left the village.%s\n", RPG_GRAY, RPG_RESET);

        } else {
            printf("%sInvalid village option.%s\n", RPG_DAMAGE, RPG_RESET);
        }
    }
}

/**
 * @brief Lets the player fight Slimes before the Fire Wolf boss
 */
void visitCave(World* Game) {
    printf("\nYou have entered the %sCave%s!\n", RPG_DAMAGE, RPG_RESET);

    // First battle: First Slime
    printf("A %sSlime%s appears!\n", RPG_SLIME, RPG_RESET);

    // Shows First Slime artwork
    assets(6);

    monster(Game, 3);
    int result = combat(Game);

    // Stop if the player runs away or loses
    if (result == 0 || Game->Hero.stats.hp <= 0 || Game->Enemy.stats.hp > 0) {
        return;
    }

    // Second battle: Second Slimes
    printf(
        "\nYou've encounter %s2 Slimes%s and it's blocking your path!\n",
        RPG_SLIME,
        RPG_RESET
    );

    // Shows Second Slimes artwork
    assets(7);

    monster(Game, 4);
    result = combat(Game);

    if (result == 0 || Game->Hero.stats.hp <= 0 || Game->Enemy.stats.hp > 0) {
        return;
    }

    // Complete Slime quest
    if (QuestLog[2].state == Quest_Active) {

        completeQuest(3, &Game->Hero.stats.gold, QuestLog);
    }
    // Final battle: Fire Wolf boss
    printf("\nThe %sFire Wolf%s boss appears!\n", RPG_FIRE, RPG_RESET);

    // Shows Fire Wolf artwork
    assets(4);

    monster(Game, 2);
    result = combat(Game);

    if (result != 0 && Game->Hero.stats.hp > 0 && Game->Enemy.stats.hp <= 0) {
        printf(
            "\nYou defeated the %sFire Wolf!%s %sCave is cleared!%s\n",
            RPG_FIRE,
            RPG_RESET,
            RPG_HEALTH,
            RPG_RESET
        );

        // Complete the quest if the player accepted it
        if (QuestLog[0].state == Quest_Active) {
            completeQuest(1, &Game->Hero.stats.gold, QuestLog);
        }
    }
}

/**
 * @brief Starts a Mad Bunny battle in the forest
 */
void visitForest(World* Game) {
    printf("\nYou have entered the %sForest!%s\n", RPG_FOREST, RPG_RESET);

    printf("You've encountered a %sMad Bunny!%s\n", RPG_DAMAGE, RPG_RESET);

    // Shows the Mad Bunny artwork
    assets(1);

    // Set the enemy and start combat
    monster(Game, 1);
    int result = combat(Game);

    // Complete Mad Bunny quest after victory
    if (result != 0 && Game->Hero.stats.hp > 0 && Game->Enemy.stats.hp <= 0) {

        if (QuestLog[1].state == Quest_Active) {

            completeQuest(2, &Game->Hero.stats.gold, QuestLog);
        }
    }
}

/**
 * @brief Lets the player explore the open world.
 */
void playerWorld(World* Game) {

    int choice = -1;

    // Load the quests when the game starts
    initQuest(QuestLog);

    // Keep showing the world menu until the player exits
    while (choice != 0) {
        showWorldMenu();

        choice = getWorldChoice();

        if (choice == 1) {
            // Pass the player's stats and items to the village
            visitVillage(Game);
        } else if (choice == 2) {
            visitForest(Game);
            // Check if the player lost the Forest battle
            if (Game->Hero.stats.hp <= 0) {
                printf(
                    "\n%sYou have been defeated!%s\n", RPG_DAMAGE, RPG_RESET
                );
                printf(
                    "You wake up at the %sVillage Inn.%s\n", RPG_GOLD, RPG_RESET
                );

                // Restore HP and MP
                Game->Hero.stats.hp = Game->Hero.stats.max_hp;
                Game->Hero.stats.mp = Game->Hero.stats.max_mp;

                printf(
                    "Your %sHP%s and %sMP%s have been %srestored!%s\n",
                    RPG_HEALTH,
                    RPG_RESET,
                    RPG_MANA,
                    RPG_RESET,
                    RPG_HEALTH,
                    RPG_RESET
                );
            }

        } else if (choice == 3) {
            visitCave(Game);
            // Check if the player lost the Cave battle
            if (Game->Hero.stats.hp <= 0) {
                printf(
                    "\n%sYou have been defeated!%s\n", RPG_DAMAGE, RPG_RESET
                );
                printf(
                    "You wake up at the %sVillage Inn.%s\n", RPG_GOLD, RPG_RESET
                );

                // Restore HP and MP
                Game->Hero.stats.hp = Game->Hero.stats.max_hp;
                Game->Hero.stats.mp = Game->Hero.stats.max_mp;

                printf(
                    "Your %sHP%s and %sMP%s have been %srestored!%s\n",
                    RPG_HEALTH,
                    RPG_RESET,
                    RPG_MANA,
                    RPG_RESET,
                    RPG_HEALTH,
                    RPG_RESET
                );
            }
        }
    }
}
