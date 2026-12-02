/**
 * @file RPG_Main.c
 * @author Gavin O. , Aniel S.
 * @brief RPG_Game
 * @version 0.1
 * @date 2026-10-15
 *
 * @copyright Copyright (c) 2026
 *
 */
#include "RPG_Assets.h"
#include "RPG_Subfunctions.h"
#include "RPG_World.h"
#include "combat.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

int main(void) {

    /**
     * @brief The Structure to contain the player character
     */
    World Game;

    int check = 1;
    while (check != 0) {
        check = save_menu(&Game);
    }

    // In case the Enemy isn't chosen properly set Enemy hp to 0
    Game.Enemy.stats.hp = 0;

    // Set Enemy's Buffs/Debuffs starting at 0
    Game.Enemy.buff.stone_skin = 0;
    Game.Enemy.buff.iron_skin = 0;
    Game.Enemy.buff.frenzy = 0;
    Game.Enemy.buff.cleanse = 0;
    Game.Enemy.debuff.burn = 0;
    Game.Enemy.debuff.poison = 0;
    Game.Enemy.debuff.chill = 0;
    Game.Enemy.debuff.slime = 0;
    // Set Gimmicks to 0
    Game.Enemy.gimmick.burn_absorb = 0;
    Game.Enemy.gimmick.poison_heal = 0;

    // Set random numbers for the game
    srand(time(NULL));

    // Start the World Menu
    playerWorld(&Game);

    // Goodbye message when the player exits
    printf("\nThanks for playing! See you next time! :)\n");

    return 0;
}
