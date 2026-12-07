#include "combat.h"
#include "RPG_Assets.h"
#include "RPG_Colors.h"
#include "RPG_Subfunctions.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Choose a color for each spell and item
static const char* getCombatColor(const char* name) {
    if (strcmp(name, "Check") == 0) {
        return RPG_SILVER;
    } else if (strcmp(name, "Firebolt") == 0) {
        return RPG_FIRE;
    } else if (strcmp(name, "Stone Skin") == 0) {
        return RPG_EARTH;
    } else if (strcmp(name, "Poison Shot") == 0) {
        return RPG_POISON;
    } else if (strcmp(name, "Icy Spray") == 0) {
        return RPG_ICE;
    } else if (strcmp(name, "Inner Fire") == 0) {
        return RPG_AMBER;
    } else if (strcmp(name, "Slime Shot") == 0) {
        return RPG_SLIME;
    } else if (strcmp(name, "Magic Missile") == 0) {
        return RPG_MAGIC;
    } else if (strcmp(name, "Heal") == 0) {
        return RPG_HEALTH;
    } else if (strcmp(name, "Hp Potion") == 0) {
        return RPG_HEALTH;
    } else if (strcmp(name, "Mp Potion") == 0) {
        return RPG_MANA;
    } else if (strcmp(name, "Ice Flask") == 0) {
        return RPG_ICE;
    }

    return RPG_IVORY;
}

int combat(
    /**
     * @brief Game holds the world, the enemy and the hero
     */
    World* const Game
) {

    /**
     * @brief The main variable that will allow the player to choose options
     */
    int player_choice,
        /**
         * @brief Check how many options are available to the player
         */
        dialog_check,
        /**
         * @brief For counting loops and iterations
         */
        count = 0,
        /**
         * @brief For counting how many spells the player has
         */
        magic_check = 0,
        /**
         * @brief For counting how many items the player has
         */
        item_check = 0,
        /**
         * @brief For checking if the hero has had a turn yet
         */
        battle_check = 0;

    // Determine number of items
    while (item_check == 0 && count != 10) {
        if (Game->Hero.item.item_id[count] == 0) {
            item_check = count;
        } else {
            count++;
        }
    }
    count = 0;

    // While the Hero and the Enemy are alive
    while (Game->Hero.stats.hp > 0 && Game->Enemy.stats.hp > 0) {

        // Reset spell count for each combat turn
        magic_check = 0;

        // Determine number of spells
        while (magic_check == 0 && count != 10) {
            if (Game->Hero.spell.spell_id[count] == 0) {
                magic_check = count;
            } else {
                count++;
            }
        }
        magic_check = count;
        count = 0;

        /**
         * @brief Allows players to stay in menus if they mistype
         */
        int input_sticker = 1;

        printf("\n%s%s=== COMBAT MENU ===%s\n", RPG_BOLD, RPG_GOLD, RPG_RESET);

        printf("1. %sFight%s\n", RPG_DAMAGE, RPG_RESET);
        printf("2. %sMagic%s\n", RPG_MAGIC, RPG_RESET);
        printf("3. %sItem%s\n", RPG_HEALTH, RPG_RESET);
        printf("4. %sRun%s\n", RPG_GRAY, RPG_RESET);

        // Check if the enemy is alive
        if (Game->Enemy.stats.hp != 0) {
            // The player makes a choice
            printf("\n%sEnter your choice: %s", RPG_ICE, RPG_RESET);
            scanf("%d", &player_choice);
        }

        // If the player chooses fight
        if (player_choice == 1) {
            // The player attacks and sets the enemy to retaliate
            Game->Hero.stats.temp_atk = Game->Hero.stats.atk;
            Game->Hero.stats.temp_def = Game->Hero.stats.def;
            battle_check = 1;
        }

        // If the player chooses magic
        else if (player_choice == 2) {

            // Make Options for each Magic attack
            while (input_sticker == 1) {

                printf(
                    "\n%s%s=== MAGIC ===%s\n", RPG_BOLD, RPG_GOLD, RPG_RESET
                );

                for (dialog_check = magic_check; dialog_check > 0;
                     dialog_check--) {
                    count++;

                    // Get the spell name
                    const char* spellName = spells(count - 1, 0, Game);

                    printf(
                        "%d. %s%s%s\n",
                        count,
                        getCombatColor(spellName),
                        spellName,
                        RPG_RESET
                    );
                }

                count++;

                // Add back option
                printf("%d. %sBack%s\n", count, RPG_GRAY, RPG_RESET);

                // Allow the hero to make a choice
                printf("\n%sEnter your choice: %s", RPG_ICE, RPG_RESET);

                scanf("%d", &player_choice);

                // Check if they chose back
                // If so allow them to leave the loop back to the main
                // battle menu
                if (player_choice == count) {
                    input_sticker = 0;
                }

                // Otherwise check if they used a spell
                // If they did cast it and allow the enemy to retaliate
                // Otherwise reset
                else if (player_choice > 0 && player_choice < count) {

                    // Get the name of the spell being cast
                    const char* castName = spells(player_choice - 1, 0, Game);

                    printf(
                        "The Hero cast %s%s%s\n",
                        getCombatColor(castName),
                        castName,
                        RPG_RESET
                    );

                    // Put the hero's temp def to his actual defense
                    // Incase the hero uses a defense boosting spell
                    Game->Hero.stats.temp_def = Game->Hero.stats.def;

                    // Allow the enemy to retaliate
                    battle_check = 1;
                    // Cast the spell
                    spells(player_choice - 1, 1, Game);
                    // Apply the skill tree upgrade
                    Game->Hero.stats.temp_atk =
                        Game->Hero.stats.temp_atk *
                        skill_mult(
                            Game->Hero.spell.spell_id[player_choice - 1]
                        );
                    // Allow the player to leave the menu
                    input_sticker = 0;
                }

                // If the player inputted a incorrect input
                else {
                    INCORRECT_INPUT;
                    player_choice = 0;
                }

                // Reset count
                count = 0;
            }
            input_sticker = 1;
        }

        else if (player_choice == 3) {

            // Make Options for each available item
            while (input_sticker == 1) {

                printf(
                    "\n%s%s=== ITEMS ===%s\n", RPG_BOLD, RPG_GOLD, RPG_RESET
                );

                for (dialog_check = item_check; dialog_check > 0;
                     dialog_check--) {
                    count++;

                    // Get the item name
                    const char* itemName =
                        items(Game->Hero.item.item_id[count - 1], 0, Game);

                    printf(
                        "%d. %s%s%s x %s%d%s\n",
                        count,
                        getCombatColor(itemName),
                        itemName,
                        RPG_RESET,
                        RPG_CURRENCY,
                        Game->Hero.item.item_amount[count - 1],
                        RPG_RESET
                    );
                }

                // Check if out of items
                if (count == 0) {
                    printf("%sNo items left%s\n", RPG_DAMAGE, RPG_RESET);
                    input_sticker = 0;
                    player_choice = 0;
                }
                // Otherwise
                else {
                    // Print Back before offering a choice
                    count++;

                    printf("%d. %sBack%s\n", count, RPG_GRAY, RPG_RESET);
                    printf("\n%sEnter your choice: %s", RPG_ICE, RPG_RESET);
                    scanf("%d", &player_choice);
                }

                // Check if they chose back
                // If so allow them to leave the loop back to the main
                // battle menu
                if (player_choice == count) {
                    input_sticker = 0;
                }
                // Otherwise check if it was a valid option
                // If it was print the item then use it up
                else if (player_choice > 0 && player_choice < count) {
                    count = 0;

                    // Get the name of the item being used
                    const char* usedItem = items(
                        Game->Hero.item.item_id[player_choice - 1], 0, Game
                    );

                    printf(
                        "The Hero used a %s%s%s\n",
                        getCombatColor(usedItem),
                        usedItem,
                        RPG_RESET
                    );

                    // Put the hero's temp def to his actual defense
                    // Incase the hero uses a defense boosting item
                    Game->Hero.stats.temp_def = Game->Hero.stats.def;
                    items(Game->Hero.item.item_id[player_choice - 1], 1, Game);

                    // If the choice is not in the last slot
                    // And the amount of items in it is 1
                    if ((player_choice != item_check) &&
                        (Game->Hero.item.item_amount[player_choice - 1] == 1)) {
                        // Move the items down one
                        for (int x = player_choice - 1; x < item_check; x++) {
                            Game->Hero.item.item_id[x] =
                                Game->Hero.item.item_id[x + 1];
                            Game->Hero.item.item_stackable[x] =
                                Game->Hero.item.item_stackable[x + 1];
                            Game->Hero.item.item_amount[x] =
                                Game->Hero.item.item_amount[x + 1];
                            count++;
                        }
                        // Erase the last item
                        Game->Hero.item.item_id[count] = 0;
                        Game->Hero.item.item_stackable[count] = 0;
                        Game->Hero.item.item_amount[count] = 0;
                        item_check--;
                    }

                    // Else if the item has one left and is in the last slot
                    else if (
                        Game->Hero.item.item_amount[player_choice - 1] == 1
                    ) {
                        // Erase it
                        Game->Hero.item.item_id[player_choice - 1] = 0;
                        Game->Hero.item.item_stackable[player_choice - 1] = 0;
                        Game->Hero.item.item_amount[player_choice - 1] = 0;
                        item_check--;
                    }

                    // Otherwise use one
                    else {
                        Game->Hero.item.item_amount[player_choice - 1]--;
                    }
                    // Allows player to leave
                    input_sticker = 0;
                    // Allows the enemy to retaliate
                    battle_check = 1;
                }
                // If the player input incorrectly
                else {
                    INCORRECT_INPUT;
                    player_choice = 0;
                }

                // Reset count
                count = 0;
            }
            input_sticker = 1;
        }

        // If the player chose 4
        else if (player_choice == 4) {
            // They run away with cowardice
            printf(
                "\n%sYou ran away from the battle!%s\n", RPG_GRAY, RPG_RESET
            );

            return 0;
        }

        // If the player input incorrectly
        else {
            printf("\nInvalid Choice! Please enter a number 1-4.\n\n");
            INCORRECT_INPUT;
            player_choice = 0;
        }

        // Check if the Hero attacked
        if (battle_check == 1) {
            // Set the enemy temp attack and temp defense
            // Equal to their actual atk and def
            Game->Enemy.stats.temp_atk = Game->Enemy.stats.atk;
            Game->Enemy.stats.temp_def = Game->Enemy.stats.def;

            // Apply buffs and debuffs
            buffs_debuffs(Game);

            // Apply Hero damage and effects
            damage_calculator(Game);

            // If they did and the Enemy is alive The Enemy attacks
            if (Game->Enemy.stats.hp > 0) {
                enemy_ai(Game);
            }
            // If the Enemy is dead play death message
            else {
                death(Game->Enemy.stats.enemy_type);
            }

            battle_check = 0;
            // Print known stats
            printf(
                "\n%s%s--- BATTLE STATS ---%s\n", RPG_BOLD, RPG_GOLD, RPG_RESET
            );

            printf(
                "Enemy HP: %s%d%s\n",
                RPG_DAMAGE,
                Game->Enemy.stats.hp,
                RPG_RESET
            );

            printf(
                "Enemy MP: %s%d%s\n", RPG_MANA, Game->Enemy.stats.mp, RPG_RESET
            );

            printf(
                "\nHero HP: %s%d%s\n",
                RPG_HEALTH,
                Game->Hero.stats.hp,
                RPG_RESET
            );

            printf(
                "Hero MP: %s%d%s\n", RPG_MANA, Game->Hero.stats.mp, RPG_RESET
            );

            // Reset temporary stats
            Game->Hero.stats.temp_atk = 0;
            Game->Enemy.stats.temp_atk = 0;
            Game->Hero.stats.temp_def = 0;
            Game->Enemy.stats.temp_def = 0;
        }
    }
    if (Game->Hero.stats.hp > 0) {
        level_up(Game);
    }
    return 1;
}
