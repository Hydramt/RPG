/**
 * @file save.c
 * @author your name (you@domain.com)
 * @brief
 * @version 0.1
 * @date 2026-11-29
 *
 * @copyright Copyright (c) 2026
 *
 */
#include "RPG_Colors.h"
#include "RPG_Subfunctions.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * @brief Loads an int based on the inputted file value and position
 *
 * @param filename The name of the file we are loading from
 * @param value What we are attempting to find in the file
 * @param position Whether or not we need to account for commas
 * @return Int of value
 */
int load(char filename[], char value[], int position) {
    // Open File
    FILE* file = fopen(filename, "r");

    int count = 0;
    char ch, num[100];

    // While we are looking for value
    while (strcmp(num, value)) {
        // Go forward a character
        ch = fgetc(file);

        // If character is a line break
        if (ch == '\n') {
            // Reset num and count
            num[0] = '\0';
            count = 0;
        }

        // Otherwise
        else {
            // Add character to num, add the end character, and add one to count
            num[count] = ch;
            num[count + 1] = '\0';
            count++;
        }
    }
    // For each number in position
    for (int i = 0; i < position; i++) {
        // Ignore a comma
        while (ch != ',') {
            ch = fgetc(file);
        }
        ch = fgetc(file);
    }

    // Reset count
    count = 0;
    // While we haven't found a linebreak
    while ((ch = fgetc(file)) != '\n') {
        // Get the character and add to count
        num[count] = ch;
        count++;
    }
    // Set count to the int of the num string
    count = atoi(num);

    // Close file
    fclose(file);

    // Return Count
    return count;
}

/**
 * @brief Loads the Hero's stats
 *
 * @param Game holds the world, the enemy and the hero
 * @param file_name Name of the file we are loading from
 */
void start_up(World* const Game, char file_name[]) {

    // Open the file we are loading
    FILE* file = fopen(file_name, "r");

    // If we have a file
    if (file != NULL) {
        // Close file
        fclose(file);

        // Set Hero stats to file stats
        Game->Hero.stats.hp = load(file_name, "Hp:", 0);
        Game->Hero.stats.max_hp = load(file_name, "Max_Hp:", 0);
        Game->Hero.stats.mp = load(file_name, "Mp:", 0);
        Game->Hero.stats.max_mp = load(file_name, "Max_Mp:", 0);
        Game->Hero.stats.atk = load(file_name, "Atk:", 0);
        Game->Hero.stats.def = load(file_name, "Def:", 0);
        Game->Hero.stats.exp = load(file_name, "Exp:", 0);
        Game->Hero.stats.lvl = load(file_name, "Lvl:", 0);
        Game->Hero.stats.gold = load(file_name, "Gold:", 0);
        // Give Hero file items
        Game->Hero.item.item_id[0] = load(file_name, "Item_1:", 0);
        Game->Hero.item.item_stackable[0] = load(file_name, "Item_1:", 1);
        Game->Hero.item.item_amount[0] = load(file_name, "Item_1:", 2);
        Game->Hero.item.item_id[1] = load(file_name, "Item_2:", 0);
        Game->Hero.item.item_stackable[1] = load(file_name, "Item_2:", 1);
        Game->Hero.item.item_amount[1] = load(file_name, "Item_2:", 2);
        Game->Hero.item.item_id[2] = load(file_name, "Item_3:", 0);
        Game->Hero.item.item_stackable[2] = load(file_name, "Item_3:", 1);
        Game->Hero.item.item_amount[2] = load(file_name, "Item_3:", 2);
        Game->Hero.item.item_id[3] = load(file_name, "Item_4:", 0);
        Game->Hero.item.item_stackable[3] = load(file_name, "Item_4:", 1);
        Game->Hero.item.item_amount[3] = load(file_name, "Item_4:", 2);
        Game->Hero.item.item_id[4] = load(file_name, "Item_5:", 0);
        Game->Hero.item.item_stackable[4] = load(file_name, "Item_5:", 1);
        Game->Hero.item.item_amount[4] = load(file_name, "Item_5:", 2);
        Game->Hero.item.item_id[5] = load(file_name, "Item_6:", 0);
        Game->Hero.item.item_stackable[5] = load(file_name, "Item_6:", 1);
        Game->Hero.item.item_amount[5] = load(file_name, "Item_6:", 2);
        Game->Hero.item.item_id[6] = load(file_name, "Item_7:", 0);
        Game->Hero.item.item_stackable[6] = load(file_name, "Item_7:", 1);
        Game->Hero.item.item_amount[6] = load(file_name, "Item_7:", 2);
        Game->Hero.item.item_id[7] = load(file_name, "Item_8:", 0);
        Game->Hero.item.item_stackable[7] = load(file_name, "Item_8:", 1);
        Game->Hero.item.item_amount[7] = load(file_name, "Item_8:", 2);
        Game->Hero.item.item_id[8] = load(file_name, "Item_9:", 0);
        Game->Hero.item.item_stackable[8] = load(file_name, "Item_9:", 1);
        Game->Hero.item.item_amount[8] = load(file_name, "Item_9:", 2);
        Game->Hero.item.item_id[9] = load(file_name, "Item_10:", 0);
        Game->Hero.item.item_stackable[9] = load(file_name, "Item_10:", 1);
        Game->Hero.item.item_amount[9] = load(file_name, "Item_10:", 2);
        // Give Hero file spells
        Game->Hero.spell.spell_id[0] = load(file_name, "Spell_1:", 0);
        Game->Hero.spell.spell_lvl[0] = load(file_name, "Spell_1:", 1);
        Game->Hero.spell.spell_type[0] = load(file_name, "Spell_1:", 2);
        Game->Hero.spell.spell_id[1] = load(file_name, "Spell_2:", 0);
        Game->Hero.spell.spell_lvl[1] = load(file_name, "Spell_2:", 1);
        Game->Hero.spell.spell_type[1] = load(file_name, "Spell_2:", 2);
        Game->Hero.spell.spell_id[2] = load(file_name, "Spell_3:", 0);
        Game->Hero.spell.spell_lvl[2] = load(file_name, "Spell_3:", 1);
        Game->Hero.spell.spell_type[2] = load(file_name, "Spell_3:", 2);
        Game->Hero.spell.spell_id[3] = load(file_name, "Spell_4:", 0);
        Game->Hero.spell.spell_lvl[3] = load(file_name, "Spell_4:", 1);
        Game->Hero.spell.spell_type[3] = load(file_name, "Spell_4:", 2);
        Game->Hero.spell.spell_id[4] = load(file_name, "Spell_5:", 0);
        Game->Hero.spell.spell_lvl[4] = load(file_name, "Spell_5:", 1);
        Game->Hero.spell.spell_type[4] = load(file_name, "Spell_5:", 2);
        Game->Hero.spell.spell_id[5] = load(file_name, "Spell_6:", 0);
        Game->Hero.spell.spell_lvl[5] = load(file_name, "Spell_6:", 1);
        Game->Hero.spell.spell_type[5] = load(file_name, "Spell_6:", 2);
        Game->Hero.spell.spell_id[6] = load(file_name, "Spell_7:", 0);
        Game->Hero.spell.spell_lvl[6] = load(file_name, "Spell_7:", 1);
        Game->Hero.spell.spell_type[6] = load(file_name, "Spell_7:", 2);
        Game->Hero.spell.spell_id[7] = load(file_name, "Spell_8:", 0);
        Game->Hero.spell.spell_lvl[7] = load(file_name, "Spell_8:", 1);
        Game->Hero.spell.spell_type[7] = load(file_name, "Spell_8:", 2);
        Game->Hero.spell.spell_id[8] = load(file_name, "Spell_9:", 0);
        Game->Hero.spell.spell_lvl[8] = load(file_name, "Spell_9:", 1);
        Game->Hero.spell.spell_type[8] = load(file_name, "Spell_9:", 2);
        Game->Hero.spell.spell_id[9] = load(file_name, "Spell_10:", 0);
        Game->Hero.spell.spell_lvl[9] = load(file_name, "Spell_10:", 1);
        Game->Hero.spell.spell_type[9] = load(file_name, "Spell_10:", 2);
    }
    // Otherwise
    else {
        // Close file
        fclose(file);
        // Set starting stats
        Game->Hero.stats.hp = 100;
        Game->Hero.stats.max_hp = 100;
        Game->Hero.stats.mp = 100;
        Game->Hero.stats.max_mp = 100;
        Game->Hero.stats.atk = 5;
        Game->Hero.stats.def = 1;
        Game->Hero.stats.exp = 0;
        Game->Hero.stats.lvl = 1;
        Game->Hero.stats.gold = 50;
        // Set starting items
        Game->Hero.item.item_id[0] = 1;
        Game->Hero.item.item_stackable[0] = 1;
        Game->Hero.item.item_amount[0] = 2;
        Game->Hero.item.item_id[1] = 2;
        Game->Hero.item.item_stackable[1] = 1;
        Game->Hero.item.item_amount[1] = 1;
        Game->Hero.item.item_id[2] = 3;
        Game->Hero.item.item_stackable[2] = 1;
        Game->Hero.item.item_amount[2] = 1;
        Game->Hero.item.item_id[3] = 0;
        Game->Hero.item.item_stackable[3] = 0;
        Game->Hero.item.item_amount[3] = 0;
        Game->Hero.item.item_id[4] = 0;
        Game->Hero.item.item_stackable[4] = 0;
        Game->Hero.item.item_amount[4] = 0;
        Game->Hero.item.item_id[5] = 0;
        Game->Hero.item.item_stackable[5] = 0;
        Game->Hero.item.item_amount[5] = 0;
        Game->Hero.item.item_id[6] = 0;
        Game->Hero.item.item_stackable[6] = 0;
        Game->Hero.item.item_amount[6] = 0;
        Game->Hero.item.item_id[7] = 0;
        Game->Hero.item.item_stackable[7] = 0;
        Game->Hero.item.item_amount[7] = 0;
        Game->Hero.item.item_id[8] = 0;
        Game->Hero.item.item_stackable[8] = 0;
        Game->Hero.item.item_amount[8] = 0;
        Game->Hero.item.item_id[9] = 0;
        Game->Hero.item.item_stackable[9] = 0;
        Game->Hero.item.item_amount[9] = 0;
        // Set starting spells
        Game->Hero.spell.spell_id[0] = 1;
        Game->Hero.spell.spell_lvl[0] = 0;
        Game->Hero.spell.spell_type[0] = 0;
        Game->Hero.spell.spell_id[1] = 2;
        Game->Hero.spell.spell_lvl[1] = 0;
        Game->Hero.spell.spell_type[1] = 0;
        Game->Hero.spell.spell_id[2] = 3;
        Game->Hero.spell.spell_lvl[2] = 0;
        Game->Hero.spell.spell_type[2] = 0;
        Game->Hero.spell.spell_id[3] = 4;
        Game->Hero.spell.spell_lvl[3] = 0;
        Game->Hero.spell.spell_type[3] = 0;
        Game->Hero.spell.spell_id[4] = 0;
        Game->Hero.spell.spell_lvl[4] = 0;
        Game->Hero.spell.spell_type[4] = 0;
        Game->Hero.spell.spell_id[5] = 0;
        Game->Hero.spell.spell_lvl[5] = 0;
        Game->Hero.spell.spell_type[5] = 0;
        Game->Hero.spell.spell_id[6] = 0;
        Game->Hero.spell.spell_lvl[6] = 0;
        Game->Hero.spell.spell_type[6] = 0;
        Game->Hero.spell.spell_id[7] = 0;
        Game->Hero.spell.spell_lvl[7] = 0;
        Game->Hero.spell.spell_type[7] = 0;
        Game->Hero.spell.spell_id[8] = 0;
        Game->Hero.spell.spell_lvl[8] = 0;
        Game->Hero.spell.spell_type[8] = 0;
        Game->Hero.spell.spell_id[9] = 0;
        Game->Hero.spell.spell_lvl[9] = 0;
        Game->Hero.spell.spell_type[9] = 0;
    }
    // Set buffs/debuffs to 0
    Game->Hero.buff.stone_skin = 0;
    Game->Hero.buff.iron_skin = 0;
    Game->Hero.buff.frenzy = 0;
    Game->Hero.buff.cleanse = 0;
    Game->Hero.debuff.burn = 0;
    Game->Hero.debuff.poison = 0;
    Game->Hero.debuff.chill = 0;
    Game->Hero.debuff.slime = 0;

    // Set 11th item/spell to 0
    Game->Hero.item.item_id[10] = 0;
    Game->Hero.spell.spell_id[10] = 0;

    // In case the Enemy isn't chosen properly set Enemy hp to 0
    Game->Enemy.stats.hp = 0;

    // Set Enemy's Buffs/Debuffs starting at 0
    Game->Enemy.buff.stone_skin = 0;
    Game->Enemy.buff.iron_skin = 0;
    Game->Enemy.buff.frenzy = 0;
    Game->Enemy.buff.cleanse = 0;
    Game->Enemy.debuff.burn = 0;
    Game->Enemy.debuff.poison = 0;
    Game->Enemy.debuff.chill = 0;
    Game->Enemy.debuff.slime = 0;
    // Set Gimmicks to 0
    Game->Enemy.gimmick.burn_absorb = 0;
    Game->Enemy.gimmick.poison_heal = 0;

    // Spell upgrades don't carry over
    reset_skills();
}

/**
 * @brief Save
 *
 * @param Game holds the world, the enemy and the hero
 * @param file_name Name of the file we are loading from
 * @return Overwrite or create new save file
 */
int save(World* const Game, char file_name[]) {

    // Open file to write
    FILE* file = fopen(file_name, "w");

    // Write Hero's stats
    fprintf(file, "Hp: %d\n", Game->Hero.stats.hp);
    fprintf(file, "Max_Hp: %d\n", Game->Hero.stats.max_hp);
    fprintf(file, "Mp: %d\n", Game->Hero.stats.mp);
    fprintf(file, "Max_Mp: %d\n", Game->Hero.stats.max_mp);
    fprintf(file, "Atk: %d\n", Game->Hero.stats.atk);
    fprintf(file, "Def: %d\n", Game->Hero.stats.def);
    fprintf(file, "Exp: %d\n", Game->Hero.stats.exp);
    fprintf(file, "Lvl: %d\n", Game->Hero.stats.lvl);
    fprintf(file, "Gold: %d\n\n", Game->Hero.stats.gold);

    // Write Hero's items
    fprintf(
        file,
        "Item_1: %d, %d, %d\n",
        Game->Hero.item.item_id[0],
        Game->Hero.item.item_stackable[0],
        Game->Hero.item.item_amount[0]
    );
    fprintf(
        file,
        "Item_2: %d, %d, %d\n",
        Game->Hero.item.item_id[1],
        Game->Hero.item.item_stackable[1],
        Game->Hero.item.item_amount[1]
    );
    fprintf(
        file,
        "Item_3: %d, %d, %d\n",
        Game->Hero.item.item_id[2],
        Game->Hero.item.item_stackable[2],
        Game->Hero.item.item_amount[2]
    );
    fprintf(
        file,
        "Item_4: %d, %d, %d\n",
        Game->Hero.item.item_id[3],
        Game->Hero.item.item_stackable[3],
        Game->Hero.item.item_amount[3]
    );
    fprintf(
        file,
        "Item_5: %d, %d, %d\n",
        Game->Hero.item.item_id[4],
        Game->Hero.item.item_stackable[4],
        Game->Hero.item.item_amount[4]
    );
    fprintf(
        file,
        "Item_6: %d, %d, %d\n",
        Game->Hero.item.item_id[5],
        Game->Hero.item.item_stackable[5],
        Game->Hero.item.item_amount[5]
    );
    fprintf(
        file,
        "Item_7: %d, %d, %d\n",
        Game->Hero.item.item_id[6],
        Game->Hero.item.item_stackable[6],
        Game->Hero.item.item_amount[6]
    );
    fprintf(
        file,
        "Item_8: %d, %d, %d\n",
        Game->Hero.item.item_id[7],
        Game->Hero.item.item_stackable[7],
        Game->Hero.item.item_amount[7]
    );
    fprintf(
        file,
        "Item_9: %d, %d, %d\n",
        Game->Hero.item.item_id[8],
        Game->Hero.item.item_stackable[8],
        Game->Hero.item.item_amount[8]
    );
    fprintf(
        file,
        "Item_10: %d, %d, %d\n\n",
        Game->Hero.item.item_id[9],
        Game->Hero.item.item_stackable[9],
        Game->Hero.item.item_amount[9]
    );

    // Write Hero's spells
    fprintf(
        file,
        "Spell_1: %d, %d, %d\n",
        Game->Hero.spell.spell_id[0],
        Game->Hero.spell.spell_lvl[0],
        Game->Hero.spell.spell_type[0]
    );
    fprintf(
        file,
        "Spell_2: %d, %d, %d\n",
        Game->Hero.spell.spell_id[1],
        Game->Hero.spell.spell_lvl[1],
        Game->Hero.spell.spell_type[1]
    );
    fprintf(
        file,
        "Spell_3: %d, %d, %d\n",
        Game->Hero.spell.spell_id[2],
        Game->Hero.spell.spell_lvl[2],
        Game->Hero.spell.spell_type[2]
    );
    fprintf(
        file,
        "Spell_4: %d, %d, %d\n",
        Game->Hero.spell.spell_id[3],
        Game->Hero.spell.spell_lvl[3],
        Game->Hero.spell.spell_type[3]
    );
    fprintf(
        file,
        "Spell_5: %d, %d, %d\n",
        Game->Hero.spell.spell_id[4],
        Game->Hero.spell.spell_lvl[4],
        Game->Hero.spell.spell_type[4]
    );
    fprintf(
        file,
        "Spell_6: %d, %d, %d\n",
        Game->Hero.spell.spell_id[5],
        Game->Hero.spell.spell_lvl[5],
        Game->Hero.spell.spell_type[5]
    );
    fprintf(
        file,
        "Spell_7: %d, %d, %d\n",
        Game->Hero.spell.spell_id[6],
        Game->Hero.spell.spell_lvl[6],
        Game->Hero.spell.spell_type[6]
    );
    fprintf(
        file,
        "Spell_8: %d, %d, %d\n",
        Game->Hero.spell.spell_id[7],
        Game->Hero.spell.spell_lvl[7],
        Game->Hero.spell.spell_type[7]
    );
    fprintf(
        file,
        "Spell_9: %d, %d, %d\n",
        Game->Hero.spell.spell_id[8],
        Game->Hero.spell.spell_lvl[8],
        Game->Hero.spell.spell_type[8]
    );
    fprintf(
        file,
        "Spell_10: %d, %d, %d\n",
        Game->Hero.spell.spell_id[9],
        Game->Hero.spell.spell_lvl[9],
        Game->Hero.spell.spell_type[9]
    );

    // Close the file
    fclose(file);

    // Return a success
    return 1;
}

// Prints the basic information about the file's save states
int print_saves() {
    // For checking if all of the files are empty
    int check = 0;

    // Three times (Once per file)
    for (int i = 0; i < 3; i++) {
        char file_name[12];
        // If it's the first run print file one
        if (i == 0) {
            strcpy(file_name, "save_1.txt");
        }
        // If it's the second run print file two
        else if (i == 1) {
            strcpy(file_name, "save_2.txt");
        }
        // If it's the third run print file three
        else if (i == 2) {
            strcpy(file_name, "save_3.txt");
        }
        // Open the appropriate file
        FILE* file = fopen(file_name, "r");

        // Box
        printf("----------------\n");
        // If no save data for that file
        if (file == NULL) {
            fclose(file);
            // Print Empty File
            printf("   %sEmpty File%s\n", RPG_EMPTY, RPG_RESET);
            // Add one to check
            check++;
        }
        // Otherwise
        else {
            fclose(file);
            // Print save number
            printf("Save: %d\n", i + 1);
            // Print hp/max hp
            printf(
                "%sHp:%d/%d%s\n",
                RPG_DAMAGE,
                load(file_name, "Hp:", 0),
                load(file_name, "Max_Hp:", 0),
                RPG_RESET
            );
            // Print mp/max mp
            printf(
                "%sMp:%d/%d%s\n",
                RPG_MANA,
                load(file_name, "Mp:", 0),
                load(file_name, "Max_Mp:", 0),
                RPG_RESET
            );
            // Print lvl
            printf(
                "%sLevel:%d%s\n",
                RPG_CURRENCY,
                load(file_name, "Lvl:", 0),
                RPG_RESET
            );
            // Print exp
            printf(
                "%sExp:%d%s\n",
                RPG_CURRENCY,
                load(file_name, "Exp:", 0),
                RPG_RESET
            );
        }
        // Close box
        printf("----------------\n");
    }
    // If all three were empty, return 1
    if (check == 3) {
        return 1;
    }
    // Otherwise return 0
    return 0;
}

/**
 * @brief Makes the save menu for the player
 *
 * @param Game holds the world, the enemy and the hero
 * @return print of save menu and options to save and load
 */
int save_menu(World* const Game, int saving) {
    // Input
    int input,
        // Checking if they typed the right thing to continue
        input_sticker = 0,
        // Checking for the submenus
        input_sticker_2 = 0;

    while (input_sticker == 0) {
        int menu_check = 2;
        // Print menu
        printf("1. New Game\n");
        // Checks if the user is allowed to save
        if (saving == 1) {
            // If they are increase the option number by one
            printf("2. Save\n");
            menu_check++;
        }
        printf("%d. Load\n", menu_check);
        menu_check++;
        printf("%d. Back\n", menu_check);
        // Get the user's input
        scanf("%d", &input);

        // If New Game
        if (input == 1) {
            // Start up the game with a nonsense file so it sets to beginner
            start_up(Game, "New_Game.txt");
            // Lets you leave the menus
            input_sticker = 1;
        }
        // Otherwise if player chose saves
        else if (input == 2 && saving == 1) {
            // Keeps the player in menu if they input an invalid input
            while (input_sticker_2 == 0) {
                // Print the save files
                print_saves();
                // Allow them to escape the menu
                printf("4. Back\n");
                // Get input
                printf("Choose a Save:");
                scanf("%d", &input);
                // If the player chooses a save
                if (input == 1) {
                    // Save over file 1
                    input_sticker = save(Game, "save_1.txt");
                    input_sticker_2 = 1;
                } else if (input == 2) {
                    // Save over file 2
                    input_sticker = save(Game, "save_2.txt");
                    input_sticker_2 = 1;
                } else if (input == 3) {
                    // Save over file 3
                    input_sticker = save(Game, "save_3.txt");
                    input_sticker_2 = 1;
                }
                // If the Player chooses back
                else if (input == 4) {
                    // Send the out of the menu
                    input_sticker_2 = 1;
                }
                // If the player inputted incorrectly
                else {
                    INCORRECT_INPUT;
                    input = 0;
                }
            }
            // Reset the input sticker
            input_sticker_2 = 0;
        }
        // Otherwise if Player chose load
        else if (input == 2 || (input == 3 && saving == 1)) {
            // Keeps the player in menu if they input an invalid input
            while (input_sticker_2 == 0) {
                // Print the save files
                print_saves();
                // Allow them to escape the menu
                printf("4. Back\n");
                // Get input
                printf("Choose a Save:");
                scanf("%d", &input);
                // If the Player chooses a save
                if (input == 1) {
                    // Load file 1
                    start_up(Game, "save_1.txt");
                    input_sticker_2 = 1;
                    input_sticker = 1;
                } else if (input == 2) {
                    // Load file 2
                    start_up(Game, "save_2.txt");
                    input_sticker_2 = 1;
                    input_sticker = 1;
                } else if (input == 3) {
                    // Load file 3
                    start_up(Game, "save_3.txt");
                    input_sticker_2 = 1;
                    input_sticker = 1;
                }
                // If the Player chooses back
                else if (input == 4) {
                    // Send the out of the menu
                    input_sticker_2 = 1;
                }
                // If the player inputted incorrectly
                else {
                    INCORRECT_INPUT;
                    input = 0;
                }
            }
            // Reset the input sticker
            input_sticker_2 = 0;
        }
        // If player chooses back
        else if (input == 3 || (input == 4 && saving == 1)) {
            // Send the out of the menu
            return 1;
        }
        // If the player did not input correctly
        else {
            INCORRECT_INPUT;
            input = 0;
        }
    }
    return 0;
}
