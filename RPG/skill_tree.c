/**
 * @file skill_tree.c
 * @brief this lets the hero upgrade their skills
 */

#include "RPG_Colors.h"
#include "RPG_Subfunctions.h"
#include <stdio.h>

// Level of each spell
int skill_level[10] = {1, 1, 1, 1, 1, 1, 1, 1, 1, 1};

// Sets every spell back to level 1
void reset_skills(void) {
    for (int i = 0; i < 10; i++) {
        skill_level[i] = 1;
    }
}

// only the damage spells can be upgraded
// Firebolt, Poison Shot, Icy Spray, Slime Shot, Magic Missile
int can_upgrade(int spell_id) {
    if (spell_id == 2 || spell_id == 4 || spell_id == 5 || spell_id == 7 ||
        spell_id == 8) {
        return 1;
    }
    return 0;
}

// Level 1 is x1 damage level 2 is x2 level 3 is x4
int skill_mult(int spell_id) {
    int mult = 1;
    for (int i = 1; i < skill_level[spell_id]; i++) {
        mult = mult * 2;
    }
    return mult;
}

int skill_tree(World* const Game) {
    int choice = -1;

    // keep the skill tree open until the player leaves
    while (choice != 0) {
        printf("\n%s%s=== SKILL TREE ===%s\n", RPG_BOLD, RPG_GOLD, RPG_RESET);
        printf(
            "Current Gold: %s%d%s\n\n",
            RPG_CURRENCY,
            Game->Hero.stats.gold,
            RPG_RESET
        );

        // print every spell the Hero knows
        for (int i = 0; i < 10; i++) {
            int id = Game->Hero.spell.spell_id[i];
            if (id != 0) {
                printf(
                    "%d. %s%s%s",
                    i + 1,
                    RPG_MAGIC,
                    spells(i, 0, Game),
                    RPG_RESET
                );
                if (can_upgrade(id)) {
                    printf(" Lvl %d/3\n", skill_level[id]);
                } else {
                    printf(" %s(Can't be upgraded)%s\n", RPG_GRAY, RPG_RESET);
                }
            }
        }
        printf("%s0. Back%s\n", RPG_GRAY, RPG_RESET);
        printf("\n%sChoose a spell: %s", RPG_ICE, RPG_RESET);

        // if they typed something that isn't a number
        if (scanf("%d", &choice) != 1) {
            INCORRECT_INPUT;
            choice = -1;
        }
        // leave
        else if (choice == 0) {
            printf("%sYou left the Skill Tree.%s\n", RPG_GRAY, RPG_RESET);
        }
        // if they picked a spell they know
        else if (choice >= 1 && choice <= 10 &&
                 Game->Hero.spell.spell_id[choice - 1] != 0) {
            int id = Game->Hero.spell.spell_id[choice - 1];
            // level 1 to2 costs 100 gold level 2 to 3 costs 200 gold
            int cost = skill_level[id] * 100;

            if (can_upgrade(id) == 0) {
                printf(
                    "%sThat spell can't be upgraded.%s\n",
                    RPG_DAMAGE,
                    RPG_RESET
                );
            } else if (skill_level[id] >= 3) {
                printf(
                    "%sThat spell is already max level.%s\n",
                    RPG_DAMAGE,
                    RPG_RESET
                );
            } else if (Game->Hero.stats.gold < cost) {
                printf(
                    "%sNot enough gold. You need %d.%s\n",
                    RPG_DAMAGE,
                    cost,
                    RPG_RESET
                );
            } else {
                Game->Hero.stats.gold -= cost;
                skill_level[id]++;
                printf(
                    "%s%s%s is now %sLvl %d%s and does %sx%d damage!%s\n",
                    RPG_MAGIC,
                    spells(choice - 1, 0, Game),
                    RPG_RESET,
                    RPG_GOLD,
                    skill_level[id],
                    RPG_RESET,
                    RPG_DAMAGE,
                    skill_mult(id),
                    RPG_RESET
                );
            }
        } else {
            printf("%sInvalid spell option.%s\n", RPG_DAMAGE, RPG_RESET);
        }
    }

    return 0;
}
