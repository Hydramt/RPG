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
#include "RPG_Subfunctions.h"
#include "RPG_World.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void) {

    /**
     * @brief The Structure to contain the player character
     */
    World Game;

    int check = 1;
    while (check != 0) {
        check = save_menu(&Game, 0);
    }

    // Set random numbers for the game
    srand(time(NULL));

    // Start the World Menu
    playerWorld(&Game);

    // Goodbye message when the player exits
    printf("\nThanks for playing! See you next time! :)\n");

    return 0;
}
