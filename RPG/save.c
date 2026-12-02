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
#include "RPG_Subfunctions.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int load(char filename[], char value[], int position) {
    FILE* file = fopen(filename, "r");

    int count = 0;
    char ch, num[100];
    while (strcmp(num, value)) {
        ch = fgetc(file);
        if (ch == '\n') {
            num[0] = '\0';
            count = 0;
        } else {
            num[count] = ch;
            num[count + 1] = '\0';
            count++;
        }
    }
    for (int i = 0; i < position; i++) {
        while (ch != ',') {
            ch = fgetc(file);
        }
        ch = fgetc(file);
    }
    count = 0;
    while ((ch = fgetc(file)) != '\n') {
        num[count] = ch;
        count++;
    }
    count = atoi(num);

    fclose(file);
    return count;
}

void start_up(World* const Game, char file_name[]) {

    FILE* file = fopen(file_name, "r");

    if (file != NULL) {
        fclose(file);
        Game->Hero.stats.hp = load(file_name, "Hp:", 0);
        Game->Hero.stats.max_hp = load(file_name, "Max_Hp:", 0);
        Game->Hero.stats.mp = load(file_name, "Mp:", 0);
        Game->Hero.stats.max_mp = load(file_name, "Max_Mp:", 0);
        Game->Hero.stats.atk = load(file_name, "Atk:", 0);
        Game->Hero.stats.def = load(file_name, "Def:", 0);
        Game->Hero.stats.exp = load(file_name, "Exp:", 0);
        Game->Hero.stats.lvl = load(file_name, "Lvl:", 0);
        Game->Hero.stats.gold = load(file_name, "Gold:", 0);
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
    } else {
        fclose(file);
        Game->Hero.stats.hp = 100;
        Game->Hero.stats.max_hp = 100;
        Game->Hero.stats.mp = 100;
        Game->Hero.stats.max_mp = 100;
        Game->Hero.stats.atk = 5;
        Game->Hero.stats.def = 1;
        Game->Hero.stats.exp = 0;
        Game->Hero.stats.lvl = 1;
        Game->Hero.stats.gold = 50;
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
    Game->Hero.buff.stone_skin = 0;
    Game->Hero.buff.iron_skin = 0;
    Game->Hero.buff.frenzy = 0;
    Game->Hero.buff.cleanse = 0;
    Game->Hero.debuff.burn = 0;
    Game->Hero.debuff.poison = 0;
    Game->Hero.debuff.chill = 0;
    Game->Hero.debuff.slime = 0;
    Game->Hero.item.item_id[10] = 0;
}

int save(World* const Game, char file_name[]) {

    FILE* check = fopen(file_name, "r");

    if (check == NULL) {
        printf("Empty File\n");
        return 0;
    }

    fclose(check);

    FILE* file = fopen(file_name, "w");

    fprintf(file, "Hp: %d\n", Game->Hero.stats.hp);
    fprintf(file, "Max_Hp: %d\n", Game->Hero.stats.max_hp);
    fprintf(file, "Mp: %d\n", Game->Hero.stats.mp);
    fprintf(file, "Max_Mp: %d\n", Game->Hero.stats.max_mp);
    fprintf(file, "Atk: %d\n", Game->Hero.stats.atk);
    fprintf(file, "Def: %d\n", Game->Hero.stats.def);
    fprintf(file, "Exp: %d\n", Game->Hero.stats.exp);
    fprintf(file, "Lvl: %d\n", Game->Hero.stats.lvl);
    fprintf(file, "Gold: %d\n\n", Game->Hero.stats.gold);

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

    fclose(file);

    return 1;
}

int print_saves() {
    int check = 0;
    for (int i = 0; i < 3; i++) {
        char file_name[12];
        if (i == 0) {
            strcpy(file_name, "save_1.txt");
        } else if (i == 1) {
            strcpy(file_name, "save_2.txt");
        } else if (i == 2) {
            strcpy(file_name, "save_3.txt");
        }
        FILE* file = fopen(file_name, "r");

        printf("----------------\n");
        if (file == NULL) {
            fclose(file);
            printf("   Empty File\n");
            check++;
        } else {
            fclose(file);
            printf("Save:%d\n", i + 1);
            printf(
                "Hp:%d/%d\n",
                load(file_name, "Hp:", 0),
                load(file_name, "Max_Hp:", 0)
            );
            printf(
                "Mp:%d/%d\n",
                load(file_name, "Mp:", 0),
                load(file_name, "Max_Mp:", 0)
            );
            printf("Level:%d\n", load(file_name, "Lvl:", 0));
            printf("Exp:%d\n", load(file_name, "Exp:", 0));
        }
        printf("----------------\n");
    }
    if (check == 3) {
        return 1;
    }
    return 0;
}

int save_menu(World* const Game) {
    int input, input_sticker = 0, input_sticker_2 = 0;

    while (input_sticker == 0) {
        printf("1. New Game\n");
        printf("2. Save\n");
        printf("3. Load\n");
        printf("4. Back\n");
        scanf("%d", &input);
        if (input == 1) {
            start_up(Game, "New_Game.txt");
            input_sticker = 1;
        } else if (input == 2) {
            while (input_sticker_2 == 0) {
                int check = print_saves();
                printf("4. Back\n");
                if (check = 0) {
                    printf("Choose a Save:");
                    scanf("%d", &input);
                    if (input == 1) {
                        input_sticker = save(Game, "save_1.txt");
                        input_sticker_2 = 1;
                    } else if (input == 2) {
                        input_sticker = save(Game, "save_2.txt");
                        input_sticker_2 = 1;
                    } else if (input == 3) {
                        input_sticker = save(Game, "save_3.txt");
                        input_sticker_2 = 1;
                    } else if (input == 4) {
                        input_sticker_2 = 1;
                    }
                } else {
                    printf("No files to load\n");
                    input_sticker_2 = 1;
                }
            }
            input_sticker_2 = 0;
        } else if (input == 3) {
            while (input_sticker_2 == 0) {
                print_saves();
                printf("4. Back\n");
                printf("Choose a Save:");
                scanf("%d", &input);
                if (input == 1) {
                    start_up(Game, "save_1.txt");
                    input_sticker_2 = 1;
                    input_sticker = 1;
                } else if (input == 2) {
                    start_up(Game, "save_2.txt");
                    input_sticker_2 = 1;
                    input_sticker = 1;
                } else if (input == 3) {
                    start_up(Game, "save_3.txt");
                    input_sticker_2 = 1;
                    input_sticker = 1;
                } else if (input == 4) {
                    input_sticker_2 = 1;
                }
            }
            input_sticker_2 = 0;
        } else if (input == 4) {
            return 1;
        }
    }
    return 0;
}
