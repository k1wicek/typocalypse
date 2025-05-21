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
    while (getchar() != '\n');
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
    fscanf(file, "PLR_RANK_ELO:%d\n", elo);
    fscanf(file, "PLR_RANK:%49s\n", rank);
    fscanf(file, "PLR_USERNAME:%s\n", name);
    fscanf(file, "PRESTIGE:%d\n", prestige);
    fscanf(file, "PB:%lf\n", pb);
    fscanf(file, "TRIAL_PB:%d\n", trialpb);
    fscanf(file, "RANKED_PB:%lf\n", rankedpb);
    fscanf(file, "WINSTREAK_FP:%d\n", winstreak);
    fscanf(file, "WINSTREAK_RANKED:%d\n", winstreakranked);
    fscanf(file, "PEAK_WINSTREAK_FP:%d\n", highestwinstreak);
    fscanf(file, "PEAK_WINSTREAK_RANKED:%d\n", highestwinstreakranked);
    fscanf(file, "RANK_TIER:%d\n", rankTier);

    fclose(file);
}

void loadSettings(double* delay, int* wordAmount, int* timeCountdown, int* ASCII, int* SPEEDRUN, int* HARDCORE) {
    FILE* file = fopen("settings.txt", "r");
    if (!file) {
        printf("Missing settings.txt file!\n");
        return;
    }

    fscanf(file, "CUSTOM_DELAY:%lf\n", delay);
    fscanf(file, "WORD_AMOUNT:%d\n", wordAmount);
    fscanf(file, "TIME_COUNTDOWN:%d\n", timeCountdown);
    fscanf(file, "ASCII_ART:%d\n", ASCII);
    fscanf(file, "SPEEDRUN:%d\n", SPEEDRUN);
    fscanf(file, "HARDCORE:%d\n", HARDCORE);

    fclose(file);
}

void loadCustomSettings(int* wordAmount, char* difficulty, char* name, int* timeLimit) {
    FILE* file = fopen("custom_settings.txt", "r");
    if (!file) {
        printf("Missing custom_settings.txt file!\n");
        return;
    }

    fscanf(file, "WORD_AMOUNT:%d\n", wordAmount);
    fscanf(file, "DIFFICULTY:%s\n", difficulty);
    fscanf(file, "CATEGORY:%s\n", name);
    fscanf(file, "TIME_LIMIT:%d\n", timeLimit);

    fclose(file);
}

void saveData(int* level, int* experience, int* plrlvl, int* elo, const char* rank, char* name, int* prestige, double* pb, int* trialpb, double* rankedpb, int* winstreak, int* winstreakranked, int* highestwinstreak, int* highestwinstreakranked, int* rankTier) {
    FILE* file = fopen("database.txt", "w");
    if (!file) {
        printf("Missing database.txt file!\n");
        return;
    }

    fprintf(file, "GAME_LEVEL:%d\n", *level);
    fprintf(file, "PLR_EXP:%d\n", *experience);
    fprintf(file, "PLR_LVL:%d\n", *plrlvl);
    fprintf(file, "PLR_RANK_ELO:%d\n", *elo);
    fprintf(file, "PLR_RANK:%49s\n", rank);
    fprintf(file, "PLR_USERNAME:%s\n", name);
    fprintf(file, "PRESTIGE:%d\n", *prestige);
    fprintf(file, "PB:%lf\n", *pb);
    fprintf(file, "TRIAL_PB:%d\n", *trialpb);
    fprintf(file, "RANKED_PB:%lf\n", *rankedpb);
    fprintf(file, "WINSTREAK_FP:%d\n", *winstreak);
    fprintf(file, "WINSTREAK_RANKED:%d\n", *winstreakranked);
    fprintf(file, "PEAK_WINSTREAK_FP:%d\n", *highestwinstreak);
    fprintf(file, "PEAK_WINSTREAK_RANKED:%d\n", *highestwinstreakranked);
    fprintf(file, "RANK_TIER:%d\n", *rankTier);

    fclose(file);
}

void saveSettings(double* delay, int* wordAmount, int* timeCountdown, int* ASCII, int* SPEEDRUN, int* HARDCORE) {
    FILE* file = fopen("settings.txt", "w");
    if (!file) {
        printf("Missing settings.txt file!\n");
        return;

    }

    fprintf(file, "CUSTOM_DELAY:%lf\n", *delay);
    fprintf(file, "WORD_AMOUNT:%d\n", *wordAmount);
    fprintf(file, "TIME_COUNTDOWN:%d\n", *timeCountdown);
    fprintf(file, "ASCII_ART:%d\n", *ASCII);
    fprintf(file, "SPEEDRUN:%d\n", *SPEEDRUN);
    fprintf(file, "HARDCORE:%d\n", *HARDCORE);

    fclose(file);
}

void saveCustomSettings(int* wordAmount, char* difficulty, char* name, int* timeLimit) {
    FILE* file = fopen("custom_settings.txt", "w");
    if (!file) {
        printf("Missing custom_settings.txt file!\n");
        return;
    }

    fprintf(file, "WORD_AMOUNT:%d\n", *wordAmount);
    fprintf(file, "DIFFICULTY:%s\n", difficulty);
    fprintf(file, "CATEGORY:%s\n", name);
    fprintf(file, "TIME_LIMIT:%d\n", *timeLimit);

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
    fprintf(file, "RANK_TIER:%d\n", *rankTier);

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
        int remainder = (*lvl * 1000);
        *experience = *experience - remainder;
        ++(*lvl);
        printf("\nLeveled up! You are now level %d!\n", *lvl);
    }
}


int main()
{
    const char* rankedLadder[] = { "Copper", "Iron", "Bronze", "Silver", "Gold", "Platinum", "Emerald", "Sapphire", "Diamond", "Mythic", "Obsidian", "Legendary", "Eternal", "Transcendant", "Grandmaster" };
    double customDelay = 0.000000, pb = 0.000000, rankedpb = 0.00000010;
    int level = 1, experience = 0, customTimeLimit = 5, playerLevel = 1, elo = 0, prestige = 0, wordAmount = 25, wordAmountCustom = 0, rankTier = 1, rankInt = 0, trialpb = 0, winstreak = 0, winstreakrank = 0, peakwinstreak = 0, peakwinstreakrank = 0, userChoiceInt = 0, timeCountdown = 10, ASCII = 1, HardcoreOn = 0, WordTimer = 5, maxRank = sizeof(rankedLadder) / sizeof(rankedLadder[0]) - 1, SpeedrunOn = 0;
    char rank[50] = "", ASCIIstate[50] = "", name[50] = "", HardcoreState[50] = "", userChoice[50] = "", customDifficulty[500] = "", customCategoryName[500] = "", HardcoreMsg[500] = "", SpeedrunState[50] = "", SpeedrunMsg[50] = "";
    bool prestigable = false, customDelayTime = false, newUser = false;
    size_t len;
    
    char originalName[50];
    strcpy(originalName, name);

    loadData(&level, &experience, &playerLevel, &elo, rank, name, &prestige, &pb, &trialpb, &rankedpb, &winstreak, &winstreakrank, &peakwinstreak, &peakwinstreakrank, &rankTier);
    loadSettings(&customDelay, &wordAmount, &timeCountdown, &ASCII, &SpeedrunOn, &HardcoreOn);
    saveData(&level, &experience, &playerLevel, &elo, rank, name, &prestige, &pb, &trialpb, &rankedpb, &winstreak, &winstreakrank, &peakwinstreak, &peakwinstreakrank, &rankTier);

    if (strcmp(name, "Player") == 0) {
        getPlayerName(name, originalName);
        newUser = true;
    }

    if (playerLevel >= 5) {
        prestigable = true;
    }

    if (HardcoreOn == 0) {
        (strcpy(HardcoreState, "OFF"));
        (strcpy(HardcoreMsg, "Game too easy? Turn on Hardcore Mode to give yourself one single life!"));
    }
    else {
        (strcpy(HardcoreState, "ON"));
        (strcpy(HardcoreMsg, "Game too hard? Turn off Hardcore Mode to give yourself infinite tries!"));
    }

    if (SpeedrunOn == 0) {
        (strcpy(SpeedrunState, "OFF"));
        (strcpy(SpeedrunMsg, "Game too easy? Turn on Speedrun Mode to half your word time limit to 5 seconds!"));
        WordTimer = 10;
    }
    else {
        (strcpy(SpeedrunState, "ON"));
        (strcpy(SpeedrunMsg, "Game too hard? Turn off Speedrun Mode to double your word time limit to 10 seconds!"));
        WordTimer = 5;
    }

    if (ASCII == 1) {
        (strcpy(ASCIIstate, "ON"));
        puts("ooooooooooooo                                                      oooo                                           ");
        puts("8'   888   `8                                                      `888                                           ");
        puts("     888      oooo    ooo oo.ooooo.   .ooooo.   .ooooo.   .oooo.    888  oooo    ooo oo.ooooo.   .oooo.o  .ooooo. ");
        puts("     888       `88.  .8'   888' `88b d88' `88b d88' `\"Y8 `P  )88b   888   `88.  .8'   888' `88b d88(  \"8 d88' `88b");
        puts("     888        `88..8'    888   888 888   888 888        .oP\"888   888    `88..8'    888   888 `\"Y88b.  888ooo888");
        puts("     888         `888'     888   888 888   888 888   .o8 d8(  888   888     `888'     888   888 o.  )88b 888    .o");
        puts("    o888o         .8'      888bod8P' `Y8bod8P' `Y8bod8P' `Y888\"\"8o o888o     .8'      888bod8P' 8\"\"888P' `Y8bod8P'");
        puts("              .o..P'       888                                           .o..P'       888                         ");
        puts("              `Y8P'       o888o                                          `Y8P'       o888o                        ");
        puts("oooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooo\n\n");
    }
    else {
        (strcpy(ASCIIstate, "OFF"));
        puts("Typocalypse\n\n");
    }

    if (newUser) {
        printf("Welcome to Typocalypse, %s!\n", name);
    } else {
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
        printf("CREDITS - Credits for this game!\n");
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
            else if (strcmp(userChoice, "CREDITS") == 0) {
                printf("\nCreator: Filip Le I1.C");
                wait(customDelay);
                printf("\nPlaytester: Martin Kosik I1.C");
                wait(customDelay);
                printf("\nPlaytester: Martin Petrak I1.C");
                wait(customDelay);

                printf("\nType EXIT to exit back to menu: ");
                scanf("%s", userChoice);

                if (strcmp(userChoice, "EXIT") == 0) {
                    printf("\nExiting back to menu!\n\n");
                    clear();
                    continue;
                }
            }

            else if (strcmp(userChoice, "SETTINGS") == 0) {
                printf("\n1. CUSTOM DELAY: %lf sec (Delay between each message)", customDelay);
                wait(customDelay);
                printf("\n2. WORD AMOUNT: %d words (Amount of words in Freeplay mode)", wordAmount);
                wait(customDelay);
                printf("\n3. COUNTDOWN: %d sec (Set the timer before your game starts, default - 10sec)", timeCountdown);
                wait(customDelay);
                printf("\n4. ASCII ART: %s (Tired of the ASCII Art? Disable them!)", ASCIIstate);
                wait(customDelay);
                printf("\n5. SPEEDRUN MODE: %s (%s)", SpeedrunState, SpeedrunMsg);
                wait(customDelay);
                printf("\n6. HARDCORE MODE: %s (%s)", HardcoreState, HardcoreMsg);
                wait(customDelay);
                printf("\n7. CHANGE USERNAME (Current username: %s)", name);
                wait(customDelay);
                printf("\n8. RESET TO DEFAULT SETTINGS (Reset everything to default settings, including username)");
                wait(customDelay);
                printf("\n9. QUIT SETTINGS (Quit and go back to menu!)");
                wait(customDelay);
                printf("\nType the number assigned to the setting to modify it: ");
                scanf("%d", &userChoiceInt);

                switch (userChoiceInt) {
                case 1: {
                    printf("Enter duration in seconds: ");
                    scanf("%lf", &customDelay);
                    saveSettings(&customDelay, &wordAmount, &timeCountdown, &ASCII, &SpeedrunOn, &HardcoreOn);
                    printf("\nSuccessfully changed delay to %lf seconds! Exiting back to menu. \n\n", customDelay);
                    clear();
                    break;
                }
                case 2: {
                    printf("Enter amount as a whole number from 10-100: ");
                    scanf("%d", &wordAmount);

                    if (wordAmount >= 10 && wordAmount <= 100) {
                        saveSettings(&customDelay, &wordAmount, &timeCountdown, &ASCII, &SpeedrunOn, &HardcoreOn);
                        printf("\nSuccessfully changed amount to %d words! Exiting back to menu. \n\n", wordAmount);
                        clear();
                    }
                    else {
                        puts("Invalid answer! Exiting back to menu!");
                    }
                    break;
                }
                case 3: {
                    printf("Enter time as a whole number from 0-30 (0 = no timer): ");
                    scanf("%d", &timeCountdown);

                    if (timeCountdown >= 0 && timeCountdown <= 30) {
                        saveSettings(&customDelay, &wordAmount, &timeCountdown, &ASCII, &SpeedrunOn, &HardcoreOn);
                        printf("\nSuccessfully changed timer to %d seconds! Exiting back to menu. \n\n", timeCountdown);
                        clear();
                    }
                    else {
                        puts("Invalid answer! Exiting back to menu!");
                    }
                    break;
                }
                case 4: {
                    switch (ASCII) {
                    case 1:
                        puts("Successfully toggled ASCII ART off. To toggle back on, go to settings and repeat the setting.\n\n");
                        ASCII = 0;
                        clear();
                        break;
                    case 0:
                        puts("Successfully toggled ASCII ART on. To toggle back off, go to settings and repeat the setting.\n\n");
                        ASCII = 1;
                        clear();
                        break;
                    }
                    saveSettings(&customDelay, &wordAmount, &timeCountdown, &ASCII, &SpeedrunOn, &HardcoreOn);
                    break;
                }
                case 5: {
                    switch (SpeedrunOn) {
                    case 1:
                        puts("Successfully toggled Speedrun Mode off. To toggle back on, go to settings and repeat the setting.\n\n");
                        SpeedrunOn = 0;
                        (strcpy(SpeedrunState, "OFF"));
                        clear();
                        break;
                    case 0:
                        puts("Successfully toggled Speedrun Mode on. To toggle back off, go to settings and repeat the setting.\n\n");
                        (strcpy(SpeedrunState, "ON"));
                        SpeedrunOn = 1;
                        clear();
                        break;
                    }
                    saveSettings(&customDelay, &wordAmount, &timeCountdown, &ASCII, &SpeedrunOn, &HardcoreOn);
                    break;
                }
                case 6: {
                    switch (HardcoreOn) {
                    case 1:
                        puts("Successfully toggled Hardcore Mode off. To toggle back on, go to settings and repeat the setting.\n\n");
                        HardcoreOn = 0;
                        (strcpy(HardcoreState, "OFF"));
                        clear();
                        break;
                    case 0:
                        puts("Successfully toggled Hardcore Mode on. To toggle back off, go to settings and repeat the setting.\n\n");
                        HardcoreOn = 1;
                        (strcpy(HardcoreState, "ON"));
                        clear();
                        break;
                    }
                    saveSettings(&customDelay, &wordAmount, &timeCountdown, &ASCII, &SpeedrunOn, &HardcoreOn);
                    break;
                }
                case 7: {
                    clear();
                    getPlayerName(name, originalName);
                    saveData(&level, &experience, &playerLevel, &elo, rank, name, &prestige, &pb, &trialpb, &rankedpb, &winstreak, &winstreakrank, &peakwinstreak, &peakwinstreakrank, &rankTier);
                    break;
                }
                case 8: {
                    printf("Successfully reseted to default settings.\n\n");
                    clear();
                    wordAmount = 25;
                    customDelay = 1.000000;
                    level = 1;
                    experience = 0;
                    playerLevel = 1;
                    elo = 0;
                    prestige = 0;
                    strcpy(rank, "Copper");
                    trialpb = 0;
                    rankedpb = 0.000000;
                    pb = 0.000000;
                    winstreak = 0;
                    winstreakrank = 0;
                    peakwinstreak = 0;
                    peakwinstreakrank = 0;
                    HardcoreOn = 0;
                    rankTier = 1;
                    strcpy(customCategoryName, "Custom");
                    strcpy(customDifficulty, "Custom");
                    strcpy(name, "Player");
                    wordAmountCustom = 25;
                    customTimeLimit = 5;
                    FILE* file = fopen("custom.txt", "w");
                    ASCII = 1;
                    timeCountdown = 10;
                    SpeedrunOn = 0;
                    saveSettings(&customDelay, &wordAmount, &timeCountdown, &ASCII, &SpeedrunOn, &HardcoreOn);
                    saveData(&level, &experience, &playerLevel, &elo, rank, name, &prestige, &pb, &trialpb, &rankedpb, &winstreak, &winstreakrank, &peakwinstreak, &peakwinstreakrank, &rankTier);
                    getPlayerName(name, originalName);
                    break;
                }
                case 9: {
                    printf("\nExiting back to menu. \n");
                    clear();
                    break;
                    }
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
                    printf("\nType PRESTIGE to prestige stats.\nType EXIT to exit back to menu.\nYour command: ");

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
                                level = 1;
                                experience = 0;
                                playerLevel = 0;
                                elo = 0;
                                strcpy(rank, "Copper");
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
                    printf("CUSTOM - Add your own custom words and play with them!\n");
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
                            if (ASCII == 1) {
                                puts("\n\noooooooooooo                                         oooo                       ");
                                puts("`888'     `8                                         `888                       ");
                                puts(" 888         oooo d8b  .ooooo.   .ooooo.  oo.ooooo.   888   .oooo.   oooo    ooo");
                                puts(" 888oooo8    `888\"\"8P d88' `88b d88' `88b  888' `88b  888  `P  )88b   `88.  .8' ");
                                puts(" 888    \"     888     888ooo888 888ooo888  888   888  888   .oP\"888    `88..8'  ");
                                puts(" 888          888     888    .o 888    .o  888   888  888  d8(  888     `888'   ");
                                puts("o888o        d888b    `Y8bod8P' `Y8bod8P'  888bod8P' o888o `Y888\"\"8o     .8'    ");
                                puts("                                           888                       .o..P'     ");
                                puts("                                          o888o                      `Y8P'       \n\n");
                            }
                            else {
                                puts("\n\nFREEPLAY\n\n");
                            }
                            printf("EASY DIFFICULTY:\n\nANIMALS (easy)\nHOLIDAY (easy)\nFOOD (easy)\nCOUNTRIES (easy)\nMOVIES (easy)\n\nMEDIUM DIFFICULTY:\n\nSPORTS (medium)\nGENERAL (medium)\nGAMING (medium)\n\nHARD DIFFICULTY:\n\nGENERAL EXTENDED (hard)\nMATHEMATICS (hard)\nPROGRAMMING (hard)\n\nINSANE DIFFICULTY:\n\nCHEMISTRY (insane)\nPHYSICS (insane)\n\nEXTREME DIFFICULTY:\n\nNETWORKING (extreme)\nSOFTWARE (extreme)\n\nNEAR IMPOSSIBLE DIFFICULTY:\n\nTOP (near-impossible)\n\nOFF-TOPIC:\n\nBRAINROT (lobotomy)\nGIBBERISH (nonsensical)\n");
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
                            char difficulty[64] = "";

                            if (strcmp(userChoice, "ANIMALS") == 0) {
                                strcpy(filename, "animals_fp.txt");
                                strcpy(categoryName, "Animals");
                                strcpy(difficulty, "Easy");
                            }
                            else if (strcmp(userChoice, "MATHEMATICS") == 0) {
                                strcpy(filename, "mathematics_fp.txt");
                                strcpy(categoryName, "Math");
                                strcpy(difficulty, "Hard");
                            }
                            else if (strcmp(userChoice, "HOLIDAY") == 0) {
                                strcpy(filename, "holiday_fp.txt");
                                strcpy(categoryName, "Holiday");
                                strcpy(difficulty, "Easy");
                            }
                            else if (strcmp(userChoice, "GAMING") == 0) {
                                strcpy(filename, "gaming_fp.txt");
                                strcpy(categoryName, "Gaming");
                                strcpy(difficulty, "Medium");
                            }
                            else if (strcmp(userChoice, "PROGRAMMING") == 0) {
                                strcpy(filename, "programming_fp.txt");
                                strcpy(categoryName, "Programming");
                                strcpy(difficulty, "Hard");
                            }
                            else if (strcmp(userChoice, "GENERAL") == 0) {
                                strcpy(filename, "general_fp.txt");
                                strcpy(categoryName, "General");
                                strcpy(difficulty, "Medium");
                            }
                            else if (strcmp(userChoice, "BRAINROT") == 0) {
                                strcpy(filename, "brainrot_fp.txt");
                                strcpy(categoryName, "Brainrot");
                                strcpy(difficulty, "Lobotomy");
                            }
                            else if (strcmp(userChoice, "FOOD") == 0) {
                                strcpy(filename, "richard_fp.txt");
                                strcpy(categoryName, "Food");
                                strcpy(difficulty, "Easy");
                            }
                            else if (strcmp(userChoice, "CHEMISTRY") == 0) {
                                strcpy(filename, "walter_white.txt");
                                strcpy(categoryName, "Chemistry");
                                strcpy(difficulty, "Insane");
                            }
                            else if (strcmp(userChoice, "NETWORKING") == 0) {
                                strcpy(filename, "networking_fp.txt");
                                strcpy(categoryName, "Networking");
                                strcpy(difficulty, "Extreme");
                            }
                            else if (strcmp(userChoice, "PHYSICS") == 0) {
                                strcpy(filename, "physics_fp.txt");
                                strcpy(categoryName, "Physics");
                                strcpy(difficulty, "Insane");
                            }
                            else if (strcmp(userChoice, "SOFTWARE") == 0) {
                                strcpy(filename, "software_fp.txt");
                                strcpy(categoryName, "Software");
                                strcpy(difficulty, "Extreme");
                            }
                            else if (strcmp(userChoice, "TOP") == 0) {
                                strcpy(filename, "top_100_fp.txt");
                                strcpy(categoryName, "Top 100");
                                strcpy(difficulty, "Near Impossible");
                            }
                            else if (strcmp(userChoice, "SPORTS") == 0) {
                                strcpy(filename, "sports_fp.txt");
                                strcpy(categoryName, "Sports");
                                strcpy(difficulty, "Medium");
                            }
                            else if (strcmp(userChoice, "COUNTRIES") == 0) {
                                strcpy(filename, "countries_fp.txt");
                                strcpy(categoryName, "Countries");
                                strcpy(difficulty, "Easy");
                            }
                            else if (strcmp(userChoice, "MOVIES") == 0) {
                                strcpy(filename, "movies_fp.txt");
                                strcpy(categoryName, "Movies");
                                strcpy(difficulty, "Easy");
                            }
                            else if (strcmp(userChoice, "GIBBERISH") == 0) {
                                strcpy(filename, "gibberish.txt");
                                strcpy(categoryName, "Gibberish");
                                strcpy(difficulty, "Nonsensical");
                            }
                            else if (strcmp(userChoice, "GENERAL EXTENDED") == 0) {
                                strcpy(filename, "ranked.txt");
                                strcpy(categoryName, "General (extended)");
                                strcpy(difficulty, "Hard");
                            }
                            else {
                                printf("Category not found! Exiting back to menu!\n\n");                               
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
                            bool overtime = false, hardcoreDeath = false;
                            char reason[100] = "";

                            printf("\nCATEGORY: %s\n", categoryName);
                            wait(customDelay);
                            printf("WORD AMOUNT (modifiable in settings): %d\n", wordAmount);
                            wait(customDelay);
                            printf("DIFFICULTY: %s\n", difficulty);
                            wait(customDelay);
                            printf("TIME LIMIT FOR A WORD: %d\n\n", WordTimer);
                            wait(customDelay);
                            if (SpeedrunOn == 1 || HardcoreOn == 1) {
                                printf("MODS:\n\n");
                                wait(customDelay);
                                printf("SPEEDRUN MODE: %s\n", SpeedrunState);
                                wait(customDelay);
                                printf("HARDCORE MODE: %s\n\n", HardcoreState);
                                wait(customDelay);
                            }
                            else {
                                printf("MODS:\n\n");
                                wait(customDelay);
                                printf("NONE (toggle on in SETTINGS to modify gameplay)\n\n");
                                wait(customDelay);
                            }

                            for (int i = 0; i < timeCountdown; i++) {
                                printf("\r%d seconds before game starting. Make sure you have Caps lock OFF!  ", timeCountdown - i);
                                wait(1);
                            }

                            printf("\nGame started! Quickly type the word below in less than %d seconds!\n\n", WordTimer);

                            DWORD start = GetTickCount64();                           

                            while (usedCount < wordAmount) {

                                DWORD countdownstart = GetTickCount64();

                                int index;
                                do {
                                    wait(0.25);
                                    index = rand() % wordCount;
                                } while (used[index]);
                                wait(0.25);
                                printf("\n%s\n", words[index]);

                                scanf("%49s", input);
                                DWORD countdownend = GetTickCount64();

                                if (countdownend - countdownstart >= WordTimer * 1000) {
                                    overtime = true;
                                    break;
                                }
                                clear();
                                used[index] = true;
                                usedCount++;
                                wait(0.1);

                                if (strcmp(input, words[index]) != 0) {
                                    mistakes++;
                                    if (HardcoreOn == 1) {
                                        hardcoreDeath = true;
                                        break;
                                    }
                                }
                            }

                            DWORD end = GetTickCount64();
                            DWORD elapsed = end - start;

                            if (ASCII == 1) {
                                puts("\n\n  .oooooo.                                   oooo                        o8o                       ");
                                puts(" d8P'  `Y8b                                  `888                        `'                        ");
                                puts("888           .ooooo.  ooo. .oo.    .ooooo.   888  oooo  oooo   .oooo.o oooo   .ooooo.  ooo. .oo.  ");
                                puts("888          d88' `88b `888P\"Y88b  d88' `\"Y8  888  `888  `888  d88(  \"8 `888  d88' `88b `888P\"Y88b ");
                                puts("888          888   888  888   888  888        888   888   888  `\"Y88b.   888  888   888  888   888 ");
                                puts("`88b    ooo  888   888  888   888  888   .o8  888   888   888  o.  )88b  888  888   888  888   888 ");
                                puts(" `Y8bood8P'  `Y8bod8P' o888o o888o `Y8bod8P' o888o  `V88V\"V8P' 8\"\"888P' o888o `Y8bod8P' o888o o888o\n\n");
                            }
                            else {
                                puts("\n\nCONCLUSION\n\n");
                            }

                            printf("Game concluded, here are your stats:\n");
                            printf("\nTotal mistakes: %d\n", mistakes);
                            printf("Elapsed time: %.2f seconds", elapsed / 1000.0);

                            if (mistakes == 0 && overtime == false)
                            {
                                if (pb == 0.000000 || elapsed < pb)
                                {
                                    printf(" (NEW PERSONAL BEST!)\n");
                                    pb = elapsed;
                                    saveData(&level, &experience, &playerLevel, &elo, rank, name, &prestige, &pb, &trialpb, &rankedpb, &winstreak, &winstreakrank, &peakwinstreak, &peakwinstreakrank, &rankTier);
                                    printf("Current personal best: %.2f seconds", pb / 1000.0);
                                }
                                else
                                {
                                    printf("\nCurrent personal best: %.2f seconds", pb / 1000.0);
                                }
                            }
                            else if (mistakes > 0 && elapsed < pb || pb == 0.000000) {
                                printf(" (You must make no mistakes to set a personal best!)\n");
                            }
                            else
                            {
                                printf("\nCurrent personal best: %.2f seconds", pb / 1000.0);
                            }
                            if (usedCount > 0) {
                                DWORD avgTime = elapsed / usedCount;
                                double evaluation = 100.0 * (usedCount - mistakes) / usedCount;
                                printf("\nAccuracy: %.2f%%", evaluation);
                                printf("\nAverage time for 1 word: %.2f seconds\n", avgTime / 1000.0);
                            }
                            else {
                                printf("\nAccuracy: 0%%");
                                printf("\nAverage time for 1 word: %.2f seconds\n", elapsed / 1000.0);
                            }

                            int eloGained = (wordAmount - mistakes);
                            double requirement = 0.7 * wordAmount;
                            int eloLost = (eloGained * mistakes) / 2;
                            winstreak++;

                            if (eloGained >= requirement && overtime == false && hardcoreDeath == false) {
                                printf("\nGame status: WIN");
                                switch (SpeedrunOn) {
                                case 0:
                                    switch (HardcoreOn) {
                                    case 0:
                                        experience += (usedCount * 10);
                                        printf("\nTheoretical ELO gained: %d", eloGained);
                                        printf("\nEXP gained: %d", usedCount * 10);
                                        break;
                                    case 1:
                                        experience += (usedCount * 10) + 50;
                                        printf("\nTheoretical ELO gained: %d (+10 Hardcore Mode)", eloGained + 10);
                                        printf("\nEXP gained: %d (+50 Hardcore Mode)", (usedCount * 10) + 50);
                                        break;
                                    }
                                    break;
                                case 1:
                                    switch (HardcoreOn) {
                                    case 0:
                                        experience += (usedCount * 10) + 50;
                                        printf("\nTheoretical ELO gained: %d (+10 Speedrun Mode)", eloGained + 10);
                                        printf("\nEXP gained: %d (+50 Speedrun Mode)", (usedCount * 10) + 50);
                                        break;
                                    case 1:
                                        experience += (usedCount * 10) + 100;
                                        printf("\nTheoretical ELO gained: %d (+20 Speedrun Mode + Hardcore Mode)", eloGained + 20);
                                        printf("\nEXP gained: %d (+100 Speedrun Mode + Hardcore Mode)", (usedCount * 10) + 100);
                                        break;
                                    }
                                    break;
                                }
                                
                                printf("\nCurrent Freeplay winstreak: %d", winstreak);
                                if (peakwinstreak < winstreak) {
                                    peakwinstreak = winstreak;
                                }

                                printf("\nHighest Freeplay winstreak: %d", peakwinstreak);
                                checkLvl(&playerLevel, &experience);
                                puts("\nExiting back to menu!\n\n");
                                continue;
                            }
                            else {
                                printf("\nGame status: LOSS");
                                switch (SpeedrunOn) {
                                case 0:
                                    switch (HardcoreOn) {
                                    case 0:
                                        experience += (usedCount * 5);
                                        printf("\nTheoretical ELO lost: %d", eloLost);
                                        printf("\nEXP gained: %d", usedCount * 5);
                                        break;
                                    case 1:
                                        experience += (usedCount * 5) + 50;
                                        printf("\nTheoretical ELO lost: %d (-10 Hardcore Mode)", eloGained - 10);
                                        printf("\nEXP gained: %d (-50 Hardcore Mode)", (usedCount * 5) + 50);
                                        break;
                                    }
                                    break;
                                case 1:
                                    switch (HardcoreOn) {
                                    case 0:
                                        experience += (usedCount * 5) + 50;
                                        printf("\nTheoretical ELO lost: %d (-10 Speedrun Mode)", eloGained - 10);
                                        printf("\nEXP lost: %d (-50 Speedrun Mode)", (usedCount * 5) - 50);
                                        break;
                                    case 1:
                                        experience += (usedCount * 5) + 100;
                                        printf("\nTheoretical ELO lost: %d (-20 Speedrun Mode + Hardcore Mode)", eloGained + 20);
                                        printf("\nEXP lost: %d (-100 Speedrun Mode + Hardcore Mode)", (usedCount * 5) + 100);
                                        break;
                                    }
                                    break;
                                }
                                if (overtime) {
                                    strcpy(reason, "You took longer than the allowed time to write a word!");
                                }
                                else if (HardcoreOn == 0 && mistakes > 0) {
                                    strcpy(reason, "You made too many mistakes!");
                                }
                                else if (hardcoreDeath) {
                                    strcpy(reason, "You made a mistake in Hardcore Mode!");
                                }

                                printf("\nLoss reason: %s", reason);
                                winstreak = 0;
                                printf("\nCurrent Freeplay winstreak: %d", winstreak);
                                printf("\nHighest Freeplay winstreak: %d", peakwinstreak);
                                puts("\nExiting back to menu!\n\n");    
                                continue;
                            }
                            continue;
                        }
                        else if (strcmp(userChoice, "CUSTOM") == 0) {
                            if (ASCII == 1) {
                                puts("\n\n  .oooooo.                            .                              ");
                                puts(" d8P'  `Y8b                         .o8                              ");
                                puts("888          oooo  oooo   .oooo.o .o888oo  .ooooo.  ooo. .oo.  .oo. ");
                                puts("888          `888  `888  d88(  \"8   888   d88' `88b `888P\"Y88bP\"Y88b");
                                puts("888           888   888  `\"Y88b.    888   888   888  888   888   888");
                                puts("`88b    ooo   888   888  o.  )88b   888 . 888   888  888   888   888");
                                puts(" `Y8bood8P'   `V88V\"V8P' 8\"\"888P'   \"888\" `Y8bod8P' o888o o888o o888o\n\n");
                            }
                            else {
                                puts("\n\nCUSTOM\n\n");
                            }

                            printf("WRITE - Edit and add your own words!\nPLAY - Play your own custom category!\nSETTINGS - Modify the category name, difficulty and word amount!\n\n");
                            wait(customDelay);
                            printf("Select if you want to edit the file or play it: ");

                            if (fgets(userChoice, sizeof(userChoice), stdin) == NULL) {
                                printf("Input error, try again.\n");
                                clear();
                                continue;
                            }

                            size_t len = strlen(userChoice);
                            if (len > 0 && userChoice[len - 1] == '\n') {
                                userChoice[len - 1] = '\0';
                            }

                            char filename[64] = "custom.txt";
                            char settingsfilename[64] = "custom_settings.txt";

                            if (strcmp(userChoice, "SETTINGS") == 0) {
                                loadCustomSettings(&wordAmountCustom, customDifficulty, customCategoryName, &customTimeLimit);

                                printf("\n1. Custom word amount: %d", wordAmountCustom);
                                wait(customDelay);
                                printf("\n2. Custom difficulty: %s", customDifficulty);
                                wait(customDelay);
                                printf("\n3. Custom category name: %s", customCategoryName);
                                wait(customDelay);
                                printf("\n4. Custom time limit for a word: %d seconds", customTimeLimit);
                                wait(customDelay);
                                printf("\n5. Wipe all data from the file");
                                wait(customDelay);
                                printf("\nType the number assigned to the setting to modify it: ");

                                if (scanf("%d", &userChoiceInt) != 1) {
                                    printf("Invalid input. Returning to menu.\n");
                                    clear();
                                    continue;
                                }
                                clear();

                                if (userChoiceInt == 1) {
                                    printf("Enter word amount as a whole number: ");
                                    if (scanf("%d", &wordAmountCustom) != 1) {
                                        printf("Invalid input. Returning to menu.\n");
                                        clear();
                                        continue;
                                    }
                                    clear();
                                    saveCustomSettings(&wordAmountCustom, customDifficulty, customCategoryName, &customTimeLimit);
                                    printf("\nSuccessfully changed word amount to %d! Exiting back to menu.\n\n", wordAmountCustom);
                                    clear();
                                    continue;
                                }
                                else if (userChoiceInt == 2) {
                                    printf("Enter difficulty as a word: ");
                                    if (scanf("%49s", customDifficulty) != 1) {
                                        printf("Invalid input. Returning to menu.\n");
                                        clear();
                                        continue;
                                    }
                                    clear();
                                    saveCustomSettings(&wordAmountCustom, customDifficulty, customCategoryName, &customTimeLimit);
                                    printf("\nSuccessfully changed difficulty to %s! Exiting back to menu.\n\n", customDifficulty);
                                    clear();
                                    continue;
                                }
                                else if (userChoiceInt == 3) {
                                    printf("Enter category name as a word: ");
                                    if (scanf("%49s", customCategoryName) != 1) {
                                        printf("Invalid input. Returning to menu.\n");
                                        clear();
                                        continue;
                                    }
                                    clear();
                                    saveCustomSettings(&wordAmountCustom, customDifficulty, customCategoryName, &customTimeLimit);
                                    printf("\nSuccessfully changed category name to %s! Exiting back to menu.\n\n", customCategoryName);
                                    clear();
                                    continue;
                                }
                                else if (userChoiceInt == 4) {
                                    printf("Enter time limit as a whole number in seconds: ");
                                    if (scanf("%d", &customTimeLimit) != 1) {
                                        printf("Invalid input. Returning to menu.\n");
                                        clear();
                                        continue;
                                    }
                                    clear();
                                    saveCustomSettings(&wordAmountCustom, customDifficulty, customCategoryName, &customTimeLimit);
                                    printf("\nSuccessfully changed time limit to %d secs! Exiting back to menu.\n\n", customTimeLimit);
                                    clear();
                                    continue;
                                }
                                else if (userChoiceInt == 5) {
                                    FILE* file = fopen("custom.txt", "w");
                                    if (file) {
                                        fclose(file);
                                        printf("Successfully wiped all data from custom.txt\n");
                                    }
                                    else {
                                        printf("Error wiping file.\n");
                                    }
                                    clear();
                                    continue;
                                }
                                else {
                                    printf("Invalid selection. Returning to menu.\n");
                                    clear();
                                    continue;
                                }
                            }
                            else if (strcmp(userChoice, "WRITE") == 0) {                                
                                FILE* file = fopen("custom.txt", "a");
                                if (!file) {
                                    printf("Missing %s file! Exiting back to menu!\n\n", filename);
                                    continue;
                                }


                                printf("\nType your words to add. Type EXIT to exit back to menu:\n");
                                char newWord[50];
                                while (1) {
                                    printf("> ");
                                    if (fgets(newWord, sizeof(newWord), stdin) == NULL) {
                                        printf("Input error.\n");
                                        break;
                                    }

                                    size_t len2 = strlen(newWord);
                                    if (len2 > 0 && newWord[len2 - 1] == '\n') {
                                        newWord[len2 - 1] = '\0';
                                    }

                                    if (strcmp(newWord, "EXIT") == 0) {
                                        break;
                                    }

                                    fprintf(file, "\n%s", newWord);
                                }

                                fclose(file);
                                printf("Words added! Returning to menu.\n\n");
                                continue;
                            }

                            else if (strcmp(userChoice, "PLAY") == 0) {
                                FILE* file = fopen("custom.txt", "r");
                                if (!file) {
                                    printf("Missing %s file! Exiting back to menu!\n\n", filename);
                                    continue;
                                }

                                loadCustomSettings(&wordAmountCustom, customDifficulty, customCategoryName, &customTimeLimit);

                                char words[250][50];
                                bool used[250] = { false };
                                int wordCount = 0;
                                char input[50];
                                int mistakes = 0;

                                while (wordCount < 250 && fgets(words[wordCount], sizeof(words[wordCount]), file)) {
                                    size_t lenWord = strlen(words[wordCount]);
                                    if (lenWord > 0 && words[wordCount][lenWord - 1] == '\n') {
                                        words[wordCount][lenWord - 1] = '\0';
                                    }
                                    wordCount++;
                                }

                                srand((unsigned int)time(NULL));

                                int usedCount = 0;
                                bool overtime = false, hardcoreDeath = false;
                                char reason[100] = "";

                                printf("CATEGORY: %s\n", customCategoryName);
                                wait(customDelay);
                                printf("WORD AMOUNT: %d\n", wordAmountCustom);
                                wait(customDelay);
                                printf("DIFFICULTY: %s\n", customDifficulty);
                                wait(customDelay);
                                printf("TIME LIMIT FOR A WORD: %d seconds\n", customTimeLimit);
                                wait(customDelay);
                                printf("(All of these settings are modifiable!)\n");
                                wait(customDelay);

                                for (int i = 0; i < timeCountdown; i++) {
                                    printf("\r%d seconds before game starting. Make sure you have Caps lock OFF!  ", timeCountdown - i);
                                    wait(1);
                                }

                                printf("\nGame started! Quickly type the word below in less than %d seconds!\n\n", customTimeLimit);

                                DWORD start = GetTickCount64();

                                while (usedCount < wordAmountCustom) {
                                    DWORD countdownstart = GetTickCount64();

                                    int index;
                                    do {
                                        wait(0.25);
                                        index = rand() % wordCount;
                                    } while (used[index]);

                                    wait(0.25);
                                    printf("\n%s\n", words[index]);

                                    if (scanf("%49s", input) != 1) {
                                        printf("Input error, exiting game.\n");
                                        clear();
                                        break;
                                    }
                                    clear();

                                    DWORD countdownend = GetTickCount64();

                                    if (countdownend - countdownstart >= customTimeLimit * 1000) {
                                        overtime = true;
                                        break;
                                    }
                                    used[index] = true;
                                    usedCount++;
                                    wait(0.1);

                                    if (strcmp(input, words[index]) != 0) {
                                        mistakes++;
                                        if (HardcoreOn == 1) {
                                            break;
                                            hardcoreDeath = true;
                                        }
                                    }
                                }

                                DWORD end = GetTickCount64();
                                DWORD elapsed = end - start;
                                DWORD avgTime = elapsed / usedCount;

                                if (ASCII == 1) {
                                    puts("\n\n  .oooooo.                                   oooo                        o8o                       ");
                                    puts(" d8P'  `Y8b                                  `888                        `'                        ");
                                    puts("888           .ooooo.  ooo. .oo.    .ooooo.   888  oooo  oooo   .oooo.o oooo   .ooooo.  ooo. .oo.  ");
                                    puts("888          d88' `88b `888P\"Y88b  d88' `\"Y8  888  `888  `888  d88(  \"8 `888  d88' `88b `888P\"Y88b ");
                                    puts("888          888   888  888   888  888        888   888   888  `\"Y88b.   888  888   888  888   888 ");
                                    puts("`88b    ooo  888   888  888   888  888   .o8  888   888   888  o.  )88b  888  888   888  888   888 ");
                                    puts(" `Y8bood8P'  `Y8bod8P' o888o o888o `Y8bod8P' o888o  `V88V\"V8P' 8\"\"888P' o888o `Y8bod8P' o888o o888o\n\n");
                                }
                                else {
                                    puts("\n\nCONCLUSION\n\n");
                                }

                                printf("Game concluded, here are your stats:\n");
                                printf("\nTotal mistakes: %d\n", mistakes);
                                printf("Elapsed time: %.2f seconds\n", elapsed / 1000.0);

                                double evaluation = 100.0 * (usedCount - mistakes) / usedCount;
                                printf("Accuracy: %.2f%%\n", evaluation);
                                printf("Average time for 1 word: %.2f seconds\n", avgTime / 1000.0);

                                int eloGained = (wordAmountCustom - mistakes);
                                double requirement = 0.7 * wordAmountCustom;
                                int eloLost = (eloGained * mistakes) / 2;
                                winstreak++;

                                if (eloGained >= requirement && overtime == false && hardcoreDeath == false) {
                                    printf("Game status: WIN\n");
                                    printf("Theoretical ELO gain: %d\n", eloGained);
                                }
                                else {
                                    printf("Game status: LOSS\n");

                                    if (overtime) {
                                        strcpy(reason, "You took longer than the allowed time to write a word!");
                                    }
                                    else if (hardcoreDeath) {
                                        strcpy(reason, "You made a mistake in Hardcore Mode!");
                                    }
                                    else if (HardcoreOn == 0 && mistakes > 0) {
                                        strcpy(reason, "You made too many mistakes!");
                                    }

                                    printf("Loss reason: %s\n", reason);
                                    printf("Theoretical ELO lost: %d\n", eloLost);
                                }

                                printf("No EXP or ELO is gained or lost since this is a CUSTOM game!\n");
                                puts("\nExiting back to menu!\n\n");

                                fclose(file);

                                clear();
                                continue;
                            }
                            else {
                                printf("Invalid response! Exiting back to menu!\n\n");
                                continue;
                            }
                            continue;                          
                        }
                        else if (strcmp(userChoice, "TRIAL") == 0) {
                            if (ASCII == 1) {
                                puts("\n\nooooooooooooo           o8o            oooo ");
                                puts("8'   888   `8           `\"'            `888 ");
                                puts("     888      oooo d8b oooo   .oooo.    888 ");
                                puts("     888      `888\"\"8P `888  `P  )88b   888 ");
                                puts("     888       888      888   .oP\"888   888 ");
                                puts("     888       888      888  d8(  888   888 ");
                                puts("    o888o     d888b    o888o `Y888\"\"8o o888o\n\n");
                            }
                            else {
                                puts("\n\nTRIAL\n\n");
                            }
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
                            bool overtime = false;
                            char reason[100] = "";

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

                            printf("CATEGORY: General (extended)\n");
                            wait(customDelay);
                            printf("DIFFICULTY: Hard\n");
                            wait(customDelay);
                            printf("TIME LIMIT FOR A WORD: %d seconds\n", WordTimer);
                            wait(customDelay);
                            if (SpeedrunOn == 1 || HardcoreOn == 1) {
                                printf("MODS:\n\n");
                                wait(customDelay);
                                printf("SPEEDRUN MODE: %s\n", SpeedrunState);
                                wait(customDelay);
                                printf("HARDCORE MODE: %s (Unrelevant in Trial)\n\n", HardcoreState);
                                wait(customDelay);
                            }
                            else {
                                printf("MODS:\n\n");
                                wait(customDelay);
                                printf("NONE (toggle on in SETTINGS to modify gameplay)\n\n");
                                wait(customDelay);
                            }

                            for (int i = 0; i < timeCountdown; i++) {
                                printf("\r%d seconds before game starting. Make sure you have Caps lock OFF!  ", timeCountdown - i);
                                wait(1);
                            }

                            printf("\nGame started! Quickly type the word below in less than %d seconds!\n\n", WordTimer);

                            while (true) {
                                DWORD countdownstart = GetTickCount64();

                                int index;
                                do {
                                    wait(0.25);
                                    index = rand() % wordCount;
                                } while (used[index]);
                                wait(0.25);
                                printf("\n%s\n", words[index]);

                                scanf("%49s", input);
                                DWORD countdownend = GetTickCount64();

                                if (countdownend - countdownstart >= WordTimer * 1000) {
                                    overtime = true;
                                    break;
                                }

                                clear();
                                used[index] = true;
                                usedCount++;
                                wait(0.1);

                                if (strcmp(input, words[index]) != 0 || overtime == true) {

                                    if (ASCII == 1) {
                                        puts("\n\n  .oooooo.                                   oooo                        o8o                       ");
                                        puts(" d8P'  `Y8b                                  `888                        `'                        ");
                                        puts("888           .ooooo.  ooo. .oo.    .ooooo.   888  oooo  oooo   .oooo.o oooo   .ooooo.  ooo. .oo.  ");
                                        puts("888          d88' `88b `888P\"Y88b  d88' `\"Y8  888  `888  `888  d88(  \"8 `888  d88' `88b `888P\"Y88b ");
                                        puts("888          888   888  888   888  888        888   888   888  `\"Y88b.   888  888   888  888   888 ");
                                        puts("`88b    ooo  888   888  888   888  888   .o8  888   888   888  o.  )88b  888  888   888  888   888 ");
                                        puts(" `Y8bood8P'  `Y8bod8P' o888o o888o `Y8bod8P' o888o  `V88V\"V8P' 8\"\"888P' o888o `Y8bod8P' o888o o888o\n\n");
                                    }
                                    else {
                                        puts("\n\nCONCLUSION\n\n");
                                    }

                                    printf("Game concluded, here are your stats:\n");
                                    printf("\nTotal words: %d", usedCount);

                                    if (overtime) {
                                        strcpy(reason, "You took longer than the allowed time to write a word!");
                                    }
                                    else {
                                        strcpy(reason, "You made a mistake!");
                                    }
                                    printf("\nLoss reasoning: %s", reason);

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

                                    switch (SpeedrunOn) {
                                    case 0:
                                        experience += (usedCount * 10);
                                        printf("\nEXP gained: %d", usedCount * 10);
                                        break;
                                    case 1:
                                        experience += (usedCount * 10) + 100;
                                        printf("\nEXP gained: %d (+50 Speedrun Mode)", (usedCount * 10) + 50);
                                        break;
                                    }

                                    checkLvl(&playerLevel, &experience);


                                    saveData(&level, &experience, &playerLevel, &elo, rank, name, &prestige, &pb, &trialpb, &rankedpb, &winstreak, &winstreakrank, &peakwinstreak, &peakwinstreakrank, &rankTier);
                                    puts("\nExiting back to menu!\n\n");
                                    break;
                                }
                            }
                            continue;
                        }
                        else if (strcmp(userChoice, "RANKED") == 0) {
                            if (ASCII == 1) {
                                puts("\n\nooooooooo.                         oooo                        .o8 ");
                                puts("`888   `Y88.                       `888                       \"888 ");
                                puts(" 888   .d88'  .oooo.   ooo. .oo.    888  oooo   .ooooo.   .oooo888 ");
                                puts(" 888ooo88P'  `P  )88b  `888P\"Y88b   888 .8P'   d88' `88b d88' `888 ");
                                puts(" 888`88b.     .oP\"888   888   888   888888.    888ooo888 888   888 ");
                                puts(" 888  `88b.  d8(  888   888   888   888 `88b.  888    .o 888   888 ");
                                puts("o888o  o888o `Y888\"\"8o o888o o888o o888o o888o `Y8bod8P' `Y8bod88P\n\n");
                            }
                            else {
                                puts("\n\nRANKED\n\n");
                            }
                            FILE* file = fopen("ranked.txt", "r");
                            if (!file) {
                                printf("Missing ranked.txt file. Exiting back to menu!");
                                continue;
                            }


                            len = strlen(userChoice);
                            if (len > 0 && userChoice[len - 1] == '\n') {
                                userChoice[len - 1] = '\0';
                            }

                            bool used[250] = { false }, hardcoreDeath = false, overtime = false;
                            char input[50], reason[100] = "", words[250][50];
                            int wordCount = 0, mistakes = 0, rankedwordCount = 0, usedCount = 0, averageTime = 0;
                        
                            if (strcmp(rankedLadder[rankInt], "Copper") == 0 || strcmp(rankedLadder[rankInt], "Bronze") == 0 || strcmp(rankedLadder[rankInt], "Iron") == 0) {
                                rankedwordCount = 20; //Default = 20
                            } else if (strcmp(rankedLadder[rankInt], "Silver") == 0 || strcmp(rankedLadder[rankInt], "Gold") == 0 || strcmp(rankedLadder[rankInt], "Platinum") == 0) {
                                rankedwordCount = 25; 
                            } else if (strcmp(rankedLadder[rankInt], "Emerald") == 0 || strcmp(rankedLadder[rankInt], "Sapphire") == 0 || strcmp(rankedLadder[rankInt], "Diamond") == 0) {
                                rankedwordCount = 30; 
                            } else if (strcmp(rankedLadder[rankInt], "Mythic") == 0 || strcmp(rankedLadder[rankInt], "Obsidian") == 0 || strcmp(rankedLadder[rankInt], "Legendary") == 0) {
                                rankedwordCount = 35; 
                            } else if (strcmp(rankedLadder[rankInt], "Eternal") == 0) {
                                rankedwordCount = 40;
                            } else if (strcmp(rankedLadder[rankInt], "Transcendant") == 0) {
                                rankedwordCount = 45;
                            } else if (strcmp(rankedLadder[rankInt], "Grandmaster") == 0) {
                                rankedwordCount = 50;
                            }


                            while (wordCount < 250 && fgets(words[wordCount], sizeof(words[wordCount]), file)) {
                                len = strlen(words[wordCount]);
                                if (len > 0 && words[wordCount][len - 1] == '\n') {
                                    words[wordCount][len - 1] = '\0';
                                }
                                wordCount++;
                            }

                            fclose(file);

                            srand((unsigned int)time(NULL));

                            printf("CATEGORY: General (extended)\n");
                            wait(customDelay);
                            printf("WORD AMOUNT: %d\n", rankedwordCount);
                            wait(customDelay);
                            printf("DIFFICULTY: Hard\n");
                            wait(customDelay);
                            printf("TIME LIMIT FOR A WORD: %d\n", WordTimer);
                            wait(customDelay);
                            if (SpeedrunOn == 1 || HardcoreOn == 1) {
                                printf("MODS:\n\n");
                                wait(customDelay);
                                printf("SPEEDRUN MODE: %s\n", SpeedrunState);
                                wait(customDelay);
                                printf("HARDCORE MODE: %s\n\n", HardcoreState);
                                wait(customDelay);
                            }
                            else {
                                printf("MODS:\n\n");
                                wait(customDelay);
                                printf("NONE (toggle on in SETTINGS to modify gameplay)\n\n");
                                wait(customDelay);
                            }

                            for (int i = 0; i < timeCountdown; i++) {
                                printf("\r%d seconds before game starting. Make sure you have Caps lock OFF!  ", timeCountdown - i);
                                wait(1);
                            }

                            printf("\nGame started! Quickly type the word below in less than %d seconds!\n\n", WordTimer);

                            DWORD start = GetTickCount64();

                            while (usedCount < rankedwordCount) {
                                DWORD countdownstart = GetTickCount64();

                                int index;
                                do {
                                    wait(0.25);
                                    index = rand() % rankedwordCount;
                                } while (used[index]);
                                wait(0.25);
                                printf("\n%s\n", words[index]);

                                scanf("%49s", input);
                                DWORD countdownend = GetTickCount64();

                                if (countdownend - countdownstart >= 5000) {
                                    overtime = true;
                                    break;
                                }

                                clear();
                                used[index] = true;
                                usedCount++;
                                wait(0.1);

                                if (strcmp(input, words[index]) != 0) {
                                    mistakes++;
                                    if (HardcoreOn == 1) {
                                        hardcoreDeath = true;
                                        break;
                                    }
                                }
                            }

                            DWORD end = GetTickCount64();
                            DWORD elapsed = end - start;
                            DWORD avgTime = elapsed / usedCount;

                            if (ASCII == 1) {
                                puts("\n\n  .oooooo.                                   oooo                        o8o                       ");
                                puts(" d8P'  `Y8b                                  `888                        `'                        ");
                                puts("888           .ooooo.  ooo. .oo.    .ooooo.   888  oooo  oooo   .oooo.o oooo   .ooooo.  ooo. .oo.  ");
                                puts("888          d88' `88b `888P\"Y88b  d88' `\"Y8  888  `888  `888  d88(  \"8 `888  d88' `88b `888P\"Y88b ");
                                puts("888          888   888  888   888  888        888   888   888  `\"Y88b.   888  888   888  888   888 ");
                                puts("`88b    ooo  888   888  888   888  888   .o8  888   888   888  o.  )88b  888  888   888  888   888 ");
                                puts(" `Y8bood8P'  `Y8bod8P' o888o o888o `Y8bod8P' o888o  `V88V\"V8P' 8\"\"888P' o888o `Y8bod8P' o888o o888o\n\n");
                            }
                            else {
                                puts("\n\nCONCLUSION\n\n");
                            }

                            printf("Game concluded, here are your stats:\n");
                            printf("\nTotal mistakes: %d\n", mistakes);
                            printf("Elapsed time: %.2f seconds", elapsed / 1000.0);

                            if (mistakes == 0 && overtime == false)
                            {
                                if (rankedpb == 0.000000 || elapsed < rankedpb)
                                {
                                    printf(" (NEW PERSONAL BEST!)\n");
                                    rankedpb = elapsed;
                                    saveData(&level, &experience, &playerLevel, &elo, rank, name, &prestige, &pb, &trialpb, &rankedpb, &winstreak, &winstreakrank, &peakwinstreak, &peakwinstreakrank, &rankTier);
                                    printf("Current personal best: %.2f seconds", rankedpb / 1000.0);
                                }
                            }
                            else if (mistakes > 0 && elapsed < pb || pb == 0.000000) {
                                printf(" (You must make no mistakes to set a personal best!)\n");
                            }
                            else
                            {
                                printf("\nCurrent personal best: %.2f seconds", rankedpb / 1000.0);
                            }

                            if (usedCount > 0) {
                                DWORD avgTime = elapsed / usedCount;
                                double evaluation = 100.0 * (usedCount - mistakes) / usedCount;
                                printf("\nAccuracy: %.2f%%", evaluation);
                                printf("\nAverage time for 1 word: %.2f seconds\n", avgTime / 1000.0);
                            }
                            else {
                                printf("\nAccuracy: 0%%");
                                printf("\nAverage time for 1 word: %.2f seconds\n", elapsed / 1000.0);
                            }

                            //Ranked ELO system:
                            //>=70% = WIN
                            //<70% = LOSS

                            int eloGained = (rankedwordCount - (mistakes * 3));
                            double requirement = 0.7 * rankedwordCount;
                            int eloLost = eloGained / 2;
                            winstreakrank++;

                            if (eloGained >= requirement && overtime == false && hardcoreDeath == false) {
                                printf("\nGame status: WIN");

                                switch (SpeedrunOn) {
                                case 0:
                                    switch (HardcoreOn) {
                                    case 0:
                                        experience += (usedCount * 10);
                                        elo = elo + eloGained;
                                        printf("\nELO gained: %d", eloGained);
                                        printf("\nEXP gained: %d", usedCount * 10);
                                        break;
                                    case 1:
                                        experience += (usedCount * 10) + 50;
                                        elo = elo + eloGained + 10;
                                        printf("\nELO gained: %d ( +10 Hardcore Mode)", eloGained + 10);
                                        printf("\nEXP gained: %d ( +50 Hardcore Mode)", (usedCount * 10) + 50);
                                        break;
                                    }
                                case 1:
                                    switch (HardcoreOn) {
                                    case 0:
                                        experience += (usedCount * 10) + 50;
                                        elo = elo + eloGained + 10;
                                        printf("\nELO gained: %d (+10 Speedrun Mode)", eloGained + 10);
                                        printf("\nEXP gained: %d (+50 Speedrun Mode)", (usedCount * 10) + 50);
                                        break;
                                    case 1:
                                        experience += (usedCount * 10) + 100;
                                        elo = elo + eloGained + 20;
                                        printf("\nELO gained: %d (+20 Speedrun Mode + Hardcore Mode)", eloGained + 20);
                                        printf("\nEXP gained: %d (+100 Speedrun Mode + Hardcore Mode)", (usedCount * 10) + 100);
                                        break;
                                    }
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
                                if (overtime) {
                                    strcpy(reason, "You took longer than the allowed time to write a word!");
                                }
                                else if (HardcoreOn == 0 && mistakes > 0) {
                                    strcpy(reason, "You made too many mistakes!");
                                }
                                else if (HardcoreOn == 1 && mistakes > 0) {
                                    strcpy(reason, "You made a mistake in Hardcore Mode!");
                                }

                                printf("\nLoss reasoning: %s", reason);
                                switch (SpeedrunOn) {
                                case 0:
                                    switch (HardcoreOn) {
                                    case 0:
                                        experience += (usedCount * 5);
                                        printf("\nELO lost: %d", -eloLost);
                                        printf("\nEXP gained: %d", usedCount * 5);
                                        break;
                                    case 1:
                                        experience += (usedCount * 5) - 50;
                                        elo = elo - 10;
                                        printf("\nELO lost: %d (-10 Hardcore Mode)", -eloLost - 10);
                                        printf("\nEXP gained: %d (-50 Hardcore Mode)", (usedCount * 5) - 50);
                                        break;
                                    }
                                    break;
                                case 1:
                                    switch (HardcoreOn) {
                                    case 0:
                                        experience += (usedCount * 5) - 50;
                                        elo = elo - 10;
                                        printf("\nELO lost: %d (-10 Speedrun Mode)", -eloLost - 10);
                                        printf("\nEXP gained: %d (-50 Speedrun Mode)", (usedCount * 5) - 50);
                                        break;
                                    case 1:
                                        experience += (usedCount * 5) - 100;
                                        elo = elo - 20;
                                        printf("\nELO lost: %d (-20 Speedrun Mode + Hardcore Mode)", -eloLost - 20);
                                        printf("\nEXP gained: %d (-100 Speedrun Mode + Hardcore Mode)", (usedCount * 5) - 100);
                                        break;
                                    }
                                    break;
                                }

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
                            saveData(&level, &experience, &playerLevel, &elo, rankedLadder[rankInt], name, &prestige, &pb, &trialpb, &rankedpb, &winstreak, &winstreakrank, &peakwinstreak, &peakwinstreakrank, &rankTier);
                            puts("\nExiting back to menu!\n\n");
                            clear();
                        }
                        else {
                            printf("Invalid command. Exiting back to menu!\n\n");
                        }
                        continue;
                    }
                    continue;
                }
                continue;
            }       
            continue;
        }
    saveData(&level, &experience, &playerLevel, &elo, rank, name, &prestige, &pb, &trialpb, &rankedpb, &winstreak, &winstreakrank, &peakwinstreak, &peakwinstreakrank, &rankTier);
    return 0;
}

