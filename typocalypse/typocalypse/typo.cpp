#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>
#include <math.h>
#include <string.h>
#include <windows.h>
#include <stdbool.h>

void wait(double time) {
    Sleep(time * 1000);
}

void clear()
{
    int character;
    while ((character = getchar()) != '\n' && character != EOF) {}
}

void loadData(int* level, int* experience, int* plrlvl, int* elo, char* rank, char* name, int* prestige, double* pb, int* trialpb, double* rankedpb, int* winstreak, int* winstreakranked, int* highestwinstreak, int* highestwinstreakranked, int* rankTier) {
    FILE* file = fopen("database.txt", "r");
    if (!file) {
        printf("Missing database.txt file!\n");
        return;
    }

    fscanf(file, "GAME_LEVEL:%d\n", level);
    fscanf(file, "PLR_EXP:%d\n", experience);
    fscanf(file, "PLR_LVL:%d\n", plrlvl);
    fscanf(file, "PLR_RANK:%49s\n", rank);
    fscanf(file, "PLR_RANK_ELO:%d\n", elo);
    fscanf(file, "PLR_USERNAME:%s\n", name);
    fscanf(file, "PRESTIGE:%d\n", prestige);
    fscanf(file, "PB:%lf\n", pb);
    fscanf(file, "TRIAL_PB:%d\n", trialpb);
    fscanf(file, "RANKED_PB:%lf\n", rankedpb);
    fscanf(file, "WINSTREAK_FP:%d\n", winstreak);
    fscanf(file, "WINSTREAK_RANKED:%d\n", winstreakranked);
    fscanf(file, "HIGHEST_WINSTREAK_FP:%d\n", winstreak);
    fscanf(file, "HIGHEST_WINSTREAK_RANKED:%d\n", winstreakranked);
    fscanf(file, "RANK_TIER:%d\n", rankTier);

    fclose(file);
}

void loadSettings(double* delay, int* wordAmount) {
    FILE* file = fopen("settings.txt", "r");
    if (!file) {
        printf("Missing settings.txt file!\n");
        return;
    }

    fscanf(file, "CUSTOM_DELAY:%lf\n", delay);
    fscanf(file, "WORD_AMOUNT:%d\n", wordAmount);

    fclose(file);
}

void saveData(int* level, int* experience, int* plrlvl, int* elo, char* rank, char* name, int* prestige, double* pb, int* trialpb, double* rankedpb, int* winstreak, int* winstreakranked, int* highestwinstreak, int* highestwinstreakranked, int* rankTier) {
    FILE* file = fopen("database.txt", "w");
    if (!file) {
        printf("Missing database.txt file!\n");
        return;
    }

    fprintf(file, "GAME_LEVEL:%d\n", *level);
    fprintf(file, "PLR_EXP:%d\n", *experience);
    fprintf(file, "PLR_LVL:%d\n", *plrlvl);
    fprintf(file, "PLR_RANK:%49s\n", rank);
    fprintf(file, "PLR_RANK_ELO:%d\n", *elo);
    fprintf(file, "PLR_USERNAME:%s\n", name);
    fprintf(file, "PRESTIGE:%d\n", *prestige);
    fprintf(file, "PB:%lf\n", *pb);
    fprintf(file, "TRIAL_PB:%d\n", *trialpb);
    fprintf(file, "RANKED_PB:%lf\n", *rankedpb);
    fprintf(file, "WINSTREAK_FP:%d\n", *winstreak);
    fprintf(file, "WINSTREAK_RANKED:%d\n", *winstreakranked);
    fprintf(file, "PEAK_WINSTREAK_FP:%d\n", *highestwinstreak);
    fprintf(file, "PEAK_WINSTREAK_RANKED:%d\n", *highestwinstreakranked);
    fprintf(file, "RANK_TIER:%d\n", rankTier);

    fclose(file);
}

void saveSettings(double* delay, int* wordAmount) {
    FILE* file = fopen("settings.txt", "w");
    if (!file) {
        printf("Missing settings.txt file!\n");
        return;
    }

    fprintf(file, "CUSTOM_DELAY:%lf\n", *delay);
    fprintf(file, "WORD_AMOUNT:%d\n", *wordAmount);

    fclose(file);
}

void prestigeData(int* level, int* experience, int* plrlvl, int* elo, char* rank, char* name, int* prestige, double* pb, int* trialpb, double* rankedpb, int* winstreak, int* winstreakranked, int* highestwinstreak, int* highestwinstreakranked, int* rankTier) {
    FILE* file = fopen("database.txt", "w");
    if (!file) {
        printf("Missing database.txt file!\n");
        return;
    }

    fprintf(file, "GAME_LEVEL:%d\n", *level);
    fprintf(file, "PLR_EXP:%d\n", *experience);
    fprintf(file, "PLR_LVL:%d\n", *plrlvl);
    fprintf(file, "PLR_RANK:%49s\n", rank);
    fprintf(file, "PLR_RANK_ELO:%d\n", *elo);
    fprintf(file, "PLR_USERNAME:%s\n", name);
    fprintf(file, "PRESTIGE:%d\n", *prestige);
    fprintf(file, "PB:%lf\n", *pb);
    fprintf(file, "TRIAL_PB:%d\n", *trialpb);
    fprintf(file, "RANKED_PB:%lf\n", *rankedpb);
    fprintf(file, "WINSTREAK_FP:%d\n", *winstreak);
    fprintf(file, "WINSTREAK_RANKED:%d\n", *winstreakranked);
    fprintf(file, "PEAK_WINSTREAK_FP:%d\n", *highestwinstreak);
    fprintf(file, "PEAK_WINSTREAK_RANKED:%d\n", *highestwinstreakranked);
    fprintf(file, "RANK_TIER:%d\n", rankTier);

    fclose(file);
}


void getPlayerName(char* name, char* origName) {
    while (true) {
        printf("Please set a new username (3-16 characters): ");

        if (fgets(name, 17, stdin) == NULL) {
            printf("Input error. Try again.\n");
            continue;
        }

        int length = strlen(name);

        if (length > 0 && name[length - 1] == '\n') {
            name[length - 1] = '\0';
            length--;
        }

        if (length < 3) {
            printf("Username too short. Please enter at least 3 characters.\n");
        }
        else if (length > 16) {
            printf("Username too long. Please enter at most 16 characters.\n");
        }
        else if (strcmp(name, "Player") == 0) {
            printf("Username is unavailable. Please try again.\n");
        }
        else if (strcmp(name, origName) == 0) {
            printf("Please set a different username from the one you currently have.\n");
        }
        else {
            printf("Username successfully set!\n\n");
            break;
        }
    }
}

void checkElo(int* elo, int* rankInt, int* rankTier, const char* rankedLadder[], int maxRank)
{
    while (*elo >= 100 && *rankInt < maxRank)
    {
        *elo -= 100;
        if (*rankTier == 3) {
            *rankTier = 1;
            ++(*rankInt);
        }
        else {
            ++(*rankTier);
        }
        printf("\nRanked up! You are now %s %d!\n", rankedLadder[*rankInt], *rankTier);
    }
}

void checkLvl(int* lvl, int* experience)
{
    while (*experience >= (*lvl * 1000))
    {
        ++(*lvl);
        int remainder = (*lvl * 1000) - *experience;
        *experience = 0 + remainder;
        printf("\nLeveled up! You are now level %d!\n", *lvl);
    }
}


int main()
{

    const char* rankedLadder[] = { "Bronze", "Silver", "Gold", "Diamond", "Platinum", "Mythic", "Legendary", "Grandmaster" };
    int maxRank = sizeof(rankedLadder) / sizeof(rankedLadder[0]) - 1;
    bool newUser = false;
    double customDelay = 0, pb = 0, rankedpb = 0;
    int level = 0, experience = 0, playerLevel = 0, elo = 0, prestige = 0, wordAmount = 25, rankTier = 1, rankInt = 0, trialpb = 0, winstreak = 0, winstreakrank = 0, peakwinstreak = 0, peakwinstreakrank = 0;
    int userChoiceInt = 0;
    char rank[50] = "";
    char name[50] = "";
    char userChoice[50] = "";
    bool prestigable = false;
    bool customDelayTime = false;
    char unrank[50] = "Bronze";
    size_t len;  

    char originalName[50];
    strcpy(originalName, name);

    loadData(&level, &experience, &playerLevel, &elo, rank, name, &prestige, &pb, &trialpb, &rankedpb, &winstreak, &winstreakrank, &peakwinstreak, &peakwinstreakrank, &rankTier);
    loadSettings(&customDelay, &wordAmount);

    if (strcmp(name, "Player") == 0) {
        getPlayerName(name, originalName);
        newUser = true;
    }

    if (playerLevel >= 5) {
        prestigable = true;
    }

    puts("\nooooooooooooo                                                      oooo                                           ");
    puts("8'   888   `8                                                      `888                                           ");
    puts("     888      oooo    ooo oo.ooooo.   .ooooo.   .ooooo.   .oooo.    888  oooo    ooo oo.ooooo.   .oooo.o  .ooooo. ");
    puts("     888       `88.  .8'   888' `88b d88' `88b d88' `\"Y8 `P  )88b   888   `88.  .8'   888' `88b d88(  \"8 d88' `88b");
    puts("     888        `88..8'    888   888 888   888 888        .oP\"888   888    `88..8'    888   888 `\"Y88b.  888ooo888");
    puts("     888         `888'     888   888 888   888 888   .o8 d8(  888   888     `888'     888   888 o.  )88b 888    .o");
    puts("    o888o         .8'      888bod8P' `Y8bod8P' `Y8bod8P' `Y888\"\"8o o888o     .8'      888bod8P' 8\"\"888P' `Y8bod8P'");
    puts("              .o..P'       888                                           .o..P'       888                         ");
    puts("              `Y8P'       o888o                                          `Y8P'       o888o                        ");
    puts("oooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooo\n");

    if (newUser) {
        printf("Welcome to Typocalypse, %s!\n", name);
    }
    else {
        printf("Welcome back to Typocalypse, %s!\n", name);
    }

    while (true) {

        wait(customDelay);
        printf("PLAY - Hop into action!\n");
        wait(customDelay);
        printf("CAREER - Check your stats!\n");
        wait(customDelay);
        printf("SETTINGS - User settings!\n");
        wait(customDelay);
        printf("QUIT - Quit the game :(\n");
        wait(customDelay);
        printf("Your command: ");

        if (fgets(userChoice, sizeof(userChoice), stdin) == NULL) {
            clear();
            printf("\nInput error. Try again.");
        }

        else {
            len = strlen(userChoice);
            if (len > 0 && userChoice[len - 1] == '\n') {
                userChoice[len - 1] = '\0';
                len--;
            }

            if (strcmp(userChoice, "QUIT") == 0) {
                printf("\nQuitting the game. Goodbye!");
                break;
            }
            else if (strcmp(userChoice, "SETTINGS") == 0) {
                printf("\n1. CUSTOM DELAY: %lf sec", customDelay);
                wait(customDelay);
                printf("\n2. WORD AMOUNT: %d", wordAmount);
                wait(customDelay);
                printf("\n3. CHANGE USERNAME");
                wait(customDelay);
                printf("\nType the number assigned to the setting to modify it: ");
                scanf("%d", &userChoiceInt);

                if (userChoiceInt == 1) {
                    printf("Enter duration in seconds: ");
                    scanf("%lf", &customDelay);
                    saveSettings(&customDelay, &wordAmount);
                    printf("\nSuccessfully changed delay to %lf seconds! Exiting back to menu. \n\n", customDelay);
                    clear();
                    continue;
                }
                else if (userChoiceInt == 2) {
                    printf("Enter amount as a whole number from 1-100: ");
                    scanf("%d", &wordAmount);

                    if (wordAmount >= 1 && wordAmount <= 100) {
                        saveSettings(&customDelay, &wordAmount);
                        printf("\nSuccessfully changed amount to %d words! Exiting back to menu. \n\n", wordAmount);
                        clear();
                        continue;
                    }
                    else {
                        puts("Invalid answer! Exiting back to menu!");
                        break;
                    }
                }
                else if (userChoiceInt == 3) {
                    clear();
                    getPlayerName(name, originalName);
                    saveData(&level, &experience, &playerLevel, &elo, rank, name, &prestige, &pb, &trialpb, &rankedpb, &winstreak, &winstreakrank, &peakwinstreak, &peakwinstreakrank, &rankTier);
                    continue;
                }
            }


             else if (strcmp(userChoice, "CAREER") == 0) {
                    printf("\nLEVEL: %d | %d/%dEXP\n", playerLevel, experience, (playerLevel * 1000));
                    printf("RANK: %s %d | %d/100ELO\n", rankedLadder[rankInt], rankTier, elo);
                    printf("PRESTIGE: %d\n", prestige);
                    printf("FREEPLAY PERSONAL BEST: %.2lf sec\n", pb / 1000.0);
                    printf("RANKED PERSONAL BEST: %.2lf sec\n", rankedpb / 1000.0);
                    printf("TRIAL PERSONAL BEST: %d words\n", trialpb);
                    printf("FREEPLAY WINSTREAK: %d wins\n", winstreak);
                    printf("RANKED WINSTREAK: %d wins\n", winstreakrank);
                    printf("FREEPLAY HIGHEST WINSTREAK: %d wins\n", peakwinstreak);
                    printf("RANKED HIGHEST WINSTREAK: %d wins\n", peakwinstreakrank);
                    wait(customDelay);
                    printf("\nType PRESTIGE to reset stats to default.\nType EXIT to exit back to menu.\nYour command: ");

                    if (fgets(userChoice, sizeof(userChoice), stdin) == NULL) {
                        printf("Input error. Exiting back to menu!\n\n");
                        clear();
                        continue;
                    }
                    len = strlen(userChoice);
                    if (len > 0 && userChoice[len - 1] == '\n') {
                        userChoice[len - 1] = '\0';
                    }
                    if (strcmp(userChoice, "EXIT") == 0) {
                        puts("Exiting back to menu!\n\n");
                        continue;
                    }
                    if (strcmp(userChoice, "PRESTIGE") == 0) {
                        printf("Are you sure? Type PRESTIGE again to confirm: ");
                        if (fgets(userChoice, sizeof(userChoice), stdin) == NULL) {
                            printf("Input error. Exiting back to menu!\n\n");
                            clear();
                            continue;
                        }
                        len = strlen(userChoice);
                        if (len > 0 && userChoice[len - 1] == '\n') {
                            userChoice[len - 1] = '\0';
                        }

                        if (strcmp(userChoice, "PRESTIGE") == 0) {
                            if (prestigable) {
                                prestige++;
                                level = 0;
                                experience = 0;
                                playerLevel = 0;
                                elo = 0;
                                strcpy(rank, unrank);
                                trialpb = 0;
                                rankedpb = 0.000000;
                                pb = 0.000000;
                                winstreak = 0;
                                winstreakrank = 0;
                                peakwinstreak = 0;
                                peakwinstreakrank = 0;
                                rankTier = 1;

                                prestigeData(&level, &experience, &playerLevel, &elo, rank, name, &prestige, &pb, &trialpb, &rankedpb, &winstreak, &winstreakrank, &peakwinstreak, &peakwinstreakrank, &rankTier);
                                printf("Successfully prestiged. Exiting back to menu!\n\n");
                                continue;
                            }
                            else {
                                printf("You must at least be level 5 to prestige! Exiting back to menu!\n\n");
                                continue;
                            }
                        }
                        else {
                            printf("Invalid response, cancelling prestige and exiting back to menu.\n\n");
                            saveData(&level, &experience, &playerLevel, &elo, rank, name, &prestige, &pb, &trialpb, &rankedpb, &winstreak, &winstreakrank, &peakwinstreak, &peakwinstreakrank, &rankTier);
                            continue;
                        }
                    }
                }

                else if (strcmp(userChoice, "PLAY") == 0) {
                    printf("\nFREEPLAY - Play based on pre-existing categories with a set word amount!\n");
                    wait(customDelay);
                    printf("TRIAL - Infinitely play until you make a mistake!\n");
                    wait(customDelay);
                    printf("RANKED - Climb up the rank ladder and prove you are the best!\n");
                    wait(customDelay);
                    printf("Your command: ");

                    if (fgets(userChoice, sizeof(userChoice), stdin) == NULL) {
                        printf("Input error, try again.\n\n");
                        clear();
                        continue;
                    }

                    else {
                        len = strlen(userChoice);
                        if (len > 0 && userChoice[len - 1] == '\n') {
                            userChoice[len - 1] = '\0';
                        }

                        if (strcmp(userChoice, "FREEPLAY") == 0) {
                            puts("\n\noooooooooooo                                         oooo                       ");
                            puts("`888'     `8                                         `888                       ");
                            puts(" 888         oooo d8b  .ooooo.   .ooooo.  oo.ooooo.   888   .oooo.   oooo    ooo");
                            puts(" 888oooo8    `888\"\"8P d88' `88b d88' `88b  888' `88b  888  `P  )88b   `88.  .8' ");
                            puts(" 888    \"     888     888ooo888 888ooo888  888   888  888   .oP\"888    `88..8'  ");
                            puts(" 888          888     888    .o 888    .o  888   888  888  d8(  888     `888'   ");
                            puts("o888o        d888b    `Y8bod8P' `Y8bod8P'  888bod8P' o888o `Y888\"\"8o     .8'    ");
                            puts("                                           888                       .o..P'     ");
                            puts("                                          o888o                      `Y8P'       \n");
                            printf("ANIMALS\nMATHEMATICS\nHOLIDAY\nGAMING\nPROGRAMMING\nGENERAL\nBRAINROT\nFOOD\nCHEMISTRY\n");
                            printf("Select your category and play: ");

                            if (fgets(userChoice, sizeof(userChoice), stdin) == NULL) {
                                printf("Input error, try again.\n");
                                clear();
                                continue;
                            }
                            len = strlen(userChoice);
                            if (len > 0 && userChoice[len - 1] == '\n') {
                                userChoice[len - 1] = '\0';
                            }

                            char filename[64] = "";
                            char categoryName[64] = "";

                            if (strcmp(userChoice, "ANIMALS") == 0) {
                                strcpy(filename, "animals_fp.txt");
                                strcpy(categoryName, "Animals");
                            }
                            else if (strcmp(userChoice, "MATHEMATICS") == 0) {
                                strcpy(filename, "mathematics_fp.txt");
                                strcpy(categoryName, "Math");
                            }
                            else if (strcmp(userChoice, "HOLIDAY") == 0) {
                                strcpy(filename, "holiday_fp.txt");
                                strcpy(categoryName, "Holiday");
                            }
                            else if (strcmp(userChoice, "GAMING") == 0) {
                                strcpy(filename, "gaming_fp.txt");
                                strcpy(categoryName, "Gaming");
                            }
                            else if (strcmp(userChoice, "PROGRAMMING") == 0) {
                                strcpy(filename, "programming_fp.txt");
                                strcpy(categoryName, "Programming");
                            }
                            else if (strcmp(userChoice, "GENERAL") == 0) {
                                strcpy(filename, "general_fp.txt");
                                strcpy(categoryName, "General");
                            }
                            else if (strcmp(userChoice, "BRAINROT") == 0) {
                                strcpy(filename, "brainrot_fp.txt");
                                strcpy(categoryName, "Brainrot");
                            }
                            else if (strcmp(userChoice, "FOOD") == 0) {
                                strcpy(filename, "richard_fp.txt");
                                strcpy(categoryName, "Food");
                            }
                            else if (strcmp(userChoice, "CHEMISTRY") == 0) {
                                strcpy(filename, "walter_white.txt");
                                strcpy(categoryName, "Chemistry");
                            }
                            else {
                                printf("Category not found! Exiting back to menu!\n\n");
                                clear();
                                continue;
                            }

                            FILE* file = fopen(filename, "r");
                            if (!file) {
                                printf("Missing %s file! Exiting back to menu!\n\n", filename);
                                continue;
                            }


                            len = strlen(userChoice);
                            if (len > 0 && userChoice[len - 1] == '\n') {
                                userChoice[len - 1] = '\0';
                            }

                            char words[250][50];
                            bool used[250] = { false };
                            int wordCount = 0;
                            char input[50];
                            int mistakes = 0;

                            while (wordCount < 250 && fgets(words[wordCount], sizeof(words[wordCount]), file)) {
                                size_t len = strlen(words[wordCount]);
                                if (len > 0 && words[wordCount][len - 1] == '\n') {
                                    words[wordCount][len - 1] = '\0';
                                }
                                wordCount++;
                            }

                            fclose(file);

                            srand((unsigned int)time(NULL));

                            int usedCount = 0;
                            int averageTime = 0;

                            printf("CATEGORY: %s\n", categoryName);
                            wait(customDelay);
                            printf("WORD AMOUNT (modifiable in settings): %d\n", wordAmount);
                            wait(customDelay);
                            DWORD start = GetTickCount();

                            while (usedCount < wordAmount) {

                                int index;
                                do {
                                    wait(0.1);
                                    index = rand() % wordCount;
                                } while (used[index]);
                                wait(0.1);
                                printf("\n%s\n", words[index]);

                                scanf("%49s", input);
                                clear();
                                used[index] = true;
                                usedCount++;
                                wait(0.1);

                                if (strcmp(input, words[index]) != 0) {
                                    mistakes++;
                                }
                            }

                            DWORD end = GetTickCount();
                            DWORD elapsed = end - start;
                            DWORD avgTime = elapsed / wordAmount;

                            puts("\n\n  .oooooo.                                   oooo                        o8o                       ");
                            puts(" d8P'  `Y8b                                  `888                        `'                        ");
                            puts("888           .ooooo.  ooo. .oo.    .ooooo.   888  oooo  oooo   .oooo.o oooo   .ooooo.  ooo. .oo.  ");
                            puts("888          d88' `88b `888P\"Y88b  d88' `\"Y8  888  `888  `888  d88(  \"8 `888  d88' `88b `888P\"Y88b ");
                            puts("888          888   888  888   888  888        888   888   888  `\"Y88b.   888  888   888  888   888 ");
                            puts("`88b    ooo  888   888  888   888  888   .o8  888   888   888  o.  )88b  888  888   888  888   888 ");
                            puts(" `Y8bood8P'  `Y8bod8P' o888o o888o `Y8bod8P' o888o  `V88V\"V8P' 8\"\"888P' o888o `Y8bod8P' o888o o888o\n\n");

                            printf("Game concluded, here are your stats:\n");
                            printf("\nTotal mistakes: %d\n", mistakes);
                            printf("Elapsed time: %.2f seconds", elapsed / 1000.0);

                            if (elapsed != pb && elapsed < pb && mistakes == 0)
                            {
                                printf(" (NEW PERSONAL BEST!)\n");
                                pb = elapsed;
                                saveData(&level, &experience, &playerLevel, &elo, rank, name, &prestige, &pb, &trialpb, &rankedpb, &winstreak, &winstreakrank, &peakwinstreak, &peakwinstreakrank, &rankTier);
                                printf("Current personal best: %.2f seconds", pb / 1000.0);
                            } else {
                                printf("\nCurrent personal best: %.2f seconds", pb / 1000.0);
                            }

                            double evaluation = 100.0 * (wordAmount - mistakes) / wordAmount;
                            printf("\nAccuracy: %.2f%%", evaluation);
                            printf("\nAverage time for 1 word: %.2f seconds\n", avgTime / 1000.0);

                            int eloGained = (wordAmount - mistakes);
                            double requirement = 0.7 * wordAmount;
                            int eloLost = (eloGained * mistakes) / 2;
                            winstreak++;

                            if (eloGained >= requirement) {
                                printf("\nGame status: WIN");
                                printf("\nTheoretical ELO gain: %d", eloGained);
                                experience += (eloGained * 10);
                                if (winstreak > 0) {
                                    float boost = (winstreak / 10.0) + 1.0;
                                    experience += (eloGained * 10) * boost;
                                    printf("\nEXP gained: %d + %.1fx winstreak boost!", (eloGained * 10) * boost, boost);
                                }
                                else {
                                    printf("\nEXP gained: %d", eloGained * 10);
                                }                                
                                
                                printf("\nCurrent Freeplay winstreak: %d", winstreak);
                                if (peakwinstreak < winstreak) {
                                    peakwinstreak = winstreak;
                                }

                                printf("\nHighest Freeplay winstreak: %d", peakwinstreak);
                                checkLvl(&playerLevel, &experience);
                            }
                            else {
                                printf("\nGame status: LOSS");
                                printf("\nTheoretical ELO lost: %d", eloLost);
                                winstreak = 0;
                                printf("\nCurrent Freeplay winstreak: %d", winstreak);
                                printf("\nHighest Freeplay winstreak: %d", peakwinstreak);
                            }

                            puts("\nExiting back to menu!\n\n");
                            continue;
                        }
                        else if (strcmp(userChoice, "TRIAL") == 0) {
                            puts("\n\nooooooooooooo           o8o            oooo ");
                            puts("8'   888   `8           `\"'            `888 ");
                            puts("     888      oooo d8b oooo   .oooo.    888 ");
                            puts("     888      `888\"\"8P `888  `P  )88b   888 ");
                            puts("     888       888      888   .oP\"888   888 ");
                            puts("     888       888      888  d8(  888   888 ");
                            puts("    o888o     d888b    o888o `Y888\"\"8o o888o\n\n");

                            FILE* file = fopen("trial.txt", "r");
                            if (!file) {
                                printf("Missing trial.txt file. Exiting back to menu!");
                                continue;
                            }


                            len = strlen(userChoice);
                            if (len > 0 && userChoice[len - 1] == '\n') {
                                userChoice[len - 1] = '\0';
                            }

                            char words[250][50];
                            bool used[250] = { false };
                            int wordCount = 0;
                            char input[50];
                            int mistakes = 0;

                            while (wordCount < 250 && fgets(words[wordCount], sizeof(words[wordCount]), file)) {
                                len = strlen(words[wordCount]);
                                if (len > 0 && words[wordCount][len - 1] == '\n') {
                                    words[wordCount][len - 1] = '\0';
                                }
                                wordCount++;
                            }

                            fclose(file);

                            srand((unsigned int)time(NULL));

                            int usedCount = 0;
                            int averageTime = 0;

                            printf("CATEGORY: General\n");
                            wait(customDelay);

                            while (true) {

                                int index;
                                do {
                                    wait(0.1);
                                    index = rand() % wordCount;
                                } while (used[index]);
                                wait(0.1);
                                printf("\n%s\n", words[index]);

                                scanf("%49s", input);
                                clear();
                                used[index] = true;
                                usedCount++;
                                wait(0.1);

                                if (strcmp(input, words[index]) != 0) {

                                    puts("\n\n  .oooooo.                                   oooo                        o8o                       ");
                                    puts(" d8P'  `Y8b                                  `888                        `'                        ");
                                    puts("888           .ooooo.  ooo. .oo.    .ooooo.   888  oooo  oooo   .oooo.o oooo   .ooooo.  ooo. .oo.  ");
                                    puts("888          d88' `88b `888P\"Y88b  d88' `\"Y8  888  `888  `888  d88(  \"8 `888  d88' `88b `888P\"Y88b ");
                                    puts("888          888   888  888   888  888        888   888   888  `\"Y88b.   888  888   888  888   888 ");
                                    puts("`88b    ooo  888   888  888   888  888   .o8  888   888   888  o.  )88b  888  888   888  888   888 ");
                                    puts(" `Y8bood8P'  `Y8bod8P' o888o o888o `Y8bod8P' o888o  `V88V\"V8P' 8\"\"888P' o888o `Y8bod8P' o888o o888o\n\n");

                                    printf("Game concluded, here are your stats:\n");
                                    printf("\nTotal words: %d", usedCount);

                                    if (usedCount > trialpb)
                                    {
                                        printf(" (NEW PERSONAL BEST!)\n");
                                        trialpb = usedCount;
                                        saveData(&level, &experience, &playerLevel, &elo, rank, name, &prestige, &pb, &trialpb, &rankedpb, &winstreak, &winstreakrank, &peakwinstreak, &peakwinstreakrank, &rankTier);
                                        printf("Current personal best: %d words", trialpb);
                                    }
                                    else {
                                        printf("\nCurrent personal best: %d words", trialpb);
                                    }

                                    experience += (usedCount * 10);
                                    printf("\nEXP gained: %d", usedCount * 10);
                                    checkLvl(&playerLevel, &experience);

                                    saveData(&level, &experience, &playerLevel, &elo, rank, name, &prestige, &pb, &trialpb, &rankedpb, &winstreak, &winstreakrank, &peakwinstreak, &peakwinstreakrank, &rankTier);
                                    puts("\nExiting back to menu!\n\n");
                                    break;
                                }
                            }
                            continue;
                        }
                        else if (strcmp(userChoice, "RANKED") == 0) {

                            puts("\n\nooooooooo.                         oooo                        .o8 ");
                            puts("`888   `Y88.                       `888                       \"888 ");
                            puts(" 888   .d88'  .oooo.   ooo. .oo.    888  oooo   .ooooo.   .oooo888 ");
                            puts(" 888ooo88P'  `P  )88b  `888P\"Y88b   888 .8P'   d88' `88b d88' `888 ");
                            puts(" 888`88b.     .oP\"888   888   888   888888.    888ooo888 888   888 ");
                            puts(" 888  `88b.  d8(  888   888   888   888 `88b.  888    .o 888   888 ");
                            puts("o888o  o888o `Y888\"\"8o o888o o888o o888o o888o `Y8bod8P' `Y8bod88P\n\n");

                            FILE* file = fopen("ranked.txt", "r");
                            if (!file) {
                                printf("Missing ranked.txt file. Exiting back to menu!");
                                continue;
                            }


                            len = strlen(userChoice);
                            if (len > 0 && userChoice[len - 1] == '\n') {
                                userChoice[len - 1] = '\0';
                            }

                            char words[250][50];
                            bool used[250] = { false };
                            int wordCount = 0;
                            char input[50];
                            int mistakes = 0;

                            while (wordCount < 250 && fgets(words[wordCount], sizeof(words[wordCount]), file)) {
                                len = strlen(words[wordCount]);
                                if (len > 0 && words[wordCount][len - 1] == '\n') {
                                    words[wordCount][len - 1] = '\0';
                                }
                                wordCount++;
                            }

                            fclose(file);

                            srand((unsigned int)time(NULL));

                            int usedCount = 0;
                            int averageTime = 0;

                            printf("CATEGORY: General\n");
                            wait(customDelay);
                            printf("WORD AMOUNT: 50\n");
                            wait(customDelay);
                            DWORD start = GetTickCount();

                            while (usedCount < 50) {

                                int index;
                                do {
                                    wait(0.1);
                                    index = rand() % wordCount;
                                } while (used[index]);
                                wait(0.1);
                                printf("\n%s\n", words[index]);

                                scanf("%49s", input);
                                clear();
                                used[index] = true;
                                usedCount++;
                                wait(0.1);

                                if (strcmp(input, words[index]) != 0) {
                                    mistakes++;
                                }
                            }

                            DWORD end = GetTickCount();
                            DWORD elapsed = end - start;
                            DWORD avgTime = elapsed / 50;

                            puts("\n\n  .oooooo.                                   oooo                        o8o                       ");
                            puts(" d8P'  `Y8b                                  `888                        `'                        ");
                            puts("888           .ooooo.  ooo. .oo.    .ooooo.   888  oooo  oooo   .oooo.o oooo   .ooooo.  ooo. .oo.  ");
                            puts("888          d88' `88b `888P\"Y88b  d88' `\"Y8  888  `888  `888  d88(  \"8 `888  d88' `88b `888P\"Y88b ");
                            puts("888          888   888  888   888  888        888   888   888  `\"Y88b.   888  888   888  888   888 ");
                            puts("`88b    ooo  888   888  888   888  888   .o8  888   888   888  o.  )88b  888  888   888  888   888 ");
                            puts(" `Y8bood8P'  `Y8bod8P' o888o o888o `Y8bod8P' o888o  `V88V\"V8P' 8\"\"888P' o888o `Y8bod8P' o888o o888o\n\n");

                            printf("Game concluded, here are your stats:\n");
                            printf("\nTotal mistakes: %d\n", mistakes);
                            printf("Elapsed time: %.2f seconds", elapsed / 1000.0);

                            if (elapsed != rankedpb && elapsed < rankedpb && mistakes == 0)
                            {
                                printf(" (NEW PERSONAL BEST!)\n");
                                rankedpb = elapsed;
                                saveData(&level, &experience, &playerLevel, &elo, rank, name, &prestige, &pb, &trialpb, &rankedpb, &winstreak, &winstreakrank, &peakwinstreak, &peakwinstreakrank, &rankTier);
                                printf("Current personal best: %.2f seconds", rankedpb / 1000.0);
                            }
                            else {
                                printf("\nCurrent personal best: %.2f seconds", rankedpb / 1000.0);
                            }

                            double accuracy = 100.0 * (50 - mistakes) / 50;
                            printf("\nAccuracy: %.2f%%", accuracy);
                            printf("\nAverage time for 1 word: %.2f seconds\n", avgTime / 1000.0);

                            //Ranked ELO system:
                            //>=70% = WIN
                            //<70% = LOSS

                            int eloGained = (50 - (mistakes * 3));
                            double requirement = 0.7 * 50.0;
                            int eloLost = (eloGained * mistakes) / 3;
                            winstreakrank++;

                            if (eloGained >= requirement) {
                                printf("\nGame status: WIN");
                                printf("\nELO gained: %d", eloGained);
                                if (winstreakrank > 0) {
                                    float boost = (winstreakrank / 10.0) + 1.0;
                                    printf(" + %.1fx winstreak boost!", boost);
                                    elo = (elo + eloGained) * boost;
                                    experience += (eloGained * 15) * boost;
                                    printf("\nEXP gained: %d + %.1fx winstreak boost!", (eloGained * 15) * boost, boost);
                                }
                                else {
                                    elo = elo + eloGained;
                                    experience += (eloGained * 15);
                                    printf("\nEXP gained: %d", eloGained * 15);
                                }
                               
                                printf("\nCurrent Ranked winstreak: %d", winstreakrank);
                                if (peakwinstreakrank < winstreakrank) {
                                    peakwinstreakrank = winstreakrank;
                                }

                                printf("\nHighest Ranked winstreak: %d", peakwinstreakrank);
                                checkLvl(&playerLevel, &experience);
                            }
                            else {
                                printf("\nGame status: LOSS");
                                printf("\nELO lost: %d", eloLost);
                                if ((elo - eloLost) < 0) {
                                    elo = 0;
                                }
                                else {
                                    elo = elo - eloLost;
                                }
                                winstreakrank = 0;
                                printf("\nCurrent Ranked winstreak: %d", winstreakrank);
                                printf("\nHighest Ranked winstreak: %d", peakwinstreakrank);
                            }

                            checkElo(&elo, &rankInt, &rankTier, rankedLadder, maxRank);
                            printf("\nCurrent rank: %s %d | %d/100ELO\n\n", rankedLadder[rankInt], rankTier, elo);
                            saveData(&level, &experience, &playerLevel, &elo, rank, name, &prestige, &pb, &trialpb, &rankedpb, &winstreak, &winstreakrank, &peakwinstreak, &peakwinstreakrank, &rankTier);
                            puts("\nExiting back to menu!\n\n");
                            continue;
                        }
                        else {
                            printf("Invalid command. Exiting back to menu!\n\n");
                            continue;
                        }
                    }
                }
            }
        }
    
    saveData(&level, &experience, &playerLevel, &elo, rank, name, &prestige, &pb, &trialpb, &rankedpb, &winstreak, &winstreakrank, &peakwinstreak, &peakwinstreakrank, &rankTier);
    return 0;
}
