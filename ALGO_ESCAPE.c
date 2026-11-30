#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "algo_escape.h"
#ifdef _WIN32
#include <windows.h>
#endif
#define RESET   "\033[0m"
#define BOLD    "\033[1m"
#define DIM     "\033[90m"
#define CYAN    "\033[96m"
#define PURPLE  "\033[95m"
#define BLUE    "\033[94m"
#define WHITE   "\033[97m"
#define GREEN   "\033[92m"
#define RED     "\033[91m"
#define YELLOW  "\033[93m"
#define MAGENTA "\033[95m"
void enableColors() {
#ifdef _WIN32
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (GetConsoleMode(hOut, &mode))
        SetConsoleMode(hOut, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
#endif
}
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    printf("\033[2J\033[H");
#endif
}

void pauseScreen() {
    printf("\n" DIM "  Press ENTER to continue..." RESET);

    int c;

    while ((c = getchar()) != '\n' && c != EOF);
}

int readChoice() {
    char buffer[100];
    char *end;
    long value;

    printf(CYAN "\n  >> " RESET);

    if (!fgets(buffer, sizeof(buffer), stdin))
        return -1;

    value = strtol(buffer, &end, 10);

    while (isspace((unsigned char)*end))
        end++;

    if (end == buffer || *end != '\0')
        return -1;

    if (value < 0 || value > 100)
        return -1;

    return (int)value;
}

void printSeparator() {
    printf(PURPLE
    "  ============================================================\n"
    RESET);
}

void printSmallSeparator() {
    printf(DIM
    "  ------------------------------------------------------------\n"
    RESET);
}
void printLogo() {

    printf("\n");

    printf(CYAN BOLD
    "     _    _      ____    ___        _____   ____    ____    _    ____  _____\n"
    "    / \\  | |    / ___|  / _ \\      | ____| / ___|  / ___|  / \\  |  _ \\| ____|\n"
    "   / _ \\ | |   | |  _  | | | |     |  _|   \\___ \\ | |     / _ \\ | |_) |  _|\n"
    "  / ___ \\| |___| |_| | | |_| |     | |___   ___) || |___ / ___ \\|  __/| |___\n"
    " /_/   \\_\\_____|\\____|  \\___/      |_____| |____/  \\____/_/   \\_\\_|   |_____|\n"
    RESET);

    printf("\n");

    printf(PURPLE BOLD
    "                  :: " WHITE "A L G O   E S C A P E" PURPLE " ::\n"
    RESET);

    printf(CYAN
    "               THE ALGORITHMIC LABORATORY\n"
    RESET);

    printf("\n");
}
void welcomeScreen() {

    clearScreen();

    printSeparator();

    printLogo();

    printSeparator();

    printf(YELLOW BOLD
    "\n                 THINK. SOLVE. ESCAPE.\n"
    RESET);

    printf(GREEN
    "\n                  [ SYSTEM ONLINE ]\n"
    RESET);

    printf(DIM
    "\n          Five rooms. Five challenges. One mission.\n"
    RESET);

    printf("\n");

    printSmallSeparator();

    printf(CYAN BOLD "\n                MAIN MENU\n\n" RESET);

    printf(WHITE "              [01] " CYAN "START GAME\n");
    printf(WHITE "              [02] " RED "EXIT\n" RESET);

    printSeparator();
}
void performLogin(Player *p) {

    clearScreen();

    printLogo();

    printSeparator();

    printf(BLUE BOLD
    "\n             :: SYSTEM AUTHENTICATION ::\n"
    RESET);

    printf(DIM
    "\n          Establishing secure connection...\n"
    RESET);

    printf(GREEN
    "\n          [ OK ] SYSTEM ONLINE\n"
    "          [ OK ] DATABASE CONNECTED\n"
    "          [ OK ] ACCESS PROTOCOL READY\n"
    RESET);

    printSmallSeparator();

    printf(YELLOW BOLD
    "\n                  IDENTIFY YOURSELF\n"
    RESET);

    printf(CYAN
    "\n          USERNAME " WHITE ">> " RESET);

    if (!fgets(p->username, sizeof(p->username), stdin))
        strcpy(p->username, "PLAYER");

    p->username[strcspn(p->username, "\n")] = '\0';

    if (strlen(p->username) == 0)
        strcpy(p->username, "PLAYER");

    p->level = 1;
    p->xp = 0;
    p->lives = 3;
    p->totalScore = 0;

    printf("\n");

    printf(GREEN BOLD
    "\n          [ ACCESS GRANTED ]\n"
    RESET);

    printf(CYAN
    "\n          Welcome, %s.\n"
    RESET, p->username);

    printf(DIM
    "\n          Your journey begins now.\n"
    RESET);

    printSeparator();

    pauseScreen();
}


/* ==========================================
                XP PROGRESS
   ========================================== */

void printXPBar(int xp) {

    int progress = xp % 100;
    int filled = progress / 10;

    printf(CYAN "  XP PROGRESS  [" RESET);

    for (int i = 0; i < 10; i++) {

        if (i < filled)
            printf(GREEN "#" RESET);

        else
            printf(DIM "-" RESET);
    }

    printf(CYAN "] %d/100\n" RESET, progress);
}

void dashboard(Player p) {

    clearScreen();

    printSeparator();

    printf(CYAN BOLD
    "                     ALGO ESCAPE\n"
    RESET);

    printf(DIM
    "                   PLAYER DASHBOARD\n"
    RESET);

    printSeparator();

    printf("\n");

    printf(WHITE "  PLAYER: " CYAN BOLD "%s\n" RESET,
           p.username);

    printf("\n");

    printf(PURPLE "  LEVEL       " WHITE "%02d\n" RESET,
           p.level);

    printf(BLUE "  EXPERIENCE  " WHITE "%03d XP\n" RESET,
           p.xp);

    printf(YELLOW "  SCORE       " WHITE "%d\n" RESET,
           p.totalScore);

    printf(RED "\n  LIVES       " RESET);

for (int i = 0; i < 3; i++) {

    if (i < p.lives)
        printf(RED "[<3] " RESET);

    else
        printf(DIM "[  ] " RESET);
}
    printf("\n\n");

    printXPBar(p.xp);

    printSeparator();

    printf(CYAN BOLD
    "\n                 MISSION CONTROL\n"
    RESET);

    printSmallSeparator();

    printf("\n");

    printf(CYAN "  [01] " WHITE "ENTER THE LABORATORY\n");
    printf(CYAN "  [02] " WHITE "BATTLE ARENA\n");
    printf(CYAN "  [03] " WHITE "GLOBAL LEADERBOARD\n");
    printf(CYAN "  [04] " WHITE "MY STATISTICS\n");
    printf(CYAN "  [05] " WHITE "ACHIEVEMENTS\n");
    printf(CYAN "  [06] " WHITE "PLAYER PROFILE\n");

    printf(RED "\n  [07] " WHITE "LOG OUT\n" RESET);

    printSeparator();
}

void laboratory(Player *p) {

    int choice;

    do {

        clearScreen();

        printSeparator();

        printf(PURPLE BOLD
        "\n              THE ALGORITHMIC LABORATORY\n"
        RESET);

        printf(DIM
        "                 SELECT YOUR NEXT CHALLENGE\n"
        RESET);

        printSeparator();

        printf("\n");

        printf(CYAN BOLD "   [01] " GREEN "ROOM 01\n" RESET);
        printf(WHITE "        THE NUMBER VAULT\n\n" RESET);

        printf(CYAN BOLD "   [02] " GREEN "ROOM 02\n" RESET);
        printf(WHITE "        THE SECRET CODE\n\n" RESET);

        printf(CYAN BOLD "   [03] " GREEN "ROOM 03\n" RESET);
        printf(WHITE "        THE MAZE\n\n" RESET);

        printf(CYAN BOLD "   [04] " GREEN "ROOM 04\n" RESET);
        printf(WHITE "        THE SORTING MACHINE\n\n" RESET);

        printf(CYAN BOLD "   [05] " GREEN "ROOM 05\n" RESET);
        printf(WHITE "        THE CORRUPTED SYSTEM\n\n" RESET);

        printSmallSeparator();

        printf(DIM "   [00] RETURN TO DASHBOARD\n" RESET);

        printSeparator();

        choice = readChoice();

        if (choice >= 1 && choice <= 5) {

            clearScreen();

            printSeparator();

            printf(PURPLE BOLD
            "\n                  ROOM %02d SELECTED\n"
            RESET, choice);

            printSmallSeparator();

            printf(CYAN
            "\n          Initializing challenge module...\n"
            RESET);

            switch (choice) {

                case 1:
                    room1_vault(p);
                    break;

                case 2:
                    room2_secret_code(p);
                    break;

                case 3:
                    room3_maze(p);
                    break;

                case 4:
                    room4_sorting_machine(p);
                    break;

                case 5:
                    room5_corrupted_system(p);
                    break;
            }

            printSeparator();

            pauseScreen();
        }

        else if (choice != 0) {

            printf(RED "\n  Invalid room selection!\n" RESET);

            pauseScreen();
        }

    } while (choice != 0);
}
#include <time.h>

void genererSecret(int secret[]);
void evaluer(const int secret[], const int essai[],
             int *bien, int *mal);
int lireEssai(int essai[]);

#define MAX_BATTLE_ATTEMPTS 12

static void lireNomJoueur(char nom[], int taille,
                          const char *defaut) {
    printf(CYAN "  Enter player name: " WHITE);

    if (fgets(nom, taille, stdin) == NULL) {
        strcpy(nom, defaut);
        return;
    }

    nom[strcspn(nom, "\n")] = '\0';

    if (nom[0] == '\0')
        strcpy(nom, defaut);
}

static void battleMastermind(void) {

    char joueurs[2][30];

    int secret[4];
    int essai[4];

    int tentatives[2] = {0, 0};

    int joueurActuel;
    int gagnant = -1;

    /* PLAYER REGISTRATION */

    clearScreen();
    printSeparator();

    printf(MAGENTA BOLD
           "\n              BATTLE REGISTRATION\n"
           RESET);

    printf("\n");

    lireNomJoueur(joueurs[0], 30, "PLAYER 1");

    lireNomJoueur(joueurs[1], 30, "PLAYER 2");


    srand((unsigned int)time(NULL));

    genererSecret(secret);


    joueurActuel = rand() % 2;

    while (tentatives[0] < MAX_BATTLE_ATTEMPTS ||
           tentatives[1] < MAX_BATTLE_ATTEMPTS) {

        if (tentatives[joueurActuel] >= MAX_BATTLE_ATTEMPTS) {
            joueurActuel = 1 - joueurActuel;
            continue;
        }

        clearScreen();

        printSeparator();

        printf(MAGENTA BOLD
               "\n                 BATTLE ARENA\n"
               RESET);

        printf(CYAN
               "\n  %s  VS  %s\n"
               RESET,
               joueurs[0], joueurs[1]);

        printSeparator();

        printf(WHITE
               "\n  CURRENT PLAYER: " CYAN BOLD "%s\n"
               RESET,
               joueurs[joueurActuel]);

        printf(WHITE
               "\n  %s: %d/%d attempts\n"
               "  %s: %d/%d attempts\n"
               RESET,
               joueurs[0], tentatives[0], MAX_BATTLE_ATTEMPTS,
               joueurs[1], tentatives[1], MAX_BATTLE_ATTEMPTS);

        printSeparator();

        printf(YELLOW
               "\n  CRACK THE FOUR-DIGIT SECRET CODE!\n"
               RESET);

        printf(DIM
               "\n  Digits: 0-9 (repetitions allowed)\n"
               "  Type 0 to forfeit your turn and leave.\n"
               RESET);

        printf(CYAN "\n  YOUR GUESS >> " RESET);

        int resultat = lireEssai(essai);

       

        if (resultat == -1) {

            gagnant = 1 - joueurActuel;

            break;
        }

    

        if (resultat == 0) {

            printf(RED
                   "\n  INVALID INPUT! Enter exactly 4 digits.\n"
                   RESET);

            pauseScreen();

            continue;
        }

        int bien = 0;
        int mal = 0;

        evaluer(secret, essai, &bien, &mal);

        tentatives[joueurActuel]++;

        printf("\n");

        printf(GREEN
               "  WELL PLACED: %d\n"
               RESET, bien);

        printf(YELLOW
               "  MISPLACED:   %d\n"
               RESET, mal);

   

        if (bien == 4) {

            gagnant = joueurActuel;

            break;
        }

        printf(DIM
               "\n  Passing control to the next player...\n"
               RESET);

        pauseScreen();

        joueurActuel = 1 - joueurActuel;
    }



    clearScreen();

    printSeparator();

    printf(MAGENTA BOLD
           "\n                  BATTLE RESULTS\n"
           RESET);

    printSeparator();

    if (gagnant != -1) {

        printf(GREEN BOLD
               "\n              [ BATTLE WINNER ]\n"
               RESET);

        printf(CYAN BOLD
               "\n              %s\n"
               RESET,
               joueurs[gagnant]);

        printf(WHITE
               "\n  Attempts used: %d\n"
               RESET,
               tentatives[gagnant]);

    } else {

        printf(YELLOW BOLD
               "\n                 [ DRAW ]\n"
               RESET);

        printf(WHITE
               "\n  Neither player cracked the code.\n"
               RESET);
    }

    printf(WHITE "\n  THE SECRET CODE: " CYAN BOLD);

    for (int i = 0; i < 4; i++)
        printf("%d", secret[i]);

    printf(RESET "\n");

    printSeparator();

    printf(DIM
           "\n  Returning to Battle Arena...\n"
           RESET);
}
void battleArena(Player *p) {
    (void)p;

    clearScreen();

    printSeparator();

    printf(MAGENTA BOLD
    "\n                    BATTLE ARENA\n"
    RESET);

    printf(DIM
    "                 CHALLENGE YOUR OPPONENT\n"
    RESET);

    printSeparator();

    printf("\n");

    printf(CYAN "  [01] " WHITE "START A TWO-PLAYER BATTLE\n");
    printf(CYAN "  [02] " WHITE "BATTLE RULES\n");

    printf(DIM "\n  [00] RETURN TO DASHBOARD\n" RESET);

    printSeparator();

    int choice = readChoice();

    switch (choice) {

        case 1:

            battleMastermind();

            break;

        case 2:

            clearScreen();

            printSeparator();

            printf(CYAN BOLD
            "\n                 BATTLE RULES\n"
            RESET);

            printf(WHITE
            "\n  1. Two players enter the arena.\n"
            "  2. Both receive the same secret code.\n"
            "  3. Players alternate their attempts.\n"
            "  4. Each player has 12 attempts.\n"
            "  5. The first to crack the code wins.\n"
            "  6. Starting player is randomized.\n"
            "  7. Typing 0 forfeits the battle.\n"
            RESET);

            printf(GREEN BOLD
            "\n       ONE CHALLENGE. TWO OPERATORS. ONE WINNER.\n"
            RESET);

            printSeparator();

            break;

        case 0:
            return;

        default:

            printf(RED
            "\n  Invalid selection.\n"
            RESET);
    }

    pauseScreen();
}

void leaderboard(Player *p) {
    (void)p;

    clearScreen();

    printSeparator();

    printf(YELLOW BOLD
    "\n                  GLOBAL LEADERBOARD\n"
    RESET);

    printf(DIM
    "                   THE BEST OF THE BEST\n"
    RESET);

    printSeparator();

    printf("\n");

    printf(CYAN BOLD
    "   RANK          PLAYER             XP\n"
    RESET);

    printSmallSeparator();

    printf(GREEN "   #01           CONAN              950\n");
    printf(WHITE "   #02           ALGORITHM          820\n");
    printf("   #03           CODEMASTER         710\n" RESET);

    printf(DIM "\n   Sample leaderboard data.\n" RESET);

    printSeparator();

    pauseScreen();
}

void statistics(Player p) {

    clearScreen();

    printSeparator();

    printf(CYAN BOLD
    "\n                   PLAYER STATISTICS\n"
    RESET);

    printf(DIM
    "                     MISSION PERFORMANCE\n"
    RESET);

    printSeparator();

    printf("\n");

    printf(WHITE "   USERNAME       : %s\n", p.username);
    printf("   LEVEL          : %d\n", p.level);
    printf("   EXPERIENCE     : %d XP\n", p.xp);
    printf("   TOTAL SCORE    : %d\n", p.totalScore);
    printf("   LIVES REMAINING: %d\n" RESET, p.lives);

    printSeparator();

    pauseScreen();
}


void achievements(Player *p) {
    (void)p;
    clearScreen();

    printSeparator();

    printf(PURPLE BOLD
    "\n                    ACHIEVEMENTS\n"
    RESET);

    printf(DIM
    "                     YOUR ACCOMPLISHMENTS\n"
    RESET);

    printSeparator();

    printf("\n");

    printf(GREEN "   [LOCKED] " WHITE "FIRST ESCAPE\n");
    printf(GREEN "   [LOCKED] " WHITE "MASTERMIND\n");
    printf(GREEN "   [LOCKED] " WHITE "MAZE RUNNER\n");
    printf(GREEN "   [LOCKED] " WHITE "SORTING MASTER\n");
    printf(GREEN "   [LOCKED] " WHITE "BUG HUNTER\n");
    printf(GREEN "   [LOCKED] " WHITE "SPEED DEMON\n" RESET);

    printSeparator();

    pauseScreen();
}
void playerProfile(Player p) {
    clearScreen();
    printSeparator();
    printf(CYAN BOLD
    "\n                     PLAYER PROFILE\n"
    RESET);

    printf(DIM
    "                      IDENTITY RECORD\n"
    RESET);

    printSeparator();

    printf("\n");

    printf(PURPLE "   CODENAME: " WHITE "%s\n" RESET,
           p.username);

    printf("\n");

    printf(WHITE "   LEVEL       : %d\n", p.level);
    printf("   XP          : %d\n", p.xp);
    printf("   LIVES       : %d\n", p.lives);
    printf("   TOTAL SCORE : %d\n" RESET, p.totalScore);

    printSeparator();

    pauseScreen();
}


int main() {

    enableColors();

    Player player;

    int choice;

    while (1) {

        welcomeScreen();

        choice = readChoice();

        if (choice == 1) {

            performLogin(&player);

            while (1) {

                dashboard(player);

                choice = readChoice();

                switch (choice) {

                    case 1:
                        laboratory(&player);
                        break;

                    case 2:
                        battleArena(&player);
                        break;

                    case 3:
                        leaderboard(&player);
                        break;

                    case 4:
                        statistics(player);
                        break;

                    case 5:
                        achievements(&player);
                        break;

                    case 6:
                        playerProfile(player);
                        break;

                    case 7:

                        printf(GREEN
                        "\n  Logging out...\n"
                        RESET);

                        pauseScreen();

                        goto logout;

                    default:

                        printf(RED
                        "\n  Invalid choice!\n"
                        RESET);

                        pauseScreen();
                }
            }

            logout:
            continue;
        }

        else if (choice == 2) {

            clearScreen();

            printSeparator();

            printf(PURPLE BOLD
            "\n              THANK YOU FOR PLAYING\n"
            RESET);

            printf(CYAN BOLD
            "\n                    ALGO ESCAPE\n"
            RESET);

            printf(YELLOW
            "\n                 THINK. SOLVE. ESCAPE.\n"
            RESET);

            printSeparator();

            return 0;
        }

        else {

            printf(RED
            "\n  Invalid choice. Try again.\n"
            RESET);

            pauseScreen();
        }
    }

    return 0;
}