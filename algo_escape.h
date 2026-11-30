#ifndef ALGO_ESCAPE_H
#define ALGO_ESCAPE_H

typedef struct Player {
    char username[30];
    int level;
    int xp;
    int lives;
    int totalScore;
} Player;


void room1_vault(Player *p);
void room2_secret_code(Player *p);
void room3_maze(Player *p);
void room4_sorting_machine(Player *p);
void room5_corrupted_system(Player *p);
void battleArena(Player *p);
void leaderboard(Player *p);
void achievements(Player *p);


void clearScreen(void);
void pauseScreen(void);
int readChoice(void);
void printSeparator(void);
void printSmallSeparator(void);

#endif