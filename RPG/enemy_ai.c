#include "RPG_Assets.h"
#include "RPG_Colors.h"
#include "RPG_Subfunctions.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

int enemy_ai(
    /**
     * @brief The Structure to contain the player character
     */
    World* const Game
) {

    // Mad Bunny AI
    if (Game->Enemy.stats.enemy_type == 1) {
        // The Mad Bunny makes a random choice between 1 abd 4
        int decision = (rand() % 4) + 1;
        // If Mad Bunny is at half health and has 20 mana
        // It burns 20 mp to enter a Frenzy
        if ((Game->Enemy.stats.hp <= (Game->Enemy.stats.max_hp / 2)) &&
            Game->Enemy.stats.mp >= 20) {
            printf(
                "%sMad Bunny%s entered a %sFrenzy!%s",
                RPG_DAMAGE,
                RPG_RESET,
                RPG_AMBER,
                RPG_RESET
            );
            Game->Enemy.buff.frenzy = 5;
            Game->Enemy.stats.mp = 0;
            Game->Enemy.stats.temp_atk = 0;
        }
        // Otherwise it checks if it is in a rage, and if it isn't
        // And it rolled a 4 it lollygags instead of anything else
        else if (decision == 4 && Game->Enemy.buff.frenzy <= 0) {
            printf("%sMad Bunny%s lollygags", RPG_DAMAGE, RPG_RESET);
            Game->Enemy.stats.temp_atk = 0;
        }
        // Then if it is in a rage it headbutts hard
        else if (Game->Enemy.buff.frenzy > 0) {
            printf("%sMad Bunny%s headbutts hard", RPG_DAMAGE, RPG_RESET);
        }
        // If it is not in a rage it just headbutts regularly
        else {
            printf("%sMad Bunny%s headbutts", RPG_DAMAGE, RPG_RESET);
        }
    }

    // Flame Wolf AI
    else if (Game->Enemy.stats.enemy_type == 2) {

        // The Flame Wolf makes a random choice between 1 abd 4
        int decision = (rand() % 3) + 1;

        // If the Flame Wolf is not on fire and has ten mana
        if (Game->Enemy.debuff.burn <= 0 && Game->Enemy.stats.mp > 10) {
            // The Flame Wolf sets itself on fire for 10 mana
            Game->Enemy.stats.mp = Game->Enemy.stats.mp - 10;
            Game->Enemy.debuff.burn = Game->Enemy.debuff.burn + 5;
            printf(
                "The %sFlame Wolf%s %signited!%s",
                RPG_FIRE,
                RPG_RESET,
                RPG_FIRE,
                RPG_RESET
            );
            Game->Enemy.stats.temp_atk = 0;
        }
        // If the Flame Wolf has less then 5 mp and has more than 0 burn
        else if (Game->Enemy.stats.mp <= 5 && Game->Enemy.debuff.burn > 0) {
            // If The Flame Wolf would make more mana than it can hold
            if (((Game->Enemy.debuff.burn * 5) + Game->Enemy.stats.mp) >
                Game->Enemy.stats.max_mp) {
                // Only add as much mp as The Flame Wolf can hold
                while (Game->Enemy.stats.mp <= Game->Enemy.stats.max_mp) {
                    Game->Enemy.stats.mp += 5;
                    Game->Enemy.debuff.burn--;
                }
                // Stop mp from overflowing
                Game->Enemy.stats.mp = Game->Enemy.stats.max_mp;
            }
            // Otherwise eat up all the burn into mp
            else {
                Game->Enemy.stats.mp =
                    (Game->Enemy.debuff.burn * 5) + Game->Enemy.stats.mp;
                Game->Enemy.debuff.burn = 0;
            }
            Game->Enemy.stats.temp_atk = 0;
            printf(
                "The %sFlame Wolf%s drank the %sflames%s",
                RPG_FIRE,
                RPG_RESET,
                RPG_FIRE,
                RPG_RESET
            );
        }
        // If the decision is 3 and the Flame Wolf has 10 or more mana
        else if (decision > 2 && Game->Enemy.stats.mp >= 10) {
            // Flame wolf does extra damage equal to its burn for 10 mana
            Game->Enemy.stats.temp_atk =
                Game->Enemy.stats.temp_atk + Game->Enemy.debuff.burn;
            Game->Enemy.stats.mp = Game->Enemy.stats.mp - 10;
            // And deals 1/2 of its burn to the Hero
            Game->Hero.debuff.burn += (Game->Enemy.debuff.burn * 0.5);
            printf(
                "The %sFlame Wolf%s slices with its %sfiery claws%s",
                RPG_FIRE,
                RPG_RESET,
                RPG_FIRE,
                RPG_RESET
            );
        }
        // If the enemy has burn
        else if (Game->Enemy.debuff.burn > 0) {
            // Flame wolf burns hotter getting more burn
            // Dealing damage equal to burn
            // And adding a bit of mana
            Game->Enemy.debuff.burn += 3;
            Game->Enemy.stats.temp_atk = Game->Enemy.debuff.burn;
            Game->Enemy.stats.mp += 5;
            printf(
                "The %sFlame Wolf%s %sburns hotter!%s",
                RPG_FIRE,
                RPG_RESET,
                RPG_FIRE,
                RPG_RESET
            );
        }
        // If The Fire Wolf has no burn and no mana
        else {
            printf(
                "The %sFlame Wolf%s slices with its claws", RPG_FIRE, RPG_RESET
            );
        }
    }

    // Slime AI
    else if (Game->Enemy.stats.enemy_type == 3) {

        // If Slimes have less hp than they should
        while (((Game->Enemy.gimmick.multiply - 1) * 20) >
               Game->Enemy.stats.hp) {
            // A Slime is murdered
            Game->Enemy.gimmick.multiply -= 1;
            Game->Enemy.stats.max_hp -= 20;
            Game->Enemy.debuff.burn = 0;
            Game->Enemy.debuff.chill = 0;
            Game->Enemy.debuff.poison = 0;
            Game->Enemy.debuff.slime = 0;
        }

        // For each Slime
        for (int i = 0; i < Game->Enemy.gimmick.multiply; i++) {

            // If there is more than one Slime
            if (Game->Enemy.gimmick.multiply > 1) {

                // If The Hero has no slime
                if (Game->Hero.debuff.slime == 0) {
                    // Add 4 slime and 0 dmg
                    printf(
                        "%sSlime %d%s slimes you", RPG_SLIME, i + 1, RPG_RESET
                    );
                    Game->Enemy.stats.temp_atk = 0;
                    Game->Hero.debuff.slime = 4;
                }

                // If The Hero has less than 5 slime
                else if (Game->Hero.debuff.slime < 5) {
                    // Add 2 slime and deal normal dmg
                    printf(
                        "%sSlime %d%s attempts to engulf you",
                        RPG_SLIME,
                        i + 1,
                        RPG_RESET
                    );
                    Game->Hero.debuff.slime += 2;
                }

                // If The Hero has less than 10 slime
                else if (Game->Hero.debuff.slime < 10) {
                    // Add 2 slime and deal double dmg
                    printf(
                        "%sSlime %d%s surrounds you",
                        RPG_SLIME,
                        i + 1,
                        RPG_RESET
                    );
                    Game->Hero.debuff.slime += 2;
                    Game->Enemy.stats.temp_atk *= 2;
                }

                // Otherwise
                else {
                    // Add 2 slime and deal triple dmg
                    printf(
                        "%sSlime %d%s completely surrounds you and grows",
                        RPG_SLIME,
                        i + 1,
                        RPG_RESET
                    );
                    Game->Hero.debuff.slime += 2;
                    Game->Enemy.stats.temp_atk *= 3;
                    Game->Enemy.stats.hp += 5;
                }
                if (i != Game->Enemy.gimmick.multiply) {
                    printf("\n");
                }
            }

            // Otherwise
            else {

                // If The Hero has no slime
                if (Game->Hero.debuff.slime == 0) {
                    printf("A %sSlime%s slimes you", RPG_SLIME, RPG_RESET);
                    Game->Enemy.stats.temp_atk = 0;
                    Game->Hero.debuff.slime = 4;
                }

                // If The Hero has less than 5 slime
                else if (Game->Hero.debuff.slime < 5) {
                    // Add 2 slime and deal normal dmg
                    printf(
                        "A %sSlime%s attempts to engulf you",
                        RPG_SLIME,
                        RPG_RESET
                    );
                    Game->Hero.debuff.slime += 2;
                }

                // If The Hero has less than 10 slime
                else if (Game->Hero.debuff.slime < 10) {
                    // Add 2 slime and deal double dmg
                    printf(
                        "A %sSlime %d%s surrounds you", RPG_SLIME, RPG_RESET
                    );
                    Game->Hero.debuff.slime += 2;
                    Game->Enemy.stats.temp_atk *= 2;
                }

                // Otherwise
                else {
                    // Add 2 slime and deal triple dmg
                    printf(
                        "A %sSlime %d%s completely surrounds you and grows",
                        RPG_SLIME,
                        RPG_RESET
                    );
                    Game->Hero.debuff.slime += 2;
                    Game->Enemy.stats.temp_atk *= 3;
                    Game->Enemy.stats.hp += 5;
                }
            }
        }

        // If Slimes have more hp than they should
        while ((Game->Enemy.gimmick.multiply * 20) < Game->Enemy.stats.hp) {
            // Make a new slime
            Game->Enemy.gimmick.multiply += 1;
            Game->Enemy.stats.max_hp += 20;
            printf("A new %sslime%s spawns!", RPG_SLIME, RPG_RESET);
            // If slimes still have more hp than they should, put it equal to
            // their max hp
            if (Game->Enemy.stats.hp > Game->Enemy.stats.max_hp) {
                Game->Enemy.stats.hp = Game->Enemy.stats.max_hp;
            }
        }
    }

    // Icy Stag
    if (Game->Enemy.stats.enemy_type == 4) {

        // If the Icy Stag has no Cleanse and it has a debuff
        if ((Game->Enemy.debuff.burn || Game->Enemy.debuff.chill ||
             Game->Enemy.debuff.poison || Game->Enemy.debuff.slime) &&
            Game->Enemy.buff.cleanse == 0) {
            printf(
                "The %sIcy Stag%s began to %scleanse%s itself",
                RPG_ICE,
                RPG_RESET,
                RPG_IVORY,
                RPG_RESET
            );
            // The stag gains cleanse
            Game->Enemy.buff.cleanse += 3;
            Game->Enemy.stats.temp_atk = 0;
        }

        // If the Icy Stag is at less than half hp and it has at least 10 mp
        else if (
            (Game->Enemy.stats.hp <= (Game->Enemy.stats.max_hp / 2)) &&
            (Game->Enemy.stats.mp >= 10)
        ) {
            printf(
                "The %sIcy Stag%s grew a %sdefensive shell%s to protect itself",
                RPG_ICE,
                RPG_RESET,
                RPG_ICE,
                RPG_RESET
            );

            // If Hero attacked this turn
            if (Game->Hero.stats.temp_atk > 0) {
                // Deal damage and apply Chill
                printf(
                    "\nYou hit the hard icy shell and took %s5 dmg%s",
                    RPG_DAMAGE,
                    RPG_RESET
                );
                Game->Hero.stats.hp -= 5;
                Game->Hero.debuff.chill += 2;
            }

            // Gain 6 defense and lose 10 mp
            Game->Enemy.stats.temp_def += 6;
            Game->Enemy.stats.mp -= 10;
            Game->Enemy.stats.temp_atk = 0;
        }
        // If The Icy Stag has 15 mp
        else if (Game->Enemy.stats.mp > 15) {
            // Icy Stag casts Blizzard (Chill + Atk)
            printf(
                "The %sIcy Stag%s whipped up a %sblizzard!%s",
                RPG_ICE,
                RPG_RESET,
                RPG_ICE,
                RPG_RESET
            );
            // Apply chill
            Game->Hero.debuff.chill += 3;
            Game->Enemy.stats.temp_atk += Game->Hero.debuff.chill;
            Game->Enemy.stats.mp -= 15;
        }
        // Else
        else {
            // Icy Stag just attacks
            printf(
                "The %sIcy Stag%s attempts to trample you!", RPG_ICE, RPG_RESET
            );
        }
    }

    // Enemy calculations
    // If Enemy didn't do any damage
    if (Game->Enemy.stats.temp_atk <= 0) {
        printf("\n");
    }
    // If Enemy did less damage than the Hero's defense then deal one damage
    else if (Game->Enemy.stats.temp_atk < Game->Hero.stats.temp_def) {
        printf(" for %s1 damage%s\n", RPG_DAMAGE, RPG_RESET);
        Game->Hero.stats.hp = Game->Hero.stats.hp - 1;
    }
    // Otherwise calculate and print damage normally
    // (Enemy attack - Hero defense)
    else {
        printf(
            " for %s%d damage%s\n",
            RPG_DAMAGE,
            (Game->Enemy.stats.temp_atk - Game->Hero.stats.temp_def),
            RPG_RESET
        );
        Game->Hero.stats.hp = Game->Hero.stats.hp - Game->Enemy.stats.temp_atk +
                              Game->Hero.stats.temp_def;
    }

    // Check if it is a bunny if so make bunny pictures
    if (Game->Enemy.stats.enemy_type == 1) {
        // If bunny is in a rage print rage bunny
        if (Game->Enemy.buff.frenzy > 0) {
            assets(2);
        }
        // Otherwise it prints regular bunny
        else {
            assets(1);
        }
    }

    // Check if it is a Fire Wolf if so make wolf pictures
    else if (Game->Enemy.stats.enemy_type == 2) {
        // If Fire Wolf is on fire print Fire Wolf(Ignited)
        if (Game->Enemy.debuff.burn > 0) {
            assets(3);
        }
        // Otherwise it prints Fire Wolf(Unignited)
        else {
            assets(4);
        }
    }

    // Check if it is a Slime if so make slime pictures
    else if (Game->Enemy.stats.enemy_type == 3) {
        // If one slime
        if (Game->Enemy.gimmick.multiply == 1) {
            assets(6);
        }
        // If two slime
        else if (Game->Enemy.gimmick.multiply == 2) {
            assets(7);
        }
        // If more slime
        else {
            assets(8);
        }
    }
    // Check if it is an Icy Stag if so make Icy Stag pictures
    else if (Game->Enemy.stats.enemy_type == 4) {
        // If Enemy has more temp def than actual def
        if (Game->Enemy.stats.temp_def > (Game->Enemy.stats.def + 3)) {
            assets(11);
        }
        // If Hero has chill
        else if (Game->Hero.debuff.chill > 0) {
            assets(10);
        }
        // Else
        else {
            assets(9);
        }
    }
}
