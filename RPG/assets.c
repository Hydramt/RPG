/**
 * @file assets.c
 * @author Gavin O.
 * @brief Output for all the frequently used assets
 * @version 0.1
 * @date 2026-10-08
 *
 * @copyright Copyright (c) 2026
 *
 */

#include "RPG_Assets.h"
#include <stdio.h>
#include "RPG_Colors.h"

// Function for when each enemy dies
int death(int type) {
    // If Mad Bunny
    if (type == 1) {
        assets(0);
        printf("%sMad Bunny%s %sdied%s\n", RPG_DAMAGE, RPG_RESET, RPG_GRAY, RPG_RESET);
        printf("=============\n");
    }
    // If Mad Bunny
    else if (type == 2) {
        assets(5);
        printf("%sFire Wolf%s %sdied%s\n", RPG_FIRE, RPG_RESET, RPG_GRAY, RPG_RESET);
        printf("=============\n");
    }
}

// Function for the image assets
int assets(int grab) {

    // Asset storage
    switch (grab) {
        // Bunny series
        // Mad Bunny (Dead)
        case 0:
            printf("%s", RPG_GRAY);
            printf(" o( xwx)\n");
            printf("   \\/\\/\n");
            printf("%s", RPG_RESET);
            break;
        // Mad Bunny (Normal)
        case 1:
            printf("%s", RPG_DAMAGE);
            printf("   /\\/\\\n");
            printf("  (owo )o\n");
            printf("%s", RPG_RESET);
            printf("=============\n");
            break;
        // Mad Bunny (Enraged)
        case 2:
            printf("%s", RPG_AMBER);
            printf("   /\\ v /\\\n");
            printf("  (  owo  )o\n");
            printf("%s", RPG_RESET);
            printf("=============\n");
            break;
        // Flame Wolf (On Fire)
        case 3:
            printf("%s", RPG_FIRE);
            printf("  ___/\\_____***    *\n");
            printf(" / /o      ***+*  *#*\n");
            printf(" \\/\\        *+*+* *+#*\n");
            printf("/\\/        **++#+**+#*\n");
            printf("\\___   _____*+##*+#*\n");
            printf("    | | | | |**###+*\n");
            printf("    <_| <_| <_**+**\n");
            printf("%s", RPG_RESET);
            break;
        // Flame Wolf (Normal)
        case 4:
            printf("%s", RPG_FIRE);
            printf("  ___/\\_______     * \n");
            printf(" / /o         \\__*\\+\\*\n");
            printf(" \\/\\             \\/ /\n");
            printf("/\\/                /\n");
            printf("\\___   _____   ____|\n");
            printf("    | | | | | | | |\n");
            printf("    <_| <_| <_| <_|\n");
            printf("%s", RPG_RESET);
            break;
        case 5:
            printf("%s", RPG_GRAY);
            printf("  ___/\\_______       \n");
            printf(" /  x         \\__ \\#\\\n");
            printf(" \\/\\             \\/ /\n");
            printf("/\\/                /\n");
            printf("\\___   _____   ____|\n");
            printf("    | | | | | | | |\n");
            printf("    <_| <_| <_| <_|\n");
            printf("%s", RPG_RESET);
            break;
        case 6:
            printf("%s", RPG_SLIME);
            printf(" _____\n");
            printf("( o o )\n");
            printf(" -----\n");
            printf("%s", RPG_RESET);
            break;
        case 7:
            printf("%s", RPG_SLIME);
            printf(" _____\n");
            printf("( o o )_____\n");
            printf(" -----( o o ) \n");
            printf("       -----\n");
            printf("%s", RPG_RESET);
            break;
        case 8:
            printf("%s", RPG_SLIME);
            printf("       _____\n");
            printf(" _____(o o  )\n");
            printf("( o o )_____\n");
            printf(" -----( o o ) \n");
            printf("       -----\n");
            printf("%s", RPG_RESET);
            break;
        case 9:
            printf("%s", RPG_ICE);
            printf("\\ |-          |  | /\n");
            printf(" -\\    ______ \\--/-\n");
            printf("   \\__| O  O |__/\n");
            printf("       |    |\n");
            printf("       |____|\n");
            printf("      __|  |______________ \n");
            printf("     |                    |_/\\\n");
            printf("     |                     __/\n");
            printf("     |                    |\n");
            printf("     |  _____   ________  |\n");
            printf("     | |     | |  | |   | |\n");
            printf("     |_|     |_|  |_|   |_|\n");
            printf("     |_|     |_|  |_|   |_|\n");
            printf("%s", RPG_RESET);
            break;
        case 10:
            printf("%s", RPG_ICE);
            printf("\\*|-  *  *  * |  |*/ * *\n");
            printf(" -\\ *  ______ \\--/- * *\n");
            printf(" * \\__| O  O |__/ *    *\n");
            printf("* *  * |    |   *    *  *\n");
            printf(" *  *  |____| *   * *  *\n");
            printf("  *   __|  |______________ \n");
            printf(" *  *|                    |_/\\\n");
            printf("*  * |                     __/\n");
            printf(" * * |                    |\n");
            printf("  *  |  _____   ________  |\n");
            printf("*  * | |  *  | | *| |*  | |\n");
            printf("  *  |_| *** |_|* |_| * |_|\n");
            printf("*****|_|*****|_|**|_|***|_|\n");
            printf("%s", RPG_RESET);
            break;
        case 11:
            printf("%s", RPG_SILVER);
            printf("      ___________________________\n");
            printf("     /      V            V   V   \\\n");
            printf("    /    V       V        V        \\\n");
            printf("    |  \\|-    V     |  | /   V     |\n");
            printf("    |   -\\    ______ \\--/-           \\\n");
            printf("    |  V  \\__| O  O |__/  V           \\\n");
            printf("    |   V     |    |           V      | \n");
            printf("    |     V   |____|     V         V   \\\n");
            printf("    |        __|  |______________      |\n");
            printf("    |    V  |                    |_/\\  |\n");
            printf("    |       |                     __/  |\n");
            printf("    |  V    |                    |     |\n");
            printf("    |       |  _____   ________  |     |\n");
            printf("    |   V   | |     | |  | |   | |  V  |\n");
            printf("    |    V  |_|     |_|  |_|   |_|     |\n");
            printf("    |       |_|     |_|  |_|   |_|     /\n");
            printf("%s", RPG_RESET);
            break;
    }

    return 0;
}
