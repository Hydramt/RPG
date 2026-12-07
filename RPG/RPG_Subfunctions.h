/**
 * @file RPG_Battle_Subfunctions.h
 * @author Gavin O., Malik A.
 * @brief Contains The Damage Calculator and The Enemy AI
 * @version 0.1
 * @date 2026-10-09
 *
 * @copyright Copyright (c) 2026
 *
 */

#ifndef RPG_Subfunctions_H
#define RPG_Subfunctions_H

#define INCORRECT_INPUT /*For when someone inputs something incorrectly*/      \
    do {                                                                       \
        while ((getchar()) != '\n') /*Clear Input buffer*/                     \
            ;                                                                  \
        printf("%sIncorrect input%s\n", RPG_DAMAGE, RPG_RESET);                \
    } while (0)

/**
 * @brief How many turns of what buffs you have
 */
typedef struct buffs {
    /**
     * @brief +3 def
     */
    int stone_skin;
    /**
     * @brief *2 def
     */
    int iron_skin;
    /**
     * @brief *2 dmg
     */
    int frenzy;
    /**
     * @brief Removes Buffs and Debuffs
     */
    int cleanse;
} Buffs;

/**
 * @brief How many turns of what debuffs you have
 */
typedef struct debuffs {
    /**
     * @brief *0.75 atk -5hp (burn cancels out chill)
     */
    int burn;
    /**
     * @brief *0.5 atk (chill cancels out burn)
     */
    int chill;
    /**
     * @brief -poison amount hp
     */
    int poison;
    /**
     * @brief -5, -10, -15 mp/hp
     */
    int slime;
} Debuffs;

/**
 * @brief Stats for a player
 */
typedef struct hero_stats {
    /**
     * @brief How much till you die
     */
    int hp;
    /**
     * @brief The max amount of hp you can have
     */
    int max_hp;
    /**
     * @brief How many spells you can cast
     */
    int mp;
    /**
     * @brief The max amount of mp you can have
     */
    int max_mp;
    /**
     * @brief Your default attack
     */
    int atk;
    /**
     * @brief Your default defense
     */
    int def;
    /**
     * @brief Modifiable attack
     */
    int temp_atk;
    /**
     * @brief Modifiable defense
     */
    int temp_def;
    /**
     * @brief What level the player is
     */
    int lvl;
    /**
     * @brief How much exp the player has
     */
    int exp;
    /**
     * @brief How much gold the player has
     */
    int gold;
} Hero_Stats;

/**
 * @brief Hero Spell storage
 */
typedef struct spells {
    /**
     * @brief Which spell it is
     */
    int spell_id[11];
    /**
     * @brief The level of the spell
     */
    int spell_lvl[10];
    /**
     * @brief The type of the spell
     */
    int spell_type[10];
} Spells;

/**
 * @brief The items the player has in their inventory
 */
typedef struct items {
    /**
     * @brief Which item it is
     */
    int item_id[11];
    /**
     * @brief If the item can stack
     */
    int item_stackable[10];
    /**
     * @brief How many items you have
     */
    int item_amount[10];
} Items;

/**
 * @brief The player character
 */
typedef struct {
    Hero_Stats stats;
    Buffs buff;
    Debuffs debuff;
    Spells spell;
    Items item;
} Player;

/**
 * @brief Stats for a enemy
 */
typedef struct enemy_stats {
    /**
     * @brief How much till you die
     */
    int hp;
    /**
     * @brief The max amount of hp you can have
     */
    int max_hp;
    /**
     * @brief How many spells you can cast
     */
    int mp;
    /**
     * @brief The max amount of mp you can have
     */
    int max_mp;
    /**
     * @brief Your default attack
     */
    int atk;
    /**
     * @brief Your default defense
     */
    int def;
    /**
     * @brief Modifiable attack
     */
    int temp_atk;
    /**
     * @brief Modifiable defense
     */
    int temp_def;
    /**
     * @brief What type of enemy it is
     */
    int enemy_type;
} Enemy_Stats;

/**
 * @brief Gimmicks enemies can have
 */
typedef struct gimmick {
    /**
     * @brief Heal from poison
     */
    int poison_heal;
    /**
     * @brief Heal from burn
     */
    int burn_absorb;
    /**
     * @brief Allows there to be more than one Enemy at a time
     */
    int multiply;
} Gimmick;

/**
 * @brief The Enemy
 */
typedef struct {
    Enemy_Stats stats;
    Buffs buff;
    Debuffs debuff;
    Gimmick gimmick;
} Opponent;

/**
 * @brief The World: Contains the Hero, their Enemies, and any world triggers
 */
typedef struct {
    Opponent Enemy;
    Player Hero;
} World;

/**
 * @brief Apply Buffs and Debuffs. Then Decrease them
 *
 * @param Game holds the world, the enemy and the hero
 * @return Buff and Debuff damage and effects
 */
int buffs_debuffs(World* const Game);

/**
 * @brief How the Enemy makes decisions and attacks
 *
 * @param Game holds the world, the enemy and the hero
 * @return Enemy damage and effects
 */
int enemy_ai(World* const Game);

/**
 * @brief How the Hero deals damage and inflicts effects
 *
 * @param Game holds the world, the enemy and the hero
 * @return Hero damage and effects
 */
int damage_calculator(World* const Game);

/**
 * @brief Calling spells for when the Hero casts them
 *
 * @param spell ID For which specific spell is called
 * @param description 0 if you want the name 1 if you want to use in a battle
 * @param Game holds the world, the enemy and the hero
 * @return Name of Spell or Casting of spell
 */
const char* spells(int spell, int description, World* const Game);

/**
 * @brief
 *
 * @param item ID For which specific item is called
 * @param description 0 if you want the name 1 if you want to use in a battle
 * @param Game holds the world, the enemy and the hero
 * @return Name of Item or Using of item
 */
const char* items(int item, int description, World* const Game);

/**
 * @brief Set Monster Stats to new Monster Stats
 *
 * @param Game holds the world, the enemy and the hero
 * @param grab Which enemy it sets to
 * @return New Monster Stats
 */
void monster(World* const Game, int grab);

/**
 * @brief how much exp the Hero needs to reach the next level
 *
 * @param lvl The hero's current level
 * @return exp needed for the next level
 */
int exp_needed(int lvl);

/**
 * @brief how much exp a monster gives when it dies
 *
 * @param Game holds the world, the enemy and the hero
 * @return exp the monster is worth
 */
int exp_reward(World* const Game);

/**
 * @brief Gives the Hero exp for killing a monster and levels them up the max
 * level is 25
 *
 * @param Game holds the world, the enemy and the hero
 * @return 1 if the Hero leveled up, 0 if not
 */
int level_up(World* const Game);

/**
 * @brief Makes the save menu for the player
 *
 * @param Game holds the world, the enemy and the hero
 * @return print of save menu and options to save and load
 */
int save_menu(World* const Game, int saving);

/**
 * @brief How much a spells damage is multiplied by its skill tree level
 *
 * @param spell_id Which spell it is
 * @return 1, 2, or 4
 */
int skill_mult(int spell_id);

/**
 * @brief Sets every spell back to level 1
 */
void reset_skills(void);

/**
 * @brief Lets the Hero upgrade their spells with gold
 *
 * @param Game holds the world, the enemy and the hero
 */
int skill_tree(World* const Game);

#endif
