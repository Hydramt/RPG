#include "RPG_Assets.h"
#include "RPG_Colors.h"
#include "RPG_Subfunctions.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int buffs_debuffs(World* const Game) {

    // If Hero has cleanse
    if (Game->Hero.buff.cleanse > 0) {
        // If the Hero has burn
        if (Game->Hero.debuff.burn > 0) {
            // Reduce it and cleanse by 1
            Game->Hero.debuff.burn--;
            Game->Hero.buff.cleanse--;
            printf(
                "The Hero's %sburn%s %sis reduced%s\n",
                RPG_FIRE,
                RPG_RESET,
                RPG_HEALTH,
                RPG_RESET
            );
        }
        // If the Hero has poison
        if (Game->Hero.debuff.poison > 0) {
            // Reduce it and cleanse by 1
            Game->Hero.debuff.poison--;
            Game->Hero.buff.cleanse--;
            printf(
                "The Hero's %spoison%s %sis reduced%s\n",
                RPG_POISON,
                RPG_RESET,
                RPG_HEALTH,
                RPG_RESET
            );
        }
        // If the Hero has chill
        if (Game->Hero.debuff.chill > 0) {
            // Reduce it and cleanse by 1
            Game->Hero.debuff.chill--;
            Game->Hero.buff.cleanse--;
            printf(
                "The Hero's %schill%s %sis reduced%s\n",
                RPG_ICE,
                RPG_RESET,
                RPG_HEALTH,
                RPG_RESET
            );
        }
        // If the Hero has slime
        if (Game->Hero.debuff.slime > 0) {
            // Reduce it and cleanse by 1
            Game->Hero.debuff.slime--;
            Game->Hero.buff.cleanse--;
            printf(
                "The Hero's %sslime%s %sis reduced%s\n",
                RPG_SLIME,
                RPG_RESET,
                RPG_HEALTH,
                RPG_RESET
            );
        }
        // If the Enemy's cleanse is below 0, set it to 0
        if (Game->Enemy.buff.cleanse < 0) {
            Game->Enemy.buff.cleanse = 0;
        }
    }

    // Hero buffs
    // If Hero has Stone Skin, apply Stone Skin (+3def)
    if (Game->Hero.buff.stone_skin > 0) {
        printf("The Hero's %sskin was tough!%s\n", RPG_EARTH, RPG_RESET);
        Game->Hero.stats.temp_def = Game->Hero.stats.temp_def + 3;
        // Decrease Buff by 1
        Game->Hero.buff.stone_skin--;
    }
    // If Hero has Iron Skin, apply Iron Skin (*2def)
    if (Game->Hero.buff.iron_skin > 0) {
        printf("The Hero's %sskin was tough!%s\n", RPG_SILVER, RPG_RESET);
        Game->Hero.stats.temp_def = Game->Hero.stats.temp_def * 2;
        // Decrease Buff by 1
        Game->Hero.buff.iron_skin--;
    }
    // If Hero has Frenzy, apply Frenzy (x2dmg)
    if (Game->Hero.buff.frenzy > 0) {
        printf("The Hero is in a %sFrenzy!%s\n", RPG_AMBER, RPG_RESET);
        Game->Hero.stats.temp_atk = Game->Hero.stats.temp_atk * 2;
        // Decrease Buff by 1
        Game->Hero.buff.frenzy--;
    }

    // Hero debuffs
    // If Hero has burn
    if (Game->Hero.debuff.burn > 0) {
        // If Hero has any chill
        if (Game->Hero.debuff.chill > 0) {

            // If Hero has more chill than burn
            if (Game->Hero.debuff.chill > Game->Hero.debuff.burn) {
                // Subtract burn from chill
                Game->Hero.debuff.chill -= Game->Hero.debuff.burn;
                Game->Hero.debuff.burn = 0;
            }
            // If Hero has more burn then chill
            else if (Game->Hero.debuff.chill < Game->Hero.debuff.burn) {
                // Subtract chill from burn
                Game->Hero.debuff.burn -= Game->Hero.debuff.chill;
                Game->Hero.debuff.chill = 0;
            }
            // If Hero has the same amount of burn and chill
            else {
                // Set burn and chill to zero
                Game->Hero.debuff.burn = 0;
                Game->Hero.debuff.chill = 0;
            }
        }
        if (Game->Hero.debuff.burn > 0) {
            // Apply burn (-5hp x0.75dmg)
            printf("The Hero was %sburned!%s\n", RPG_FIRE, RPG_RESET);
            Game->Hero.stats.temp_atk = Game->Hero.stats.temp_atk * 0.75;
            Game->Hero.stats.hp = Game->Hero.stats.hp - 5;
            // Decrease Debuff by 1
            Game->Hero.debuff.burn--;
        }
    }
    // If Hero has chill, apply chill (*0.5dmg)
    if (Game->Hero.debuff.chill > 0) {
        printf("The Hero was %schilled%s\n", RPG_ICE, RPG_RESET);
        Game->Hero.stats.temp_atk = Game->Hero.stats.temp_atk * 0.5;
        // Decrease Debuff by 1
        Game->Hero.debuff.chill--;
    }
    // If Hero has poison, apply poison (-10hp)
    if (Game->Hero.debuff.poison > 0) {
        printf("The Hero was %spoisoned!%s\n", RPG_POISON, RPG_RESET);
        Game->Hero.stats.hp = Game->Hero.stats.hp - Game->Hero.debuff.poison;
        // Decrease Debuff by 1
        Game->Hero.debuff.poison--;
    }

    // If Hero has negative mp
    if (Game->Hero.stats.mp < 0) {
        // Eats Hero's hp
        Game->Hero.stats.hp += (Game->Hero.stats.mp * 1.5);
        // Resets mp
        Game->Hero.stats.mp = 0;
        printf("The Hero experienced %smana burn%s.\n", RPG_DAMAGE, RPG_RESET);
    }

    // If Hero has slime, apply slime (-5, -10, -15 mp/hp)
    if (Game->Hero.debuff.slime > 0) {
        // If The Hero is Moderately Slimed
        if (Game->Hero.debuff.slime >= 5) {
            // If The Hero is Heavily Slimed
            if (Game->Hero.debuff.slime >= 10) {
                // Decrease Debuff by 3
                Game->Hero.debuff.slime -= 3;
                // Eat 15 Mana
                Game->Hero.stats.mp -= 15;
                printf(
                    "The Hero was %sHeavily Slimed!%s\n", RPG_SLIME, RPG_RESET
                );
            } else {
                // Decrease Debuff by 2
                Game->Hero.debuff.slime -= 2;
                // Eat 10 Mana
                Game->Hero.stats.mp -= 10;
                printf(
                    "The Hero was %smoderately Slimed!%s\n",
                    RPG_SLIME,
                    RPG_RESET
                );
            }
        } else {
            // Decrease Debuff by 1
            Game->Hero.debuff.slime--;
            // Eat 5 Mana
            Game->Hero.stats.mp -= 5;
            printf(
                "The Hero is coated in a thin layer of %sslime%s.\n",
                RPG_SLIME,
                RPG_RESET
            );
        }
        // If Hero has negative mp
        if (Game->Hero.stats.mp < 0) {
            // Eats Hero's hp
            Game->Hero.stats.hp += Game->Hero.stats.mp;
            // Resets mp
            Game->Hero.stats.mp = 0;
            printf(
                "The %sSlime%s ate through The Hero's %shp%s.\n",
                RPG_SLIME,
                RPG_RESET,
                RPG_HEALTH,
                RPG_RESET
            );
        } else {
            printf(
                "The %sSlime%s ate through The Hero's %smp%s.\n",
                RPG_SLIME,
                RPG_RESET,
                RPG_MANA,
                RPG_RESET
            );
        }
    }

    // If Enemy has cleanse
    if (Game->Enemy.buff.cleanse > 0) {
        // If the Enemy has burn
        if (Game->Enemy.debuff.burn > 0) {
            // Reduce it and cleanse by 1
            Game->Enemy.debuff.burn--;
            Game->Enemy.buff.cleanse--;
            printf(
                "The Enemy's %sburn%s %sis reduced%s\n",
                RPG_FIRE,
                RPG_RESET,
                RPG_HEALTH,
                RPG_RESET
            );
        }
        // If the Enemy has poison
        if (Game->Enemy.debuff.poison > 0) {
            // Reduce it and cleanse by 1
            Game->Enemy.debuff.poison--;
            Game->Enemy.buff.cleanse--;
            printf(
                "The Enemy's %spoison%s %sis reduced%s\n",
                RPG_POISON,
                RPG_RESET,
                RPG_HEALTH,
                RPG_RESET
            );
        }
        // If the Enemy has chill
        if (Game->Enemy.debuff.chill > 0) {
            // Reduce it and cleanse by 1
            Game->Enemy.debuff.chill--;
            Game->Enemy.buff.cleanse--;
            printf(
                "The Enemy's %schill%s %sis reduced%s\n",
                RPG_ICE,
                RPG_RESET,
                RPG_HEALTH,
                RPG_RESET
            );
        }
        // If the Enemy has slime
        if (Game->Enemy.debuff.slime > 0) {
            // Reduce it and cleanse by 1
            Game->Enemy.debuff.slime--;
            Game->Enemy.buff.cleanse--;
            printf(
                "The Enemy's %sslime%s %sis reduced%s\n",
                RPG_SLIME,
                RPG_RESET,
                RPG_HEALTH,
                RPG_RESET
            );
        }
        // If the Enemy's cleanse is below 0, set it to 0
        if (Game->Enemy.buff.cleanse < 0) {
            Game->Enemy.buff.cleanse = 0;
        }
    }

    // Monster buffs
    // if Monster has Stone Skin, apply Stone Skin (+3def)
    if (Game->Enemy.buff.stone_skin > 0) {
        printf("The Monster's %sskin was tough!%s\n", RPG_EARTH, RPG_RESET);
        Game->Enemy.stats.temp_def = Game->Enemy.stats.temp_def + 3;
        // Decrease Buff by 1
        Game->Enemy.buff.stone_skin--;
    }
    // if Monster has Iron Skin, apply Iron Skin (*2def)
    if (Game->Enemy.buff.iron_skin > 0) {
        printf("The Monster's %sskin was tough!%s\n", RPG_SILVER, RPG_RESET);
        Game->Enemy.stats.temp_def = Game->Enemy.stats.temp_def * 2;
        // Decrease Buff by 1
        Game->Enemy.buff.iron_skin--;
    }
    // if Monster has Frenzy, apply Frenzy (x2dmg)
    if (Game->Enemy.buff.frenzy > 0) {
        printf("The Monster is in a %sFrenzy!%s\n", RPG_AMBER, RPG_RESET);
        Game->Enemy.stats.temp_atk = Game->Enemy.stats.temp_atk * 2;
        // Decrease Buff by 1
        Game->Enemy.buff.frenzy--;
    }

    // Monster debuffs
    // Check if Monster has burn
    if (Game->Enemy.debuff.burn > 0) {
        // If Enemy has any chill
        if (Game->Enemy.debuff.chill > 0) {

            // If Enemy has more chill than burn
            if (Game->Enemy.debuff.chill > Game->Enemy.debuff.burn) {
                // Subtract burn from chill
                Game->Enemy.debuff.chill -= Game->Enemy.debuff.burn;
                Game->Enemy.debuff.burn = 0;
            }
            // If Enemy has more burn then chill
            else if (Game->Enemy.debuff.chill < Game->Enemy.debuff.burn) {
                // Subtract chill from burn
                Game->Enemy.debuff.burn -= Game->Enemy.debuff.chill;
                Game->Enemy.debuff.chill = 0;
            }
            // If Enemy has the same amount of burn and chill
            else {
                // Set burn and chill to zero
                Game->Enemy.debuff.burn = 0;
                Game->Enemy.debuff.chill = 0;
            }
        }
        // if Monster has burn absorb (+5 x1.5dmg)
        if (Game->Enemy.gimmick.burn_absorb == 1) {
            printf("Monster %sabsorbed the fire!%s\n", RPG_FIRE, RPG_RESET);
            Game->Enemy.stats.temp_atk = Game->Enemy.stats.temp_atk * 1.5;
            Game->Enemy.stats.hp = Game->Enemy.stats.hp + 5;
            // Decrease Debuff by 1
            Game->Enemy.debuff.burn--;
            if (Game->Enemy.stats.hp > Game->Enemy.stats.max_hp) {
                Game->Enemy.stats.hp = Game->Enemy.stats.max_hp;
            }
        }
        // if Monster has burn, apply burn (-5hp x0.75dmg)
        else {
            printf("Monster was %sburned!%s\n", RPG_FIRE, RPG_RESET);
            Game->Enemy.stats.temp_atk = Game->Enemy.stats.temp_atk * 0.75;
            Game->Enemy.stats.hp = Game->Enemy.stats.hp - 5;
            // Decrease Debuff by 1
            Game->Enemy.debuff.burn--;
        }
    }
    // If Hero has chill, apply chill (*0.5dmg)
    if (Game->Enemy.debuff.chill > 0) {
        printf("The Enemy was %schilled%s\n", RPG_ICE, RPG_RESET);
        Game->Enemy.stats.temp_atk = Game->Enemy.stats.temp_atk * 0.5;
        // Decrease Debuff by 1
        Game->Enemy.debuff.chill--;
    }
    // if Monster has poison, apply poison (hp-poison)
    if (Game->Enemy.debuff.poison > 0) {
        printf("Monster was %spoisoned!%s\n", RPG_POISON, RPG_RESET);
        Game->Enemy.stats.hp = Game->Enemy.stats.hp - Game->Enemy.debuff.poison;
        // Decrease Debuff by 1
        Game->Enemy.debuff.poison--;
    }

    // If Enemy has negative mp
    if (Game->Enemy.stats.mp < 0) {
        // Eats Enemy's hp
        Game->Enemy.stats.hp += (Game->Hero.stats.mp * 1.5);
        // Resets mp
        Game->Enemy.stats.mp = 0;
        printf("The Enemy experienced %smana burn%s.\n", RPG_DAMAGE, RPG_RESET);
    }

    // If Enemy has slime, apply slime (-5, -10, -15 mp/hp)
    if (Game->Enemy.debuff.slime > 0) {
        // If The Enemy is Moderately Slimed
        if (Game->Enemy.debuff.slime >= 5) {
            // If The Enemy is Heavily Slimed
            if (Game->Enemy.debuff.slime >= 10) {
                // Decrease Debuff by 3
                Game->Enemy.debuff.slime -= 3;
                // Eat 15 Mana
                Game->Enemy.stats.mp -= 15;
                printf(
                    "The Enemy was %sHeavily Slimed!%s\n", RPG_SLIME, RPG_RESET
                );
            } else {
                // Decrease Debuff by 2
                Game->Enemy.debuff.slime -= 2;
                // Eat 10 Mana
                Game->Enemy.stats.mp -= 10;
                printf(
                    "The Enemy was %smoderately Slimed!%s\n",
                    RPG_SLIME,
                    RPG_RESET
                );
            }
        } else {
            // Decrease Debuff by 1
            Game->Enemy.debuff.slime--;
            // Eat 5 Mana
            Game->Enemy.stats.mp -= 5;
            printf(
                "The Enemy is coated in a thin layer of %sslime%s.\n",
                RPG_SLIME,
                RPG_RESET
            );
        }
        // If Enemy has negative mp
        if (Game->Enemy.stats.mp < 0) {
            // Eats Enemy's hp
            Game->Enemy.stats.hp += Game->Enemy.stats.mp;
            // Resets mp
            Game->Enemy.stats.mp = 0;
            printf(
                "The %sSlime%s ate through The Enemy's %shp%s.\n",
                RPG_SLIME,
                RPG_RESET,
                RPG_HEALTH,
                RPG_RESET
            );
        } else {
            printf(
                "The %sSlime%s ate through The Enemy's %smp%s.\n",
                RPG_SLIME,
                RPG_RESET,
                RPG_MANA,
                RPG_RESET
            );
        }
    }
}
