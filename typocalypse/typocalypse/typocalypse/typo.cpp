#define _CRT_SECURE_NO_WARNINGS
#define MINIAUDIO_IMPLEMENTATION
#define MAX_SOUNDS 999999
#include "miniaudio.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>
#include <math.h>
#include <string.h>
#include <windows.h>
#include <stdbool.h>
#include <conio.h>

typedef struct {
    char filename[256];
    ma_sound sound;
    bool active;
} SoundEntry;

ma_engine engine;
SoundEntry sounds[MAX_SOUNDS];
bool engineInitialized = false;

void wait(double time);
void clear();
void loadData(int* level, int* experience, int* plrlvl, int* elo, char* rank, char* name, int* prestige, double* pb, int* trialpb, double* rankedpb, int* winstreak, int* winstreakranked, int* highestwinstreak, int* highestwinstreakranked, int* rankTier, double* limbopb, int* winstreaklimbo, int* highestwinstreaklimbo);
void loadSettings(double* delay, int* wordAmount, int* timeCountdown, int* ASCII, int* SPEEDRUN, int* HARDCORE, int* SAFE, int* INSANITY);
void loadCustomSettings(int* wordAmount, char* difficulty, char* name, int* timeLimit);
void saveData(int* level, int* experience, int* plrlvl, int* elo, const char* rank, char* name, int* prestige, double* pb, int* trialpb, double* rankedpb, int* winstreak, int* winstreakranked, int* highestwinstreak, int* highestwinstreakranked, int* rankTier, double* limbopb, int* winstreaklimbo, int* highestwinstreaklimbo);
void saveSettings(double* delay, int* wordAmount, int* timeCountdown, int* ASCII, int* SPEEDRUN, int* HARDCORE, int* SAFE, int* INSANITY);
void saveCustomSettings(int* wordAmount, char* difficulty, char* name, int* timeLimit);
void prestigeData(int* level, int* experience, int* plrlvl, int* elo, char* rank, char* name, int* prestige, double* pb, int* trialpb, double* rankedpb, int* winstreak, int* winstreakranked, int* highestwinstreak, int* highestwinstreakranked, int* rankTier, double* limbopb, int* winstreaklimbo, int* highestwinstreaklimbo);
void getPlayerName(char* name, char* origName);
void checkElo(int* elo, int* rankInt, int* rankTier, const char* rankedLadder[], int maxRank);
void checkLvl(int* lvl, int* experience);
void intro(char* name, char* originalName, bool newUser, int playerLevel, bool prestigable, int HardcoreOn, char* HardcoreState, char* HardcoreMsg, int SpeedrunOn, char* SpeedrunState, char* SpeedrunMsg, int WordTimer, int ASCII, char* ASCIIstate, int SafeOn, char* SafeMsg, char* SafeState, int InsanityOn, char* InsanityMsg, char* InsanityState);
void gameCountdown(char* categoryName, double customDelay, int wordAmount, char* difficulty, int* WordTimer, int SpeedrunOn, int HardcoreOn, char* HardcoreState, char* SpeedrunState, int timeCountdown, bool trialGamemode, int SafeOn, int InsanityOn, char* SafeState, char* InsanityState, char* songName);
void printWords(int usedCount, int wordCount, char* difficulty, int customDelay, bool used[250], char words[250][50], char* input, bool* overtime, int mistakes, bool* hardcoreDeath, int HardcoreOn, int ASCII, double rankedpb, int level, int experience, int playerLevel, int elo, char* rank, char* name, int prestige, double pb, int trialpb, int winstreak, int peakwinstreak, int winstreakrank, int peakwinstreakrank, int rankTier, bool trialGamemode, int WordTimer, bool rankedGamemode, int SpeedrunOn, int rankInt, int eloGained, const char** rankedLadder, int maxRank, bool freeplayMode, bool customMode, bool safe, bool insanity, bool limboMode, double* limbopb, int* winstreaklimbo, int* peakwinstreaklimbo, int wordAmount, int rankedwordCount, int customWordCount);
void loseGame(bool overtime, char* reason, int mistakes, int HardcoreOn, bool trialGamemode);
void toggleOff(int* value, char* valueName, int* SpeedrunOn, int* HardcoreOn, char* speedrunState, char* hardcoreState, bool speed, bool hard, double* customDelay, int* wordAmount, int* timeCountdown, int* ASCII, int* SafeOn, int* InsanityOn, bool safe, bool insane, char* safeState, char* insanityState);
void toggleOn(int* value, char* valueName, int* SpeedrunOn, int* HardcoreOn, char* speedrunState, char* hardcoreState, bool speed, bool hard, double* customDelay, int* wordAmount, int* timeCountdown, int* ASCII, int* SafeOn, int* InsanityOn, bool safe, bool insane, char* safeState, char* insanityState);
void trimNewline(char* userChoice);
void NevimJakTohleNazvat(int HardcoreOn, int SpeedrunOn, int WordTimer, int SafeOn, int InsanityOn, char* HardcoreState, char* HardcoreMsg, char* SpeedrunState, char* SpeedrunMsg, char* SafeState, char* SafeMsg, char* InsanityState, char* InsanityMsg);
void playSound(const char* filename, bool loop);
bool initEngine();
void playSound(const char* filename, bool loop);
void stopSound(const char* filename);
void cleanupEngine();

int main()
{
    ma_engine engine;

    if (ma_engine_init(NULL, &engine) != MA_SUCCESS) {
        return -1;
    }

    playSound("songs/menu.mp3", true);

    const char* rankedLadder[] = { "Copper", "Iron", "Bronze", "Silver", "Gold", "Platinum", "Emerald", "Sapphire", "Diamond", "Mythic", "Obsidian", "Legendary", "Eternal", "Transcendant", "Grandmaster" };
    double customDelay = 0.000000, pb = 0.000000, rankedpb = 0.000000, limbopb = 0.000000;
    int coins = 0, experience = 0, customTimeLimit = 5, playerLevel = 1, elo = 0, prestige = 0, wordAmount = 25, wordAmountCustom = 0, rankTier = 1, rankInt = 0, trialpb = 0, winstreak = 0, winstreakrank = 0, peakwinstreak = 0, peakwinstreakrank = 0, userChoiceInt = 0, timeCountdown = 10, ASCII = 1, HardcoreOn = 0, WordTimer = 5, maxRank = sizeof(rankedLadder) / sizeof(rankedLadder[0]) - 1, SpeedrunOn = 0, SafeOn = 0, InsanityOn = 0, winstreaklimbo = 0, peakwinstreaklimbo = 0, AudioState = 1, rankedwordAmount = 20;
    char rank[50] = "", ASCIIstate[50] = "", name[50] = "", HardcoreState[50] = "", SafeState[50] = "", InsanityState[50] = "", userChoice[50] = "", customDifficulty[500] = "", customCategoryName[500] = "", HardcoreMsg[500] = "", SpeedrunState[50] = "", SpeedrunMsg[500] = "", ValueName[50], originalName[50], SafeMsg[500] = "", InsanityMsg[500] = "";
    bool prestigable = false, customDelayTime = false, newUser = false, trialGamemode = false, speed = false, hard = false, rankedGamemode = false, debug = false, freeplayMode = false, customMode = false, safe = false, insanity = false, limboMode = false;
    size_t len;
    strcpy(originalName, name);
    loadData(&coins, &experience, &playerLevel, &elo, rank, name, &prestige, &pb, &trialpb, &rankedpb, &winstreak, &winstreakrank, &peakwinstreak, &peakwinstreakrank, &rankTier, &limbopb, &winstreaklimbo, &peakwinstreaklimbo);
    loadSettings(&customDelay, &wordAmount, &timeCountdown, &ASCII, &SpeedrunOn, &HardcoreOn, &SafeOn, &InsanityOn);
    saveData(&coins, &experience, &playerLevel, &elo, rank, name, &prestige, &pb, &trialpb, &rankedpb, &winstreak, &winstreakrank, &peakwinstreak, &peakwinstreakrank, &rankTier, &limbopb, &winstreaklimbo, &peakwinstreaklimbo);
    intro(name, originalName, newUser, playerLevel, prestigable, HardcoreOn, HardcoreState, HardcoreMsg, SpeedrunOn, SpeedrunState, SpeedrunMsg, WordTimer, ASCII, ASCIIstate, SafeOn, SafeMsg, SafeState, InsanityOn, InsanityMsg, InsanityState);
    char buffer[256];

    while (true) {
        NevimJakTohleNazvat(HardcoreOn, SpeedrunOn, WordTimer, SafeOn, InsanityOn, HardcoreState, HardcoreMsg, SpeedrunState, SpeedrunMsg, SafeState, SafeMsg, InsanityState, InsanityMsg);
        wait(customDelay);
        printf("\nPLAY - Hop into action!\n");
        wait(customDelay);
        printf("CAREER - Check your stats!\n");
        wait(customDelay);
        printf("SETTINGS - User settings!\n");
        wait(customDelay);
        printf("CREDITS - Credits for this game!\n");
        wait(customDelay);
        printf("MODS - Spice up the game by toggling mods!\n");
        wait(customDelay);
        printf("QUIT - Quit the game :(\n\n");
        wait(customDelay);
        printf("Your command: ");

        if (fgets(userChoice, sizeof(userChoice), stdin) == NULL) {
            clear();
            printf("\nInput error. Try again.");
        }

        else {
            trimNewline(userChoice);

            if (strcmp(userChoice, "QUIT") == 0) {
                printf("\nQuitting the game. Goodbye!");
                cleanupEngine();
                break;
            }
            else if (strcmp(userChoice, "CREDITS") == 0) {
                printf("\nCREDITS:");
                wait(customDelay);
                printf("\nCreator: Filip Le I1.C");
                wait(customDelay);
                printf("\nPlaytester: Martin Kosik I1.C");
                wait(customDelay);
                printf("\nPlaytester: Martin Petrak I1.C");
                wait(customDelay);
                printf("\nPlaytester: Jan Kalousek I1.C");
                wait(customDelay);
                printf("\n\nMUSIC CREDITS:");
                wait(customDelay);
                printf("\nMain Menu: Creo - Flow");
                wait(customDelay);
                printf("\nFreeplay Song: Dimrain47 - Surface");
                wait(customDelay);
                printf("\nTrial Song: ExileLord - Soulless 5");
                wait(customDelay);
                printf("\nRanked Song: BoomKitty - Badland");
                wait(customDelay);
                printf("\nLimbo Song: Nighthawk22 - Isolation");
                wait(customDelay);
                printf("\nCustom Song: Dimrain47 - Every End");
                wait(customDelay);
                printf("\nName Selection Song: DOORS OST - Guiding Light");
                wait(customDelay);
                printf("\nInterlude Song: DOORS OST - Elevator Jam");
                wait(customDelay);
                printf("\n\nGAME INSPIRATION:");
                wait(customDelay);
                printf("\nGame Idea: Monkeytyper, Speed Type");
                wait(customDelay);
                printf("\nMusic Sources: DOORS, Geometry Dash, Guitar Hero 3");
                wait(customDelay);
                printf("\nType EXIT to exit back to menu: ");
                scanf("%s", userChoice); 

                if (strcmp(userChoice, "EXIT") == 0) {
                    printf("\nExiting back to menu!\n\n");
                    clear();
                    continue;
                }
            }
            else if (strcmp(userChoice, "MODS") == 0) {
                printf("\n1. SPEEDRUN MODE: %s (%s)", SpeedrunState, SpeedrunMsg);
                wait(customDelay);
                printf("\n2. HARDCORE MODE: %s (%s)", HardcoreState, HardcoreMsg);
                wait(customDelay);
                printf("\n3. SAFE MODE: %s (%s)", SafeState, SafeMsg);
                wait(customDelay);
                printf("\n4. INSANITY MODE: %s (%s)", InsanityState, InsanityMsg);
                wait(customDelay);
                printf("\nType the number assigned to the setting to modify it: ");
                scanf("%d", &userChoiceInt);

                if (strcmp(userChoice, "EXIT") == 0) {
                    printf("\nExiting back to menu!\n\n");
                    clear();
                    continue;
                }

                switch (userChoiceInt) {
                case 1: {
                    switch (SpeedrunOn) {
                    case 1:
                        speed = false;
                        strcpy(ValueName, "Speedrun Mode");
                        toggleOff(&SpeedrunOn, ValueName, &SpeedrunOn, &HardcoreOn, SpeedrunState, HardcoreState, speed, hard, &customDelay, &wordAmount, &timeCountdown, &ASCII, &SafeOn, &InsanityOn, safe, insanity, SafeState, InsanityState);
                        break;
                    case 0:
                        speed = true;
                        strcpy(ValueName, "Speedrun Mode");
                        toggleOn(&SpeedrunOn, ValueName, &SpeedrunOn, &HardcoreOn, SpeedrunState, HardcoreState, speed, hard, &customDelay, &wordAmount, &timeCountdown, &ASCII, &SafeOn, &InsanityOn, safe, insanity, SafeState, InsanityState);
                        break;
                    }
                    break;
                }
                case 2: {
                    switch (HardcoreOn) {
                    case 1:
                        hard = false;
                        strcpy(ValueName, "Hardcore Mode");
                        toggleOff(&HardcoreOn, ValueName, &SpeedrunOn, &HardcoreOn, SpeedrunState, HardcoreState, speed, hard, &customDelay, &wordAmount, &timeCountdown, &ASCII, &SafeOn, &InsanityOn, safe, insanity, SafeState, InsanityState);
                        break;
                    case 0:
                        hard = true;
                        strcpy(ValueName, "Hardcore Mode");
                        toggleOn(&HardcoreOn, ValueName, &SpeedrunOn, &HardcoreOn, SpeedrunState, HardcoreState, speed, hard, &customDelay, &wordAmount, &timeCountdown, &ASCII, &SafeOn, &InsanityOn, safe, insanity, SafeState, InsanityState);
                        break;
                    }
                    break;
                }
                case 3: {
                    switch (SafeOn) {
                    case 1:
                        safe = false;
                        strcpy(ValueName, "Safe Mode");
                        toggleOff(&SafeOn, ValueName, &SpeedrunOn, &HardcoreOn, SpeedrunState, HardcoreState, speed, hard, &customDelay, &wordAmount, &timeCountdown, &ASCII, &SafeOn, &InsanityOn, safe, insanity, SafeState, InsanityState);
                        break;
                    case 0:
                        safe = true;
                        strcpy(ValueName, "Safe Mode");
                        toggleOn(&SafeOn, ValueName, &SpeedrunOn, &HardcoreOn, SpeedrunState, HardcoreState, speed, hard, &customDelay, &wordAmount, &timeCountdown, &ASCII, &SafeOn, &InsanityOn, safe, insanity, SafeState, InsanityState);
                        break;
                    }
                    break;
                }
                case 4: {
                    switch (InsanityOn) {
                    case 1:
                        insanity = false;
                        strcpy(ValueName, "Insanity Mode");
                        toggleOff(&InsanityOn, ValueName, &SpeedrunOn, &HardcoreOn, SpeedrunState, HardcoreState, speed, hard, &customDelay, &wordAmount, &timeCountdown, &ASCII, &SafeOn, &InsanityOn, safe, insanity, SafeState, InsanityState);
                        break;
                    case 0:
                        insanity = true;
                        strcpy(ValueName, "Insanity Mode");
                        toggleOn(&InsanityOn, ValueName, &SpeedrunOn, &HardcoreOn, SpeedrunState, HardcoreState, speed, hard, &customDelay, &wordAmount, &timeCountdown, &ASCII, &SafeOn, &InsanityOn, safe, insanity, SafeState, InsanityState);
                        break;
                    }
                    break;

                }
                      saveSettings(&customDelay, &wordAmount, &timeCountdown, &ASCII, &SpeedrunOn, &HardcoreOn, &SafeOn, &InsanityOn);;
                }
                trimNewline(userChoice);
                clear();
                continue;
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
                printf("\n5. CHANGE USERNAME (Current username: %s)", name);
                wait(customDelay);
                printf("\n6. RESET TO DEFAULT SETTINGS (Reset everything to default settings, including username)");
                wait(customDelay);
                printf("\n7. QUIT SETTINGS (Quit and go back to menu!)");
                wait(customDelay);
                printf("\nType the number assigned to the setting to modify it: ");
                scanf("%d", &userChoiceInt);

                switch (userChoiceInt) {
                case 1: {
                    printf("Enter duration in seconds: ");
                    scanf("%lf", &customDelay);
                    saveSettings(&customDelay, &wordAmount, &timeCountdown, &ASCII, &SpeedrunOn, &HardcoreOn, &SafeOn, &InsanityOn);
                    printf("\nSuccessfully changed delay to %lf seconds! Exiting back to menu. \n\n", customDelay);
                    clear();
                    break;
                }
                case 2: {
                    printf("Enter amount as a whole number from 10-100: ");
                    scanf("%d", &wordAmount);

                    if (wordAmount >= 10 && wordAmount <= 100) {
                        saveSettings(&customDelay, &wordAmount, &timeCountdown, &ASCII, &SpeedrunOn, &HardcoreOn, &SafeOn, &InsanityOn);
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
                        saveSettings(&customDelay, &wordAmount, &timeCountdown, &ASCII, &SpeedrunOn, &HardcoreOn, &SafeOn, &InsanityOn);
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
                        strcpy(ValueName, "ASCII Art");
                        toggleOff(&ASCII, ValueName, &SpeedrunOn, &HardcoreOn, SpeedrunState, HardcoreState, speed, hard, &customDelay, &wordAmount, &timeCountdown, &ASCII, &SafeOn, &InsanityOn, safe, insanity, SafeState, InsanityState);
                    case 0:
                        strcpy(ValueName, "ASCII Art");
                        toggleOn(&ASCII, ValueName, &SpeedrunOn, &HardcoreOn, SpeedrunState, HardcoreState, speed, hard, &customDelay, &wordAmount, &timeCountdown, &ASCII, &SafeOn, &InsanityOn, safe, insanity, SafeState, InsanityState);
                        break;
                    }
                    saveSettings(&customDelay, &wordAmount, &timeCountdown, &ASCII, &SpeedrunOn, &HardcoreOn, &SafeOn, &InsanityOn);
                    break;
                }
                case 5: {
                    clear();
                    stopSound("songs/menu.mp3");
                    stopSound("songs/nameSong.mp3");
                    getPlayerName(name, originalName);
                    saveData(&coins, &experience, &playerLevel, &elo, rank, name, &prestige, &pb, &trialpb, &rankedpb, &winstreak, &winstreakrank, &peakwinstreak, &peakwinstreakrank, &rankTier, &limbopb, &winstreaklimbo, &peakwinstreaklimbo);
                    break;
                }
                case 6: {
                    printf("Successfully reseted to default settings.\n\n");
                    clear();
                    wordAmount = 25;
                    customDelay = 0.500000;
                    coins = 0;
                    experience = 0;
                    playerLevel = 1;
                    elo = 0;
                    prestige = 0;
                    strcpy(rank, "Copper");
                    trialpb = 0;
                    rankedpb = 0.000000;
                    pb = 0.000000;
                    limbopb = 0.000000;
                    winstreak = 0;
                    winstreakrank = 0;
                    peakwinstreak = 0;
                    peakwinstreakrank = 0;
                    winstreaklimbo = 0;
                    peakwinstreaklimbo = 0;
                    HardcoreOn = 0;
                    SafeOn = 0;
                    InsanityOn = 0;
                    rankTier = 1;
                    strcpy(customCategoryName, "Custom");
                    strcpy(customDifficulty, "Custom");
                    strcpy(name, "Player");
                    wordAmountCustom = 25;
                    customTimeLimit = 5;
                    FILE* file = fopen("textfiles/custom.txt", "w");
                    ASCII = 1;
                    timeCountdown = 10;
                    SpeedrunOn = 0;
                    stopSound("songs/menu.mp3");
                    stopSound("songs/nameSong.mp3");
                    saveSettings(&customDelay, &wordAmount, &timeCountdown, &ASCII, &SpeedrunOn, &HardcoreOn, &SafeOn, &InsanityOn);
                    saveData(&coins, &experience, &playerLevel, &elo, rank, name, &prestige, &pb, &trialpb, &rankedpb, &winstreak, &winstreakrank, &peakwinstreak, &peakwinstreakrank, &rankTier, &limbopb, &winstreaklimbo, &peakwinstreaklimbo);
                    getPlayerName(name, originalName);
                    break;
                }
                case 7: {
                    printf("\nExiting back to menu. \n");
                    clear();
                    break;
                }
                }
                if (userChoiceInt < 1 || userChoiceInt > 7) {
                    printf("\nInvalid response, exiting back to menu. \n");
                    clear();
                    continue;
                }
            }

            else if (strcmp(userChoice, "CAREER") == 0) {
                printf("\nLEVEL: %d | %d/%dEXP\n", playerLevel, experience, (playerLevel * 1000));
                printf("RANK: %s %d | %d/100ELO\n", rankedLadder[rankInt], rankTier, elo);
                printf("PRESTIGE: %d\n", prestige);
                printf("FREEPLAY PERSONAL BEST: %.2lf sec\n", pb / 1000.0);
                printf("RANKED PERSONAL BEST: %.2lf sec\n", rankedpb / 1000.0);
                printf("LIMBO PERSONAL BEST: %.2lf sec\n", limbopb / 1000.0);
                printf("TRIAL PERSONAL BEST: %d words\n", trialpb);
                printf("FREEPLAY WINSTREAK: %d wins\n", winstreak);
                printf("RANKED WINSTREAK: %d wins\n", winstreakrank);
                printf("LIMBO WINSTREAK: %d wins\n", winstreaklimbo);
                printf("FREEPLAY HIGHEST WINSTREAK: %d wins\n", peakwinstreak);
                printf("RANKED HIGHEST WINSTREAK: %d wins\n", peakwinstreakrank);
                printf("LIMBO HIGHEST WINSTREAK: %d wins\n", peakwinstreaklimbo);
                wait(customDelay);
                printf("\nType PRESTIGE to prestige stats.\nType EXIT to exit back to menu.\nYour command: ");

                if (fgets(userChoice, sizeof(userChoice), stdin) == NULL) {
                    printf("Input error. Exiting back to menu!\n\n");
                    trimNewline(userChoice);
                    continue;
                }

                trimNewline(userChoice);

                if (strcmp(userChoice, "EXIT") == 0) {
                    puts("Exiting back to menu!\n\n");
                    continue;
                }
                if (strcmp(userChoice, "PRESTIGE") == 0) {
                    printf("Are you sure? Type PRESTIGE again to confirm: ");
                    if (fgets(userChoice, sizeof(userChoice), stdin) == NULL) {
                        printf("Input error. Exiting back to menu!\n\n");
                        trimNewline(userChoice);
                        continue;
                    }
                    len = strlen(userChoice);
                    if (len > 0 && userChoice[len - 1] == '\n') {
                        userChoice[len - 1] = '\0';
                    }

                    if (strcmp(userChoice, "PRESTIGE") == 0) {
                        if (prestigable) {
                            prestige++;
                            coins = 0;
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

                            prestigeData(&coins, &experience, &playerLevel, &elo, rank, name, &prestige, &pb, &trialpb, &rankedpb, &winstreak, &winstreakrank, &peakwinstreak, &peakwinstreakrank, &rankTier, &limbopb, &winstreaklimbo, &peakwinstreaklimbo);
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
                        saveData(&coins, &experience, &playerLevel, &elo, rank, name, &prestige, &pb, &trialpb, &rankedpb, &winstreak, &winstreakrank, &peakwinstreak, &peakwinstreakrank, &rankTier, &limbopb, &winstreaklimbo, &peakwinstreaklimbo);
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
                printf("LIMBO - Test your memory, words only appear for a split second!\n");
                wait(customDelay);
                printf("CUSTOM - Add your own custom words and play with them!\n");
                wait(customDelay);
                printf("Your command: ");
                memset(userChoice, 0, sizeof(userChoice));

                if (fgets(userChoice, sizeof(userChoice), stdin) == NULL) {
                    printf("Input error, try again.\n\n");
                    trimNewline(userChoice);
                    continue;
                }

                else {
                    trimNewline(userChoice);
                    if (strcmp(userChoice, "FREEPLAY") == 0) {
                        freeplayMode = true;
                        rankedGamemode = trialGamemode = limboMode = customMode = false;
                        if (debug) {
                            printf("DEBUG: Entered Freeplay section\n");
                            printf("DEBUG: Expected FREEPLAY, got: %s\n", userChoice);
                        }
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
                            trimNewline(userChoice);
                            continue;
                        }

                        trimNewline(userChoice);

                        char filename[64] = "", categoryName[64] = "", difficulty[64] = "", songName[128] = "";

                        if (strcmp(userChoice, "ANIMALS") == 0) {
                            strcpy(filename, "textfiles/animals_fp.txt");
                            strcpy(categoryName, "Animals");
                            strcpy(difficulty, "Easy");
                        }
                        else if (strcmp(userChoice, "MATHEMATICS") == 0) {
                            strcpy(filename, "textfiles/mathematics_fp.txt");
                            strcpy(categoryName, "Math");
                            strcpy(difficulty, "Hard");
                        }
                        else if (strcmp(userChoice, "HOLIDAY") == 0) {
                            strcpy(filename, "textfiles/holiday_fp.txt");
                            strcpy(categoryName, "Holiday");
                            strcpy(difficulty, "Easy");
                        }
                        else if (strcmp(userChoice, "GAMING") == 0) {
                            strcpy(filename, "textfiles/gaming_fp.txt");
                            strcpy(categoryName, "Gaming");
                            strcpy(difficulty, "Medium");
                        }
                        else if (strcmp(userChoice, "PROGRAMMING") == 0) {
                            strcpy(filename, "textfiles/programming_fp.txt");
                            strcpy(categoryName, "Programming");
                            strcpy(difficulty, "Hard");
                        }
                        else if (strcmp(userChoice, "GENERAL") == 0) {
                            strcpy(filename, "textfiles/general_fp.txt");
                            strcpy(categoryName, "General");
                            strcpy(difficulty, "Medium");
                        }
                        else if (strcmp(userChoice, "BRAINROT") == 0) {
                            strcpy(filename, "textfiles/brainrot_fp.txt");
                            strcpy(categoryName, "Brainrot");
                            strcpy(difficulty, "Lobotomy");
                        }
                        else if (strcmp(userChoice, "FOOD") == 0) {
                            strcpy(filename, "textfiles/richard_fp.txt");
                            strcpy(categoryName, "Food, glorious food");
                            strcpy(difficulty, "Easy");
                        }
                        else if (strcmp(userChoice, "CHEMISTRY") == 0) {
                            strcpy(filename, "textfiles/walter_white.txt");
                            strcpy(categoryName, "Chemistry");
                            strcpy(difficulty, "Insane");
                        }
                        else if (strcmp(userChoice, "NETWORKING") == 0) {
                            strcpy(filename, "textfiles/networking_fp.txt");
                            strcpy(categoryName, "Networking");
                            strcpy(difficulty, "Extreme");
                        }
                        else if (strcmp(userChoice, "PHYSICS") == 0) {
                            strcpy(filename, "textfiles/physics_fp.txt");
                            strcpy(categoryName, "Physics");
                            strcpy(difficulty, "Insane");
                        }
                        else if (strcmp(userChoice, "SOFTWARE") == 0) {
                            strcpy(filename, "textfiles/software_fp.txt");
                            strcpy(categoryName, "Software");
                            strcpy(difficulty, "Extreme");
                        }
                        else if (strcmp(userChoice, "TOP") == 0) {
                            strcpy(filename, "textfiles/top_100_fp.txt");
                            strcpy(categoryName, "Top 100");
                            strcpy(difficulty, "Near Impossible");
                        }
                        else if (strcmp(userChoice, "SPORTS") == 0) {
                            strcpy(filename, "textfiles/sports_fp.txt");
                            strcpy(categoryName, "Sports");
                            strcpy(difficulty, "Medium");
                        }
                        else if (strcmp(userChoice, "COUNTRIES") == 0) {
                            strcpy(filename, "textfiles/countries_fp.txt");
                            strcpy(categoryName, "Countries");
                            strcpy(difficulty, "Easy");
                        }
                        else if (strcmp(userChoice, "MOVIES") == 0) {
                            strcpy(filename, "textfiles/movies_fp.txt");
                            strcpy(categoryName, "Movies");
                            strcpy(difficulty, "Easy");
                        }
                        else if (strcmp(userChoice, "GIBBERISH") == 0) {
                            strcpy(filename, "textfiles/gibberish.txt");
                            strcpy(categoryName, "Gibberish");
                            strcpy(difficulty, "Nonsensical");
                        }
                        else if (strcmp(userChoice, "GENERAL EXTENDED") == 0) {
                            strcpy(filename, "textfiles/ranked.txt");
                            strcpy(categoryName, "General (extended)");
                            strcpy(difficulty, "Hard");
                        }
                        else {
                            printf("Category not found! Exiting back to menu!\n\n");
                            continue;
                        }

                        strcpy(songName, "Dimrain47 - Surface");

                        FILE* file = fopen(filename, "r");
                        if (!file) {
                            printf("Missing %s file! Exiting back to menu!\n\n", filename);
                            continue;
                        }

                        trimNewline(userChoice);

                        char words[250][50], input[50], reason[100] = "";
                        bool used[250] = { false }, overtime = false, hardcoreDeath = false;
                        int wordCount = 0, mistakes = 0, averageTime = 0, usedCount = 0, eloGained = 0;

                        while (wordCount < 250 && fgets(words[wordCount], sizeof(words[wordCount]), file)) {
                            size_t len = strlen(words[wordCount]);
                            if (len > 0 && words[wordCount][len - 1] == '\n') {
                                words[wordCount][len - 1] = '\0';
                            }
                            wordCount++;
                        }

                        fclose(file);

                        srand((unsigned int)time(NULL));
                        stopSound("songs/menu.mp3");
                        playSound("songs/freeplaySong.mp3", true);
                        gameCountdown(categoryName, customDelay, wordAmount, difficulty, &WordTimer, SpeedrunOn, HardcoreOn, HardcoreState, SpeedrunState, timeCountdown, trialGamemode, SafeOn, InsanityOn, SafeState, InsanityState, songName);
                        printWords(usedCount, wordAmount, difficulty, customDelay, used, words, input, &overtime, mistakes, &hardcoreDeath, HardcoreOn, ASCII, rankedpb, coins, experience, playerLevel, elo, rank, name, prestige, pb, trialpb, winstreak, peakwinstreak, winstreakrank, peakwinstreakrank, rankTier, trialGamemode, WordTimer, rankedGamemode, SpeedrunOn, rankInt, eloGained, rankedLadder, maxRank, freeplayMode, customMode, safe, insanity, limboMode, &limbopb, &winstreaklimbo, &peakwinstreaklimbo, wordAmount, rankedwordAmount, wordAmountCustom);
                        saveData(&coins, &experience, &playerLevel, &elo, rankedLadder[rankInt], name, &prestige, &pb, &trialpb, &rankedpb, &winstreak, &winstreakrank, &peakwinstreak, &peakwinstreakrank, &rankTier, &limbopb, &winstreaklimbo, &peakwinstreaklimbo);
                        stopSound("songs/freeplaySong.mp3");
                        playSound("songs/menu.mp3", true);
                        continue;
                    }
                    else if (strcmp(userChoice, "CUSTOM") == 0) {
                        customMode = true;
                        if (debug) {
                            printf("DEBUG: Entered Custom section\n");
                            printf("DEBUG: Expected CUSTOM, got: %s\n", userChoice);
                        }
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


                        printf("WRITE - Edit and add your own words!\nPLAY - Play your own custom category!\nSETTINGS - Modify the category name, difficulty and word amount!\nDELETE - Delete the current words and have a fresh start!\n\n");
                        wait(customDelay);
                        printf("Select if you want to edit the file or play it: ");

                        if (fgets(userChoice, sizeof(userChoice), stdin) == NULL) {
                            printf("Input error, try again.\n");
                            clear();
                            continue;
                        }

                        trimNewline(userChoice);

                        char filename[64] = "custom.txt", settingsfilename[64] = "custom_settings.txt", songName[128];
                        strcpy(songName, "Dimrain47 - Every End");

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
                                FILE* file = fopen("textfiles/custom.txt", "w");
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
                        else if (strcmp(userChoice, "DELETE") == 0) {
                            FILE* file = fopen("textfiles/custom.txt", "w");
                            if (!file) {
                                printf("Missing %s file! Exiting back to menu!\n\n", filename);
                                continue;
                            }
                            printf("Deletion succeeded! Returning to menu.\n");
                        }
                        else if (strcmp(userChoice, "WRITE") == 0) {
                            FILE* file = fopen("textfiles/custom.txt", "a");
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
                            stopSound("songs/menu.mp3");
                            playSound("songs/customSong.mp3", true);
                            FILE* file = fopen("textfiles/custom.txt", "r");
                            if (!file) {
                                printf("Missing %s file! Exiting back to menu!\n\n", filename);
                                continue;
                            }

                            loadCustomSettings(&wordAmountCustom, customDifficulty, customCategoryName, &customTimeLimit);
                            customMode = true;
                            rankedGamemode = trialGamemode = limboMode = freeplayMode = false;
                            char words[250][50], reason[100] = "", input[50];
                            bool used[250] = { false }, overtime = false, hardcoreDeath = false;
                            int wordCount = 0, mistakes = 0, usedCount = 0, eloGained = 0;

                            while (wordCount < 250 && fgets(words[wordCount], sizeof(words[wordCount]), file)) {
                                words[wordCount][sizeof(words[wordCount]) - 1] = '\0';
                                size_t lenWord = strlen(words[wordCount]);
                                if (lenWord > 0 && words[wordCount][lenWord - 1] == '\n') {
                                    words[wordCount][lenWord - 1] = '\0';
                                }
                                wordCount++;
                            }

                            srand((unsigned int)time(NULL));

                            gameCountdown(customCategoryName, customDelay, wordAmountCustom, customDifficulty, &customTimeLimit, SpeedrunOn, HardcoreOn, HardcoreState, SpeedrunState, timeCountdown, trialGamemode, SafeOn, InsanityOn, SafeState, InsanityState, songName);
                            printWords(usedCount, wordAmountCustom, customDifficulty, customDelay, used, words, input, &overtime, mistakes, &hardcoreDeath, HardcoreOn, ASCII, rankedpb, coins, experience, playerLevel, elo, rank, name, prestige, pb, trialpb, winstreak, peakwinstreak, winstreakrank, peakwinstreakrank, rankTier, trialGamemode, WordTimer, rankedGamemode, SpeedrunOn, rankInt, eloGained, rankedLadder, maxRank, freeplayMode, customMode, safe, insanity, limboMode, &limbopb, &winstreaklimbo, &peakwinstreaklimbo, wordAmount, rankedwordAmount, wordAmountCustom);
                            fclose(file);
                            stopSound("songs/customSong.mp3");
                            playSound("songs/menu.mp3", true);
                            continue;
                        }
                        else {
                            printf("Invalid response! Exiting back to menu!\n\n");
                            continue;
                        }
                        continue;
                    }
                    else if (strcmp(userChoice, "TRIAL") == 0) {
                        if (debug) {
                            printf("DEBUG: Entered Trial section\n");
                            printf("DEBUG: Expected TRIAL, got: %s\n", userChoice);
                        }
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

                        FILE* file = fopen("textfiles/trial.txt", "r");
                        if (!file) {
                            printf("Missing trial.txt file. Exiting back to menu!");
                            continue;
                        }

                        trimNewline(userChoice);
                        stopSound("songs/menu.mp3");
                        playSound("songs/trialSong.mp3", true);
                        char words[250][50], categoryName[50], difficulty[50], input[50], reason[100] = "", songName[128];
                        bool used[250] = { false }, overtime = false, hardcoreDeath = false;
                        trialGamemode = true;
                        rankedGamemode = customMode = limboMode = freeplayMode = false;
                        int wordCount = 0, mistakes = 0, usedCount = 0, averageTime = 0, eloGained = 0;

                        while (wordCount < 250 && fgets(words[wordCount], sizeof(words[wordCount]), file)) {
                            len = strlen(words[wordCount]);
                            if (len > 0 && words[wordCount][len - 1] == '\n') {
                                words[wordCount][len - 1] = '\0';
                            }
                            wordCount++;
                        }

                        fclose(file);

                        srand((unsigned int)time(NULL));

                        strcpy(categoryName, "General (extended)");
                        strcpy(difficulty, "Hard");
                        strcpy(songName, "ExileLord - Soulless 5");

                        gameCountdown(categoryName, customDelay, wordCount, difficulty, &WordTimer, SpeedrunOn, HardcoreOn, HardcoreState, SpeedrunState, timeCountdown, trialGamemode, SafeOn, InsanityOn, SafeState, InsanityState, songName);
                        printWords(usedCount, wordAmount, difficulty, customDelay, used, words, input, &overtime, mistakes, &hardcoreDeath, HardcoreOn, ASCII, rankedpb, coins, experience, playerLevel, elo, rank, name, prestige, pb, trialpb, winstreak, peakwinstreak, winstreakrank, peakwinstreakrank, rankTier, trialGamemode, WordTimer, rankedGamemode, SpeedrunOn, rankInt, eloGained, rankedLadder, maxRank, freeplayMode, customMode, safe, insanity, limboMode, &limbopb, &winstreaklimbo, &peakwinstreaklimbo, wordAmount, rankedwordAmount, wordAmountCustom);
                        checkLvl(&playerLevel, &experience);
                        saveData(&coins, &experience, &playerLevel, &elo, rank, name, &prestige, &pb, &trialpb, &rankedpb, &winstreak, &winstreakrank, &peakwinstreak, &peakwinstreakrank, &rankTier, &limbopb, &winstreaklimbo, &peakwinstreaklimbo);
                        stopSound("songs/trialSong.mp3");
                        playSound("songs/menu.mp3", true);
                        continue;
                    }
                    else if (strcmp(userChoice, "LIMBO") == 0) {
                        if (debug) {
                            printf("DEBUG: Entered Limbo section\n");
                            printf("DEBUG: Expected LIMBO, got: %s\n", userChoice);
                        }
                        if (ASCII == 1) {
                            puts("\n\nooooo         o8o                     .o8                ");
                            puts("`888'         `\"'                    \"888                ");
                            puts(" 888         oooo  ooo. .oo.  .oo.    888oooo.   .ooooo. ");
                            puts(" 888         `888  `888P\"Y88bP\"Y88b   d88' `88b d88' `88b");
                            puts(" 888          888   888   888   888   888   888 888   888");
                            puts(" 888       o  888   888   888   888   888   888 888   888");
                            puts("o888ooooood8 o888o o888o o888o o888o  `Y8bod8P' `Y8bod8P'\n\n");
                        }
                        else {
                            puts("\n\nLIMBO\n\n");
                        }

                        FILE* file = fopen("textfiles/limbo.txt", "r");
                        if (!file) {
                            printf("Missing limbo.txt file. Exiting back to menu!");
                            continue;
                        }
                        stopSound("songs/menu.mp3");
                        playSound("songs/limboSong.mp3", true);
                        trimNewline(userChoice);

                        char words[250][50], categoryName[50], difficulty[50], input[50], reason[100] = "", songName[128];
                        bool used[250] = { false }, overtime = false, hardcoreDeath = false;
                        limboMode = true;
                        rankedGamemode = customMode = trialGamemode = freeplayMode = false;
                        int wordCount = 0, mistakes = 0, usedCount = 0, averageTime = 0, eloGained = 0;

                        while (wordCount < 250 && fgets(words[wordCount], sizeof(words[wordCount]), file)) {
                            len = strlen(words[wordCount]);
                            if (len > 0 && words[wordCount][len - 1] == '\n') {
                                words[wordCount][len - 1] = '\0';
                            }
                            wordCount++;
                        }

                        fclose(file);

                        srand((unsigned int)time(NULL));

                        strcpy(categoryName, "General (extended)");
                        strcpy(difficulty, "Hard");
                        strcpy(songName, "Nighthawk22 - Isolation");
                        gameCountdown(categoryName, customDelay, wordAmount, difficulty, &WordTimer, SpeedrunOn, HardcoreOn, HardcoreState, SpeedrunState, timeCountdown, trialGamemode, SafeOn, InsanityOn, SafeState, InsanityState, songName);
                        printWords(usedCount, wordAmount, difficulty, customDelay, used, words, input, &overtime, mistakes, &hardcoreDeath, HardcoreOn, ASCII, rankedpb, coins, experience, playerLevel, elo, rank, name, prestige, pb, trialpb, winstreak, peakwinstreak, winstreakrank, peakwinstreakrank, rankTier, trialGamemode, WordTimer, rankedGamemode, SpeedrunOn, rankInt, eloGained, rankedLadder, maxRank, freeplayMode, customMode, safe, insanity, limboMode, &limbopb, &winstreaklimbo, &peakwinstreaklimbo, wordAmount, rankedwordAmount, wordAmountCustom);
                        checkLvl(&playerLevel, &experience);
                        saveData(&coins, &experience, &playerLevel, &elo, rank, name, &prestige, &pb, &trialpb, &rankedpb, &winstreak, &winstreakrank, &peakwinstreak, &peakwinstreakrank, &rankTier, &limbopb, &winstreaklimbo, &peakwinstreaklimbo);
                        stopSound("songs/limboSong.mp3");
                        playSound("songs/menu.mp3", true);
                        continue;
                    }
                    else if (strcmp(userChoice, "RANKED") == 0) {
                        if (debug) {
                            printf("DEBUG: Entered Ranked section\n");
                            printf("DEBUG: Expected RANKED, got: %s\n", userChoice);
                        }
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

                        checkElo(&elo, &rankInt, &rankTier, rankedLadder, maxRank);

                        FILE* file = fopen("textfiles/ranked.txt", "r");
                        if (!file) {
                            printf("Missing ranked.txt file. Exiting back to menu!");
                            continue;
                        }
                        stopSound("songs/menu.mp3");
                        playSound("songs/rankedSong.mp3", true);
                        rankedGamemode = true;
                        limboMode = customMode = trialGamemode = freeplayMode = false;
                        bool used[250] = { false }, hardcoreDeath = false, overtime = false;
                        char input[50], reason[100] = "", words[250][50], categoryName[50], difficulty[50], songName[128];
                        int wordCount = 0, mistakes = 0, rankedwordCount = 0, usedCount = 0, averageTime = 0, eloGained = 0;

                        if (strcmp(rankedLadder[rankInt], "Copper") == 0 || strcmp(rankedLadder[rankInt], "Bronze") == 0 || strcmp(rankedLadder[rankInt], "Iron") == 0) {
                            rankedwordCount = 20;
                        }
                        else if (strcmp(rankedLadder[rankInt], "Silver") == 0 || strcmp(rankedLadder[rankInt], "Gold") == 0 || strcmp(rankedLadder[rankInt], "Platinum") == 0) {
                            rankedwordCount = 25;
                        }
                        else if (strcmp(rankedLadder[rankInt], "Emerald") == 0 || strcmp(rankedLadder[rankInt], "Sapphire") == 0 || strcmp(rankedLadder[rankInt], "Diamond") == 0) {
                            rankedwordCount = 30;
                        }
                        else if (strcmp(rankedLadder[rankInt], "Mythic") == 0 || strcmp(rankedLadder[rankInt], "Obsidian") == 0 || strcmp(rankedLadder[rankInt], "Legendary") == 0) {
                            rankedwordCount = 35;
                        }
                        else if (strcmp(rankedLadder[rankInt], "Eternal") == 0) {
                            rankedwordCount = 40;
                        }
                        else if (strcmp(rankedLadder[rankInt], "Transcendant") == 0) {
                            rankedwordCount = 45;
                        }
                        else if (strcmp(rankedLadder[rankInt], "Grandmaster") == 0) {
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
                        strcpy(categoryName, "General (extended)");
                        strcpy(difficulty, "Hard");
                        strcpy(songName, "BoomKitty - Badland");
                        gameCountdown(categoryName, customDelay, rankedwordCount, difficulty, &WordTimer, SpeedrunOn, HardcoreOn, HardcoreState, SpeedrunState, timeCountdown, trialGamemode, SafeOn, InsanityOn, SafeState, InsanityState, songName);
                        printWords(usedCount, rankedwordCount, difficulty, customDelay, used, words, input, &overtime, mistakes, &hardcoreDeath, HardcoreOn, ASCII, rankedpb, coins, experience, playerLevel, elo, rank, name, prestige, pb, trialpb, winstreak, peakwinstreak, winstreakrank, peakwinstreakrank, rankTier, trialGamemode, WordTimer, rankedGamemode, SpeedrunOn, rankInt, eloGained, rankedLadder, maxRank, freeplayMode, customMode, safe, insanity, limboMode, &limbopb, &winstreaklimbo, &peakwinstreaklimbo, wordAmount, rankedwordAmount, wordAmountCustom);
                        checkElo(&elo, &rankInt, &rankTier, rankedLadder, maxRank);
                        saveData(&coins, &experience, &playerLevel, &elo, rankedLadder[rankInt], name, &prestige, &pb, &trialpb, &rankedpb, &winstreak, &winstreakrank, &peakwinstreak, &peakwinstreakrank, &rankTier, &limbopb, &winstreaklimbo, &peakwinstreaklimbo);
                        stopSound("songs/rankedSong.mp3");
                        playSound("songs/menu.mp3", true);
                        continue;
                    }
                    else if (strcmp(userChoice, "DEBUG") == 0) {
                        if (debug) {
                            debug = false;
                            printf("DEBUG: Off\n");
                        }
                        else {
                            debug = true;
                            printf("DEBUG: On\n");
                        }
                    }
                    else {
                        printf("Invalid command. Exiting back to menu!\n\n");
                    }
                    continue;
                }
            }
        }
    }

    saveData(&coins, &experience, &playerLevel, &elo, rank, name, &prestige, &pb, &trialpb, &rankedpb, &winstreak, &winstreakrank, &peakwinstreak, &peakwinstreakrank, &rankTier, &limbopb, &winstreaklimbo, &peakwinstreaklimbo);
    saveSettings(&customDelay, &wordAmount, &timeCountdown, &ASCII, &SpeedrunOn, &HardcoreOn, &SafeOn, &InsanityOn);
    cleanupEngine();
    return 0;
}

void wait(double time) {
    Sleep(time * 1000);
}
void clear()
{
    while (getchar() != '\n');
}
void loadData(int* coins, int* experience, int* plrlvl, int* elo, char* rank, char* name, int* prestige, double* pb, int* trialpb, double* rankedpb, int* winstreak, int* winstreakranked, int* highestwinstreak, int* highestwinstreakranked, int* rankTier, double* limbopb, int* winstreaklimbo, int* highestwinstreaklimbo) {
    FILE* file = fopen("textfiles/database.txt", "r");
    if (!file) {
        printf("Missing database.txt file!\n");
        return;
    }
    fscanf(file, "COINS:%d\n", coins);
    fscanf(file, "PLR_EXP:%d\n", experience);
    fscanf(file, "PLR_LVL:%d\n", plrlvl);
    fscanf(file, "PLR_RANK:%s\n", rank);
    fscanf(file, "PLR_RANK_ELO:%d\n", elo);
    fscanf(file, "PLR_USERNAME:%s\n", name);
    fscanf(file, "PRESTIGE:%d\n", prestige);
    fscanf(file, "PB:%lf\n", pb);
    fscanf(file, "TRIAL_PB:%d\n", trialpb);
    fscanf(file, "RANKED_PB:%lf\n", rankedpb);
    fscanf(file, "LIMBO_PB:%lf\n", limbopb);
    fscanf(file, "WINSTREAK_FP:%d\n", winstreak);
    fscanf(file, "WINSTREAK_RANKED:%d\n", winstreakranked);
    fscanf(file, "WINSTREAK_LIMBO:%d\n", winstreaklimbo);
    fscanf(file, "PEAK_WINSTREAK_FP:%d\n", highestwinstreak);
    fscanf(file, "PEAK_WINSTREAK_RANKED:%d\n", highestwinstreakranked);
    fscanf(file, "PEAK_WINSTREAK_LIMBO:%d\n", highestwinstreaklimbo);
    fscanf(file, "RANK_TIER:%d\n", rankTier);
    fclose(file);
}
void loadSettings(double* delay, int* wordAmount, int* timeCountdown, int* ASCII, int* SPEEDRUN, int* HARDCORE, int* SAFE, int* INSANITY) {
    FILE* file = fopen("textfiles/settings.txt", "r");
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
    fscanf(file, "SAFE:%d\n", SAFE);
    fscanf(file, "INSANITY:%d\n", INSANITY);

    fclose(file);
}
void loadCustomSettings(int* wordAmount, char* difficulty, char* name, int* timeLimit) {
    FILE* file = fopen("textfiles/custom_settings.txt", "r");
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
void saveData(int* coins, int* experience, int* plrlvl, int* elo, const char* rank, char* name, int* prestige, double* pb, int* trialpb, double* rankedpb, int* winstreak, int* winstreakranked, int* highestwinstreak, int* highestwinstreakranked, int* rankTier, double* limbopb, int* winstreaklimbo, int* highestwinstreaklimbo) {
    FILE* file = fopen("textfiles/database.txt", "w");
    if (!file) {
        printf("Missing database.txt file!\n");
        return;
    }

    fprintf(file, "COINS:%d\n", *coins);
    fprintf(file, "PLR_EXP:%d\n", *experience);
    fprintf(file, "PLR_LVL:%d\n", *plrlvl);
    fprintf(file, "PLR_RANK:%s\n", rank);
    fprintf(file, "PLR_RANK_ELO:%d\n", *elo);
    fprintf(file, "PLR_USERNAME:%s\n", name);
    fprintf(file, "PRESTIGE:%d\n", *prestige);
    fprintf(file, "PB:%lf\n", *pb);
    fprintf(file, "TRIAL_PB:%d\n", *trialpb);
    fprintf(file, "RANKED_PB:%lf\n", *rankedpb);
    fprintf(file, "LIMBO_PB:%lf\n", *limbopb);
    fprintf(file, "WINSTREAK_FP:%d\n", *winstreak);
    fprintf(file, "WINSTREAK_RANKED:%d\n", *winstreakranked);
    fprintf(file, "WINSTREAK_LIMBO:%d\n", *winstreaklimbo);
    fprintf(file, "PEAK_WINSTREAK_FP:%d\n", *highestwinstreak);
    fprintf(file, "PEAK_WINSTREAK_RANKED:%d\n", *highestwinstreakranked);
    fprintf(file, "PEAK_WINSTREAK_LIMBO:%d\n", *highestwinstreaklimbo);
    fprintf(file, "RANK_TIER:%d\n", *rankTier);

    fclose(file);
}
void saveSettings(double* delay, int* wordAmount, int* timeCountdown, int* ASCII, int* SPEEDRUN, int* HARDCORE, int* SAFE, int* INSANITY) {
    FILE* file = fopen("textfiles/settings.txt", "w");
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
    fprintf(file, "SAFE:%d\n", *SAFE);
    fprintf(file, "INSANITY:%d\n", *INSANITY);

    fclose(file);
}
void saveCustomSettings(int* wordAmount, char* difficulty, char* name, int* timeLimit) {
    FILE* file = fopen("textfiles/custom_settings.txt", "w");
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
void prestigeData(int* coins, int* experience, int* plrlvl, int* elo, char* rank, char* name, int* prestige, double* pb, int* trialpb, double* rankedpb, int* winstreak, int* winstreakranked, int* highestwinstreak, int* highestwinstreakranked, int* rankTier, double* limbopb, int* winstreaklimbo, int* peakwinstreaklimbo) {
    FILE* file = fopen("textfiles/database.txt", "w");
    if (!file) {
        printf("Missing database.txt file!\n");
        return;
    }

    fprintf(file, "COINS:%d\n", *coins);
    fprintf(file, "PLR_EXP:%d\n", *experience);
    fprintf(file, "PLR_LVL:%d\n", *plrlvl);
    fprintf(file, "PLR_RANK:%49s\n", rank);
    fprintf(file, "PLR_RANK_ELO:%d\n", *elo);
    fprintf(file, "PLR_USERNAME:%s\n", name);
    fprintf(file, "PRESTIGE:%d\n", *prestige);
    fprintf(file, "PB:%lf\n", *pb);
    fprintf(file, "TRIAL_PB:%d\n", *trialpb);
    fprintf(file, "RANKED_PB:%lf\n", *rankedpb);
    fprintf(file, "LIMBO_PB:%lf\n", *limbopb);
    fprintf(file, "WINSTREAK_FP:%d\n", *winstreak);
    fprintf(file, "WINSTREAK_RANKED:%d\n", *winstreakranked);
    fprintf(file, "WINSTREAK_LIMBO:%d\n", *winstreaklimbo);
    fprintf(file, "PEAK_WINSTREAK_FP:%d\n", *highestwinstreak);
    fprintf(file, "PEAK_WINSTREAK_RANKED:%d\n", *highestwinstreakranked);
    fprintf(file, "PEAK_WINSTREAK_LIMBO:%d\n", *peakwinstreaklimbo);
    fprintf(file, "RANK_TIER:%d\n", *rankTier);

    fclose(file);
}
void getPlayerName(char* name, char* origName) {

    stopSound("songs/menu.mp3");
    playSound("songs/nameSong.mp3", true);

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

    stopSound("songs/nameSong.mp3");
    playSound("songs/menu.mp3", true);
}
void checkElo(int* elo, int* rankInt, int* rankTier, const char* rankedLadder[], int maxRank)
{
    int totalRankUps = (*rankInt * 3) + (*rankTier - 1), additionalRankUps = *elo / 100;
    totalRankUps += additionalRankUps;
    *elo %= 100;
    *rankInt = totalRankUps / 3;
    *rankTier = (totalRankUps % 3) + 1;

    if (*rankInt >= maxRank) {
        *rankInt = maxRank - 1;
        *rankTier = 3;
        *elo += (totalRankUps - (maxRank * 3 - 1)) * 100;
        printf("\nRanked up! You are now %s %d!\n", rankedLadder[*rankInt], *rankTier);
    }
    else if (additionalRankUps > 0) {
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
void intro(char* name, char* originalName, bool newUser, int playerLevel, bool prestigable, int HardcoreOn, char* HardcoreState, char* HardcoreMsg, int SpeedrunOn, char* SpeedrunState, char* SpeedrunMsg, int WordTimer, int ASCII, char* ASCIIstate, int SafeOn, char* SafeMsg, char* SafeState, int InsanityOn, char* InsanityMsg, char* InsanityState)
{
    if (strcmp(name, "Player") == 0) {
        getPlayerName(name, originalName);
        newUser = true;
    }

    if (playerLevel >= 5) {
        prestigable = true;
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
    }
    else {
        printf("Welcome back to Typocalypse, %s!\n", name);
    }

}
void gameCountdown(char* categoryName, double customDelay, int wordAmount, char* difficulty, int* WordTimer, int SpeedrunOn, int HardcoreOn, char* HardcoreState, char* SpeedrunState, int timeCountdown, bool trialGamemode, int SafeOn, int InsanityOn, char* SafeState, char* InsanityState, char* songName) {
    printf("\nCATEGORY: %s\n", categoryName);
    wait(customDelay);
    if (trialGamemode == false) {
        printf("WORD AMOUNT: %d\n", wordAmount);
        wait(customDelay);
    }
    printf("DIFFICULTY: %s\n", difficulty);
    wait(customDelay);
    if (SpeedrunOn == 0) {
        *WordTimer = 10;
    }
    else {
        *WordTimer = 5;
    }
    printf("TIME LIMIT FOR A WORD: %d\n\n", *WordTimer);
    wait(customDelay);
    if (SpeedrunOn == 1 || HardcoreOn == 1 || SafeOn == 1 || InsanityOn == 1) {
        printf("MODS:\n\n");
        wait(customDelay);
        printf("SPEEDRUN MODE: %s\n", SpeedrunState);
        wait(customDelay);
        if (!trialGamemode) {
            printf("HARDCORE MODE: %s\n", HardcoreState);
            wait(customDelay);
        }
        printf("SAFE MODE: %s\n", SafeState);
        wait(customDelay);
        printf("INSANITY MODE: %s\n\n", InsanityState);
        wait(customDelay);
    }
    else {
        printf("MODS:\n\n");
        wait(customDelay);
        printf("NONE (toggle in MODS to modify gameplay.)\n\n");
        wait(customDelay);
    }

    printf("SONG NAME: %s\n", songName);
    wait(customDelay);

    for (int i = 0; i < timeCountdown; i++) {
        printf("\r%d seconds before game starting. Make sure you have Caps lock OFF!  ", timeCountdown - i);
        wait(1);
    }

    playSound("songs/start.mp3", false);
    printf("\nGame started! Quickly type the word below in less than %d seconds!\n\n", *WordTimer);
}
void printWords(int usedCount, int wordCount, char* difficulty, int customDelay, bool used[250], char words[250][50], char* input, bool* overtime, int mistakes, bool* hardcoreDeath, int HardcoreOn, int ASCII, double rankedpb, int coins, int experience, int playerLevel, int elo, char* rank, char* name, int prestige, double pb, int trialpb, int winstreak, int peakwinstreak, int winstreakrank, int peakwinstreakrank, int rankTier, bool trialGamemode, int WordTimer, bool rankedGamemode, int SpeedrunOn, int rankInt, int eloGained, const char** rankedLadder, int maxRank, bool freeplayMode, bool customMode, bool safe, bool insanity, bool limboMode, double* limbopb, int* winstreaklimbo, int* peakwinstreaklimbo, int wordAmount, int rankedwordCount, int customWordCount)
{
    int targetWordCount = wordCount; 

    if (rankedGamemode) {
        limboMode = false;
        freeplayMode = false;
        customMode = false;
        trialGamemode = false;
        targetWordCount = rankedwordCount;
    }
    else if (limboMode) {
        rankedGamemode = false;
        freeplayMode = false;
        customMode = false;
        trialGamemode = false;
        targetWordCount = wordAmount;
    }
    else if (freeplayMode) {
        rankedGamemode = false;
        limboMode = false;
        customMode = false;
        trialGamemode = false;
        targetWordCount = wordAmount;
    }
    else if (customMode) {
        rankedGamemode = false;
        limboMode = false;
        freeplayMode = false;
        trialGamemode = false;
        targetWordCount = customWordCount;
    }
    else if (trialGamemode) {
        rankedGamemode = false;
        limboMode = false;
        freeplayMode = false;
        customMode = false;
    }

    system("cls");
    DWORD start = GetTickCount64();
    *overtime = false;
    *hardcoreDeath = false;

    if (!trialGamemode) {
        for (int i = 0; i < wordCount; i++) {
            used[i] = false;
        }
    }

    int wordsCompleted = 0;

    while ((trialGamemode) || (wordsCompleted < targetWordCount)) {
        words[wordCount][sizeof(words[wordCount]) - 1] = '\0';
        int index = 0;

        if (trialGamemode) {
            wait(0.25);
            index = rand() % wordCount;
            wait(0.25);
        }
        else {
            do {
                wait(0.25);
                index = rand() % wordCount;
            } while (used[index] && wordsCompleted < targetWordCount);
            wait(0.25);
        }


        bool isDecoy = false;
        if (!limboMode && insanity && (rand() % 3 == 0)) {
            isDecoy = true;
            printf("\n\033[1;31m%s\033[0m\n", words[index]);
            DWORD decoyStart = GetTickCount64();
            DWORD timeout = decoyStart + 3000;
            bool typedSomething = false;
            input[0] = '\0';
            while (GetTickCount64() < timeout) {
                if (_kbhit()) {
                    scanf("%49s", input);
                    typedSomething = true;
                    break;
                }
                wait(0.05);
            }
            system("cls");
            if (typedSomething && strcmp(input, words[index]) == 0) {
                printf("\n\033[1;31mDECOY!\033[0m\n");
                playSound("songs/wrong.mp3", false);
                mistakes++;
                if (HardcoreOn == 1) {
                    *hardcoreDeath = true;
                    break;
                }
                if (trialGamemode) {
                    break;
                }
            }
            continue;
        }

        if (limboMode && insanity && (rand() % 3 == 0)) {
            isDecoy = true;
            printf("\n\033[1;31m%s\033[0m\n", words[index]);
            DWORD decoyStart = GetTickCount64();
            DWORD decoyEnd = decoyStart + 1000;

            while (GetTickCount64() < decoyEnd) {
                wait(0.05);
            }

            system("cls");
            printf("Type the word: ");

            DWORD timeLimit = decoyStart + (DWORD)WordTimer * 1000;
            input[0] = '\0';
            bool typedSomething = false;

            while (GetTickCount64() < timeLimit && !typedSomething) {
                if (_kbhit()) {
                    scanf("%49s", input);
                    typedSomething = true;
                    break;
                }
                wait(0.05);
            }

            if (typedSomething && strcmp(input, words[index]) == 0) {
                printf("\n\033[1;31mDECOY!\033[0m\n");
                playSound("wrong.mp3", false);
                mistakes++;
                if (HardcoreOn == 1) {
                    *hardcoreDeath = true;
                    break;
                }
                if (trialGamemode) {
                    break;
                }
            }
            continue;
        }

        printf("%s\n", words[index]);

        if (limboMode) {
            DWORD wordStart = GetTickCount64();
            DWORD wordDisplayEnd = wordStart + 250;
            DWORD timeLimit = wordStart + (DWORD)WordTimer * 1000;

            while (GetTickCount64() < wordDisplayEnd) {
                wait(0.05);
            }

            system("cls");
            printf("Type the word: ");

            input[0] = '\0';
            bool inputReceived = false;

            while (GetTickCount64() < timeLimit && !inputReceived) {
                if (_kbhit()) {
                    scanf("%49s", input);
                    inputReceived = true;
                    break;
                }
                wait(0.05);
            }

            if (GetTickCount64() >= timeLimit) {
                *overtime = true;
                break;
            }

            if (!inputReceived || strcmp(input, words[index]) != 0) {
                mistakes++;
                playSound("songs/wrong.mp3", false);
                if (HardcoreOn == 1) {
                    *hardcoreDeath = true;
                    break;
                }
                if (trialGamemode) {
                    break;
                }
            }

            if (!trialGamemode) {
                used[index] = true;
            }
            wordsCompleted++;
            wait(0.1);
        }
        else {
            DWORD countdownStart = GetTickCount64();
            scanf("%49s", input);
            DWORD countdownEnd = GetTickCount64();

            if ((countdownEnd - countdownStart) >= (DWORD)WordTimer * 1000) {
                *overtime = true;
                break;
            }

            system("cls");

            if (strcmp(input, words[index]) != 0) {
                mistakes++;
                playSound("songs/wrong.mp3", false);
                if (HardcoreOn == 1) {
                    *hardcoreDeath = true;
                    break;
                }
                if (trialGamemode) {
                    break;
                }
            }

            if (!trialGamemode) {
                used[index] = true;
            }
            wordsCompleted++;
            wait(0.1);
        }
    }

    DWORD end = GetTickCount64();
    DWORD elapsed = end - start;

    if (ASCII == 1) {
        puts("  .oooooo.                                   oooo                        o8o                       ");
        puts(" d8P'  `Y8b                                  `888                        `\"'                       ");
        puts("888           .ooooo.  ooo. .oo.    .ooooo.   888  oooo  oooo   .oooo.o oooo   .ooooo.  ooo. .oo. ");
        puts("888          d88' `88b `888P\"Y88b  d88' `\"Y8  888  `888  `888  d88(  \"8 `888  d88' `88b `888P\"Y88b");
        puts("888          888   888  888   888  888        888   888   888  `\"Y88b.   888  888   888  888   888 ");
        puts("`88b    ooo  888   888  888   888  888   .o8  888   888   888  o.  )88b  888  888   888  888   888 ");
        puts(" `Y8bood8P'  `Y8bod8P' o888o o888o `Y8bod8P' o888o  `V88V\"V8P' 8\"\"888P' o888o `Y8bod8P' o888o o888o\n");
    }
    else {
        puts("\n\nCONCLUSION\n\n");
    }

    if (safe) {
        printf("Safe Mode is ON, no ELO or EXP will be granted for this session.\n");
    }

    printf("Game concluded, here are your stats:\n");

    double accuracy = (wordsCompleted > 0) ? (100.0 * (wordsCompleted - mistakes) / wordsCompleted) : 0.0;

    if (trialGamemode) {
        playSound("songs/fail.mp3", false);
        printf("\nTotal words: %d", wordsCompleted);

        if (*overtime || mistakes > 0 || *hardcoreDeath) {
            char reason[100];
            if (*overtime) {
                strcpy(reason, "You took longer than the allowed time to write a word!");
            }
            else {
                strcpy(reason, "You made a mistake!");
            }
            printf("\nGame ended: %s", reason);
        }
        else {
            printf("\nCongratulations! You completed all words successfully!");
        }

        if (wordsCompleted > trialpb && !safe) {
            printf("\nWords completed: %d (NEW PERSONAL BEST!)\n", wordsCompleted);
            trialpb = wordsCompleted;
            saveData(&coins, &experience, &playerLevel, &elo, rank, name, &prestige, &pb, &trialpb, &rankedpb, &winstreak, &winstreakrank, &peakwinstreak, &peakwinstreakrank, &rankTier, limbopb, winstreaklimbo, peakwinstreaklimbo);
        }
        else {
            printf("\nWords completed: %d\n", wordsCompleted);
        }
        printf("Current personal best: %d words", trialpb);
    }
    else {
        printf("\nTotal mistakes: %d\nAccuracy: %.2f%%\n", mistakes, accuracy);
        printf("Elapsed time: %.2f seconds", elapsed / 1000.0);

        if (mistakes == 0 && *overtime == false && *hardcoreDeath == false) {
            bool isNewPB = false;

            if (rankedGamemode && !safe) {
                if (rankedpb == 0.000000 || elapsed < rankedpb) {
                    printf(" (NEW PERSONAL BEST!)\n");
                    rankedpb = elapsed;
                    isNewPB = true;
                    saveData(&coins, &experience, &playerLevel, &elo, rank, name, &prestige, &pb, &trialpb, &rankedpb, &winstreak, &winstreakrank, &peakwinstreak, &peakwinstreakrank, &rankTier, limbopb, winstreaklimbo, peakwinstreaklimbo);
                }
                else {
                    printf("\n");
                }
                printf("Current personal best: %.2f seconds", rankedpb / 1000.0);
            }
            else if (freeplayMode && !safe) {
                if (pb == 0.000000 || elapsed < pb) {
                    printf(" (NEW PERSONAL BEST!)\n");
                    pb = elapsed;
                    isNewPB = true;
                    saveData(&coins, &experience, &playerLevel, &elo, rank, name, &prestige, &pb, &trialpb, &rankedpb, &winstreak, &winstreakrank, &peakwinstreak, &peakwinstreakrank, &rankTier, limbopb, winstreaklimbo, peakwinstreaklimbo);
                }
                else {
                    printf("\n");
                }
                printf("Current personal best: %.2f seconds", pb / 1000.0);
            }
            else if (limboMode && !safe) {
                if (*limbopb == 0.000000 || elapsed < *limbopb) {
                    printf(" (NEW PERSONAL BEST!)\n");
                    *limbopb = elapsed;
                    isNewPB = true;
                    saveData(&coins, &experience, &playerLevel, &elo, rank, name, &prestige, &pb, &trialpb, &rankedpb, &winstreak, &winstreakrank, &peakwinstreak, &peakwinstreakrank, &rankTier, limbopb, winstreaklimbo, peakwinstreaklimbo);
                }
                else {
                    printf("\n");
                }
                printf("Current personal best: %.2f seconds", *limbopb / 1000.0);
            }
            else if (customMode) {
                printf("\n");
            }
        }
        else {
            printf("\n");
            if (rankedGamemode && rankedpb > 0) {
                printf("Current personal best: %.2f seconds", rankedpb / 1000.0);
            }
            else if (freeplayMode && pb > 0) {
                printf("Current personal best: %.2f seconds", pb / 1000.0);
            }
            else if (limboMode && *limbopb > 0) {
                printf("Current personal best: %.2f seconds", *limbopb / 1000.0);
            }
        }

        if (rankedGamemode) {
            int eloChange = (targetWordCount - (mistakes * 3));
            double requirement = 0.7 * targetWordCount;
            int eloLost = eloChange / 2;

            if (eloChange >= requirement && !*overtime && !*hardcoreDeath) {
                printf("\nGame status: WIN");
                playSound("songs/win.mp3", false);

                if (!safe) {
                    winstreakrank++;

                    int expGained = wordsCompleted * 10;
                    int finalEloGained = eloChange;

                    if (SpeedrunOn == 1) {
                        expGained += 50;
                        finalEloGained += 10;
                    }
                    if (HardcoreOn == 1) {
                        expGained += 50;
                        finalEloGained += 10;
                    }

                    experience += expGained;
                    elo += finalEloGained;

                    printf("\nELO gained: %d", finalEloGained);
                    if (SpeedrunOn == 1 && HardcoreOn == 1) {
                        printf(" (+20 Speedrun Mode + Hardcore Mode)");
                    }
                    else if (SpeedrunOn == 1) {
                        printf(" (+10 Speedrun Mode)");
                    }
                    else if (HardcoreOn == 1) {
                        printf(" (+10 Hardcore Mode)");
                    }

                    printf("\nEXP gained: %d", expGained);
                    if (SpeedrunOn == 1 && HardcoreOn == 1) {
                        printf(" (+100 Speedrun Mode + Hardcore Mode)");
                    }
                    else if (SpeedrunOn == 1) {
                        printf(" (+50 Speedrun Mode)");
                    }
                    else if (HardcoreOn == 1) {
                        printf(" (+50 Hardcore Mode)");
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
                playSound("songs/fail.mp3", false);
                if (!safe) {
                    int expGained = wordsCompleted * 5;
                    int finalEloLost = eloLost;

                    if (SpeedrunOn == 1) {
                        expGained -= 50;
                        finalEloLost += 10;
                    }
                    if (HardcoreOn == 1) {
                        expGained -= 50;
                        finalEloLost += 10;
                    }

                    experience += expGained;
                    if ((elo - finalEloLost) < 0) {
                        elo = 0;
                    }
                    else {
                        elo -= finalEloLost;
                    }

                    winstreakrank = 0;

                    printf("\nELO lost: %d", -finalEloLost);
                    printf("\nEXP gained: %d", expGained);
                }

                printf("\nCurrent Ranked winstreak: %d", winstreakrank);
                printf("\nHighest Ranked winstreak: %d", peakwinstreakrank);
            }

            checkElo(&elo, &rankInt, &rankTier, rankedLadder, maxRank);
            printf("\nCurrent rank: %s %d | %d/100ELO\n\n", rankedLadder[rankInt], rankTier, elo);
            saveData(&coins, &experience, &playerLevel, &elo, rankedLadder[rankInt], name, &prestige, &pb, &trialpb, &rankedpb, &winstreak, &winstreakrank, &peakwinstreak, &peakwinstreakrank, &rankTier, limbopb, winstreaklimbo, peakwinstreaklimbo);
        }
        else if (freeplayMode) {
            int theoreticalEloGained = (targetWordCount - (mistakes * 3));
            double requirement = 0.7 * targetWordCount;

            if (theoreticalEloGained >= requirement && !*overtime && !*hardcoreDeath) {
                printf("\nGame status: WIN");
                playSound("songs/win.mp3", false);
                if (!safe) {
                    winstreak++;

                    int expGained = wordsCompleted * 10;
                    int finalTheoreticalElo = theoreticalEloGained;

                    if (SpeedrunOn == 1) {
                        expGained += 50;
                        finalTheoreticalElo += 10;
                    }
                    if (HardcoreOn == 1) {
                        expGained += 50;
                        finalTheoreticalElo += 10;
                    }

                    experience += expGained;

                    printf("\nTheoretical ELO gain: %d", finalTheoreticalElo);
                    printf("\nEXP gained: %d", expGained);
                }

                printf("\nCurrent winstreak: %d", winstreak);
                if (peakwinstreak < winstreak) {
                    peakwinstreak = winstreak;
                }
                printf("\nHighest winstreak: %d", peakwinstreak);
                checkLvl(&playerLevel, &experience);
            }
            else {
                printf("\nGame status: LOSS");
                playSound("songs/fail.mp3", false);
                if (!safe) {
                    winstreak = 0;

                    int expGained = wordsCompleted * 5;
                    int theoreticalEloLost = theoreticalEloGained / 2;

                    if (SpeedrunOn == 1) {
                        expGained -= 50;
                        theoreticalEloLost += 10;
                    }
                    if (HardcoreOn == 1) {
                        expGained -= 50;
                        theoreticalEloLost += 10;
                    }

                    experience += expGained;

                    printf("\nTheoretical ELO loss: %d", -theoreticalEloLost);
                    printf("\nEXP gained: %d", expGained);
                }

                printf("\nCurrent winstreak: %d", winstreak);
                printf("\nHighest winstreak: %d", peakwinstreak);
                checkLvl(&playerLevel, &experience);
            }
            saveData(&coins, &experience, &playerLevel, &elo, rank, name, &prestige, &pb, &trialpb, &rankedpb, &winstreak, &winstreakrank, &peakwinstreak, &peakwinstreakrank, &rankTier, limbopb, winstreaklimbo, peakwinstreaklimbo);
        }
        else if (limboMode) {
            int theoreticalEloGained = (targetWordCount - (mistakes * 3));
            double requirement = 0.7 * targetWordCount;

            if (theoreticalEloGained >= requirement && !*overtime && !*hardcoreDeath) {
                printf("\nGame status: WIN");
                playSound("songs/win.mp3", false);
                if (!safe) {
                    (*winstreaklimbo)++;

                    int expGained = wordsCompleted * 10;

                    if (SpeedrunOn == 1) {
                        expGained += 50;
                    }
                    if (HardcoreOn == 1) {
                        expGained += 50;
                    }

                    experience += expGained;

                    printf("\nEXP gained: %d", expGained);
                }

                printf("\nCurrent Limbo winstreak: %d", *winstreaklimbo);
                if (*peakwinstreaklimbo < *winstreaklimbo) {
                    *peakwinstreaklimbo = *winstreaklimbo;
                }
                printf("\nHighest Limbo winstreak: %d", *peakwinstreaklimbo);
                checkLvl(&playerLevel, &experience);
            }
            else {
                printf("\nGame status: LOSS");
                playSound("songs/fail.mp3", false);
                if (!safe) {
                    *winstreaklimbo = 0;

                    int expGained = wordsCompleted * 5;

                    if (SpeedrunOn == 1) {
                        expGained -= 50;
                    }
                    if (HardcoreOn == 1) {
                        expGained -= 50;
                    }

                    experience += expGained;

                    printf("\nEXP gained: %d", expGained);
                }

                printf("\nCurrent Limbo winstreak: %d", *winstreaklimbo);
                printf("\nHighest Limbo winstreak: %d", *peakwinstreaklimbo);
                checkLvl(&playerLevel, &experience);
            }
            saveData(&coins, &experience, &playerLevel, &elo, rank, name, &prestige, &pb, &trialpb, &rankedpb, &winstreak, &winstreakrank, &peakwinstreak, &peakwinstreakrank, &rankTier, limbopb, winstreaklimbo, peakwinstreaklimbo);
        }
        else if (customMode) {
            printf("\nNo EXP or ELO gained in CUSTOM mode!");
        }
    }

    if (wordsCompleted > 0) {
        DWORD avgTime = elapsed / wordsCompleted;
        printf("\nAverage time for 1 word: %.2f seconds\n", avgTime / 1000.0);
    }
    else {
        printf("\nAverage time for 1 word: %.2f seconds\n", elapsed / 1000.0);
    }

    puts("\nExiting back to menu!");
    trimNewline(input);
    clear();
}
void loseGame(bool overtime, char* reason, int mistakes, int HardcoreOn, bool trialGamemode) {
    printf("\nGame status: LOSS");
    playSound("songs/fail.mp3", false);
    if (overtime) {
        strcpy(reason, "You took longer than the allowed time to write a word!");
    }
    else if (HardcoreOn == 0 && mistakes > 0) {
        if (trialGamemode = true) {
            strcpy(reason, "You made a mistake!");
        }
        else {
            strcpy(reason, "You made too many mistakes!");
        }
    }
    else if (HardcoreOn == 1 && mistakes > 0) {
        strcpy(reason, "You made a mistake in Hardcore Mode!");
    }

    printf("\nLoss reasoning: %s", reason);
    clear();
}
void toggleOff(int* value, char* valueName, int* SpeedrunOn, int* HardcoreOn, char* speedrunState, char* hardcoreState, bool speed, bool hard, double* customDelay, int* wordAmount, int* timeCountdown, int* ASCII, int* SafeOn, int* InsanityOn, bool safe, bool insane, char* safeState, char* insanityState) {
    printf("Successfully toggled %s off. To toggle back on, go to settings and repeat the setting.\n\n", valueName);
    *value = 0;

    if (speed) {
        strcpy(speedrunState, "OFF");
    }
    else if (hard) {
        strcpy(hardcoreState, "OFF");
    }
    else if (safe) {
        strcpy(safeState, "OFF");
    }
    else if (insane) {
        strcpy(insanityState, "OFF");
    }

    speed = false;
    hard = false;
    safe = false;
    insane = false;
    saveSettings(customDelay, wordAmount, timeCountdown, ASCII, SpeedrunOn, HardcoreOn, SafeOn, InsanityOn);
}
void toggleOn(int* value, char* valueName, int* SpeedrunOn, int* HardcoreOn, char* speedrunState, char* hardcoreState, bool speed, bool hard, double* customDelay, int* wordAmount, int* timeCountdown, int* ASCII, int* SafeOn, int* InsanityOn, bool safe, bool insane, char* safeState, char* insanityState) {
    printf("Successfully toggled %s on. To toggle back off, go to settings and repeat the setting.\n\n", valueName);
    *value = 1;

    if (speed) {
        strcpy(speedrunState, "ON");
        speed = true;
    }
    else if (hard) {
        strcpy(hardcoreState, "ON");
        hard = true;
    }
    else if (safe) {
        strcpy(safeState, "ON");
        safe = true;
    }
    else if (insane) {
        insane = true;
        strcpy(insanityState, "ON");
    }
    saveSettings(customDelay, wordAmount, timeCountdown, ASCII, SpeedrunOn, HardcoreOn, SafeOn, InsanityOn);
}
void trimNewline(char* userChoice) {
    size_t len = strlen(userChoice);
    if (len > 0 && userChoice[len - 1] == '\n') {
        userChoice[len - 1] = '\0';
    }
}
void NevimJakTohleNazvat(int HardcoreOn, int SpeedrunOn, int WordTimer, int SafeOn, int InsanityOn, char* HardcoreState, char* HardcoreMsg, char* SpeedrunState, char* SpeedrunMsg, char* SafeState, char* SafeMsg, char* InsanityState, char* InsanityMsg) {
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

    if (SafeOn == 0) {
        (strcpy(SafeState, "OFF"));
        (strcpy(SafeMsg, "Scared to lose ELO? Turn on Safe Mode to stop gaining ELO and EXP in all modes."));
    }
    else {
        (strcpy(SafeState, "ON"));
        (strcpy(SafeMsg, "Want to earn ELO and EXP? Turn off Safe Mode to start gaining ELO and EXP in all modes."));
    }

    if (InsanityOn == 0) {
        (strcpy(InsanityState, "OFF"));
        (strcpy(InsanityMsg, "Turn on Insanity Mode to add decoy words that trick you! Decoy words are red and will count as a mistake if you enter it correctly."));
    }
    else {
        (strcpy(InsanityState, "ON"));
        (strcpy(InsanityMsg, "Turn off Insanity Mode to end the madness."));
    }
}

bool initEngine() {
    if (!engineInitialized) {
        if (ma_engine_init(NULL, &engine) != MA_SUCCESS) {
            return false;
        }
        engineInitialized = true;
    }
    return true;
}

void playSound(const char* filename, bool loop) {
    if (!initEngine()) return;

    int slot = -1;
    for (int i = 0; i < MAX_SOUNDS; i++) {
        if (!sounds[i].active) {
            slot = i;
            break;
        }
    }
    if (slot == -1) {
        printf("No free sound slots!\n");
        return;
    }

    if (ma_sound_init_from_file(&engine, filename, 0, NULL, NULL, &sounds[slot].sound) != MA_SUCCESS) {
        printf("Failed to load sound: %s\n", filename);
        return;
    }
    ma_sound_set_looping(&sounds[slot].sound, loop);
    ma_sound_start(&sounds[slot].sound);

    strncpy(sounds[slot].filename, filename, sizeof(sounds[slot].filename));
    sounds[slot].active = true;
}

void stopSound(const char* filename) {
    for (int i = 0; i < MAX_SOUNDS; i++) {
        if (sounds[i].active && strcmp(sounds[i].filename, filename) == 0) {
            ma_sound_stop(&sounds[i].sound);
            ma_sound_uninit(&sounds[i].sound);
            sounds[i].active = false;
            break;
        }
    }
}

void cleanupEngine() {
    for (int i = 0; i < MAX_SOUNDS; i++) {
        if (sounds[i].active) {
            ma_sound_stop(&sounds[i].sound);
            ma_sound_uninit(&sounds[i].sound);
            sounds[i].active = false;
        }
    }
    if (engineInitialized) {
        ma_engine_uninit(&engine);
        engineInitialized = false;
    }
}