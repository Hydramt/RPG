/**
 * @file spells+items.c
 * @author Gavin O.
 * @brief Contains the spell and item info for the player
 * @version 0.1
 * @date 2026-10-09
 *
 * @copyright Copyright (c) 2026
 *
 */
#include "RPG_Subfunctions.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "RPG_Colors.h"

const char* items(
    /**
     * @brief The item in question you are using
     */
    int item,
    /**
     * @brief Tells if you are calling a description or using an item
     */
    int description,
    /**
     * @brief The Structure to contain the player character
     */
    World* const Game
) {
    // Checks list of spells for names and effects

    // Item Name Hp Potion
    switch (item) {
        case 1:
            if (description == 0) {
                return "Hp Potion";
            } else {
                // Heal 30
                Game->Hero.stats.temp_atk = -30;
            }
            break;
        case 2:
            if (description == 0) {
                return "Mp Potion";
            } else {
                // Restore 30 mp (Have a message)
                Game->Hero.stats.mp = Game->Hero.stats.mp + 30;
                if (Game->Hero.stats.mp > Game->Hero.stats.max_mp) {
                    Game->Hero.stats.mp = Game->Hero.stats.max_mp;
                    printf("The Hero restored their %sMp to Max%s\n", RPG_MANA, RPG_RESET);
                } else {
                    printf("The Hero restored %s30Mp%s\n", RPG_MANA, RPG_RESET);
                }
            }
            break;
        case 3:
            if (description == 0) {
                return "Ice Flask";
            } else {
                // Deal 15 damage
                Game->Hero.stats.temp_atk = 15;

                Game->Enemy.debuff.chill += 5;
            }
            break;
        case 4:
            if (description == 0) {
                return "Cleansing Potion";
            } else {
                // Remove Debuffs and Buffs
                Game->Hero.debuff.burn = 0;
                Game->Hero.debuff.chill = 0;
                Game->Hero.debuff.poison = 0;
                Game->Hero.debuff.slime = 0;
                Game->Hero.buff.frenzy = 0;
                Game->Hero.buff.stone_skin = 0;
                Game->Hero.buff.cleanse += 5;
            }
            break;
        case 5:
            if (description == 0) {
                return "Spell Scroll: Check";
            } else {
                int count = 0;
                for (int i = 0; i < 10; i++) {
                    if (Game->Hero.spell.spell_id[i] == 0) {
                        Game->Hero.spell.spell_id[i] = 1;
                        Game->Hero.spell.spell_lvl[i] = 0;
                        Game->Hero.spell.spell_type[i] = 0;
                        if (i != 10) {
                            Game->Hero.spell.spell_id[i + 1] = 0;
                            i = 10;
                        } else {
                            count++;
                        }
                    }
                }
                if (count == 10) {
                    printf("%sToo many spells%s\n", RPG_DAMAGE, RPG_RESET);
                } else {
                    printf("You Learned %sCheck!%s\n", RPG_SILVER, RPG_RESET);
                }
            }
            break;
        case 6:
            if (description == 0) {
                return "Spell Scroll: Firebolt";
            } else {
                int count = 0;
                for (int i = 0; i < 10; i++) {
                    if (Game->Hero.spell.spell_id[i] == 0) {
                        Game->Hero.spell.spell_id[i] = 2;
                        Game->Hero.spell.spell_lvl[i] = 0;
                        Game->Hero.spell.spell_type[i] = 0;
                        if (i != 10) {
                            Game->Hero.spell.spell_id[i + 1] = 0;
                            i = 10;
                        } else {
                            count++;
                        }
                    }
                }
                if (count == 10) {
                    printf("%sToo many spells%s\n", RPG_DAMAGE, RPG_RESET);
                } else {
                    printf("You Learned %sFirebolt!%s\n", RPG_FIRE, RPG_RESET);
                }
            }
        case 7:
            if (description == 0) {
                return "Spell Scroll: Stone Skin";
            } else {
                int count = 0;
                for (int i = 0; i < 10; i++) {
                    if (Game->Hero.spell.spell_id[i] == 0) {
                        Game->Hero.spell.spell_id[i] = 3;
                        Game->Hero.spell.spell_lvl[i] = 0;
                        Game->Hero.spell.spell_type[i] = 0;
                        if (i != 10) {
                            Game->Hero.spell.spell_id[i + 1] = 0;
                            i = 10;
                        } else {
                            count++;
                        }
                    }
                }
                if (count == 10) {
                    printf("%sToo many spells%s\n", RPG_DAMAGE, RPG_RESET);
                } else {
                    printf("You Learned %sStone Skin!%s\n", RPG_EARTH, RPG_RESET);
                }
            }
            break;
        case 8:
            if (description == 0) {
                return "Spell Scroll: Poison Shot";
            } else {
                int count = 0;
                for (int i = 0; i < 10; i++) {
                    if (Game->Hero.spell.spell_id[i] == 0) {
                        Game->Hero.spell.spell_id[i] = 4;
                        Game->Hero.spell.spell_lvl[i] = 0;
                        Game->Hero.spell.spell_type[i] = 0;
                        if (i != 10) {
                            Game->Hero.spell.spell_id[i + 1] = 0;
                            i = 10;
                        } else {
                            count++;
                        }
                    }
                }
                if (count == 10) {
                    printf("%sToo many spells%s\n", RPG_DAMAGE, RPG_RESET);
                } else {
                    printf("You Learned %sPoison Shot!%s\n", RPG_POISON, RPG_RESET);
                }
            }
            break;
        case 9:
            if (description == 0) {
                return "Spell Scroll: Icy Spray";
            } else {
                int count = 0;
                for (int i = 0; i < 10; i++) {
                    if (Game->Hero.spell.spell_id[i] == 0) {
                        Game->Hero.spell.spell_id[i] = 5;
                        Game->Hero.spell.spell_lvl[i] = 0;
                        Game->Hero.spell.spell_type[i] = 0;
                        if (i != 10) {
                            Game->Hero.spell.spell_id[i + 1] = 0;
                            i = 10;
                        } else {
                            count++;
                        }
                    }
                }
                if (count == 10) {
                    printf("%sToo many spells%s\n", RPG_DAMAGE, RPG_RESET);
                } else {
                    printf("You Learned %sIcy Spray!%s\n", RPG_ICE, RPG_RESET);
                }
            }
            break;
        case 10:
            if (description == 0) {
                return "Spell Scroll: Inner Fire";
            } else {
                int count = 0;
                for (int i = 0; i < 10; i++) {
                    if (Game->Hero.spell.spell_id[i] == 0) {
                        Game->Hero.spell.spell_id[i] = 6;
                        Game->Hero.spell.spell_lvl[i] = 0;
                        Game->Hero.spell.spell_type[i] = 0;
                        if (i != 10) {
                            Game->Hero.spell.spell_id[i + 1] = 0;
                            i = 10;
                        } else {
                            count++;
                        }
                    }
                }
                if (count == 10) {
                    printf("%sToo many spells%s\n", RPG_DAMAGE, RPG_RESET);
                } else {
                    printf("You Learned %sInner Fire!%s\n", RPG_AMBER, RPG_RESET);
                }
            }
            break;
        case 11:
            if (description == 0) {
                return "Spell Scroll: Slime Shot";
            } else {
                int count = 0;
                for (int i = 0; i < 10; i++) {
                    if (Game->Hero.spell.spell_id[i] == 0) {
                        Game->Hero.spell.spell_id[i] = 7;
                        Game->Hero.spell.spell_lvl[i] = 0;
                        Game->Hero.spell.spell_type[i] = 0;
                        if (i != 10) {
                            Game->Hero.spell.spell_id[i + 1] = 0;
                            i = 10;
                        } else {
                            count++;
                        }
                    }
                }
                if (count == 10) {
                    printf("%sToo many spells%s\n", RPG_DAMAGE, RPG_RESET);
                } else {
                    printf("You Learned %sSlime Shot!%s\n", RPG_SLIME, RPG_RESET);
                }
            }
            break;
        case 12:
            if (description == 0) {
                return "Spell Scroll: Magic Missile";
            } else {
                int count = 0;
                for (int i = 0; i < 10; i++) {
                    if (Game->Hero.spell.spell_id[i] == 0) {
                        Game->Hero.spell.spell_id[i] = 8;
                        Game->Hero.spell.spell_lvl[i] = 0;
                        Game->Hero.spell.spell_type[i] = 0;
                        if (i != 10) {
                            Game->Hero.spell.spell_id[i + 1] = 0;
                            i = 10;
                        } else {
                            count++;
                        }
                    }
                }
                if (count == 10) {
                    printf("%sToo many spells%s\n", RPG_DAMAGE, RPG_RESET);
                } else {
                    printf("You Learned %sMagic Missile!%s\n", RPG_MAGIC, RPG_RESET);
                }
            }
            break;
        case 13:
            if (description == 0) {
                return "Spell Scroll: Heal";
            } else {
                int count = 0;
                for (int i = 0; i < 10; i++) {
                    if (Game->Hero.spell.spell_id[i] == 0) {
                        Game->Hero.spell.spell_id[i] = 9;
                        Game->Hero.spell.spell_lvl[i] = 0;
                        Game->Hero.spell.spell_type[i] = 0;
                        if (i != 10) {
                            Game->Hero.spell.spell_id[i + 1] = 0;
                            i = 10;
                        } else {
                            count++;
                        }
                    }
                }
                if (count == 10) {
                    printf("%sToo many spells%s\n", RPG_DAMAGE, RPG_RESET);
                } else {
                    printf("You Learned %sHeal!%s\n", RPG_HEALTH, RPG_RESET);
                }
            }
            break;
    }
}
