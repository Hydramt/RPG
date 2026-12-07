#include "quest.h"
#include "RPG_Colors.h"
#include "RPG_Subfunctions.h"
#include <stdio.h>
#include <string.h>

void initQuest(Quest QuestLog[Max_Quest]) {

    QuestLog[0] = (Quest){
        1,
        "Slay Fire Wolf",
        "Slay the Fire Wolf in the Cave.",
        Quest_Not_Started,
        300
    };

    // Mad Bunny Quest
    QuestLog[1] = (Quest){
        2,
        "Hunt The Mad Bunny",
        "Defeat the Mad Bunny in the forest.",
        Quest_Not_Started,
        150
    };

    // Slime Quest
    QuestLog[2] = (Quest){
        3,
        "Slime On The Rise",
        "Defeat the Slime near the village",
        Quest_Not_Started,
        200
    };
}

// Start a Quest
void acceptQuest(int questId, Quest QuestLog[Max_Quest]) {
    for (int i = 0; i < Max_Quest; i++) {
        if (QuestLog[i].id == questId) {
            if (QuestLog[i].state == Quest_Not_Started) {
                QuestLog[i].state = Quest_Active;
                printf(
                    "\n%s%s[Quest Accepted]%s %s%s%s: %s\n",
                    RPG_BOLD,
                    RPG_GOLD,
                    RPG_RESET,
                    RPG_GOLD,
                    QuestLog[i].title,
                    RPG_RESET,
                    QuestLog[i].description
                );
            } else {
                printf(
                    "\n%sYou have already started or finished this quest!%s\n",
                    RPG_DAMAGE,
                    RPG_RESET
                );
            }
            return;
        }
    }
    printf("\n%sQuest ID not found.%s\n", RPG_DAMAGE, RPG_RESET);
}

// Finish the quest and reciving the reward

void completeQuest(int questId, int* playerGold, Quest QuestLog[Max_Quest]) {
    for (int i = 0; i < Max_Quest; i++) {
        if (QuestLog[i].id == questId) {
            if (QuestLog[i].state == Quest_Active) {
                QuestLog[i].state = Quest_Completed;
                *playerGold += QuestLog[i].GoldReward;
                printf(
                    "\n%s%s[Quest Completed]%s %s%s!%s\n",
                    RPG_BOLD,
                    RPG_HEALTH,
                    RPG_RESET,
                    RPG_GOLD,
                    QuestLog[i].title,
                    RPG_RESET
                );
                printf(
                    "Earned %s%d gold%s. Total gold: %s%d%s\n",
                    RPG_CURRENCY,
                    QuestLog[i].GoldReward,
                    RPG_RESET,
                    RPG_CURRENCY,
                    *playerGold,
                    RPG_RESET
                );
            } else {
                printf(
                    "\n%sYou cannot complete a quest that isn't active.%s\n",
                    RPG_DAMAGE,
                    RPG_RESET
                );
            }
            return;
        }
    }
}
