
#include "algo_escape.h"
#include <stdio.h>
#include <stdlib.h>

#define VIES_DEPART 3

#define RESET   "\033[0m"
#define BOLD    "\033[1m"
#define DIM     "\033[90m"
#define CYAN    "\033[96m"
#define PURPLE  "\033[95m"
#define WHITE   "\033[97m"
#define GREEN   "\033[92m"
#define RED     "\033[91m"
#define YELLOW  "\033[93m"


int estTrie(const int t[]) {

    for (int i = 0; i < 4; i++) {
        if (t[i] > t[i + 1])
            return 0;
    }

    return 1;
}

void echanger(int t[], int pos) {

    int tmp = t[pos];
    t[pos] = t[pos + 1];
    t[pos + 1] = tmp;
}

int coupAutorise(const int t[], int pos, int nbCoups) {

    if (nbCoups < 2 &&
        (t[pos] == 5 || t[pos + 1] == 5))
        return 0;

    return 1;
}



int pointsTri(int nbCoups) {

    int pts = 20;

    if (nbCoups > 7)
        pts -= 2 * (nbCoups - 7);

    return pts < 0 ? 0 : pts;
}

/* ==========================================
                  DISPLAY
   ========================================== */

void afficherTableauTri(const int t[], int nbCoups) {

    printf(DIM "\n   Index :  ");

    for (int i = 0; i < 5; i++)
        printf("%d    ", i + 1);

    printf(RESET "\n");

    printf(WHITE "   Table : ");

    for (int i = 0; i < 5; i++) {

        if (t[i] == 5 && nbCoups < 2)
            printf(" " RED BOLD "[%d]" RESET WHITE " ", t[i]);
        else
            printf(" " CYAN BOLD "[%d]" RESET WHITE " ", t[i]);
    }

    printf(RESET "\n");

    if (nbCoups < 2)
        printf(RED
               "\n   Number 5 is LOCKED during the first 2 moves.\n"
               RESET);
}

void afficherEnteteTri(void) {

    clearScreen();

    printSeparator();

    printf(PURPLE BOLD
           "\n              ROOM 04 : THE SORTING MACHINE\n"
           RESET);

    printf(DIM
           "              Sort the array using adjacent swaps\n"
           RESET);

    printSeparator();
}

void afficherReglesTri(void) {

    afficherEnteteTri();

    printf(CYAN BOLD "\n                     RULES\n" RESET);

    printSmallSeparator();

    printf(WHITE
           "\n  MISSION: Sort [4, 1, 5, 2, 3].\n"
           "\n  1. You can only switch adjacent numbers.\n"
           "  2. The first and last positions are NOT adjacent.\n"
           "  3. Number 5 is locked during the first 2 moves.\n"
           "  4. You start with 20 points.\n"
           "  5. Each move after the 7th costs 2 points.\n"
           "  6. When points reach 0, you lose one life.\n"
           "\n  [HINT] Shows a valid solution.\n"
           "  [UNDO] Cancels your last move without penalty.\n"
           RESET);

    printSeparator();

    pauseScreen();
}



void afficherIndiceTri(void) {

    printf(YELLOW BOLD
           "\n  ONE VALID 7-MOVE SOLUTION:\n"
           RESET);

    printf(WHITE
           "\n  Starting array: [4, 1, 5, 2, 3]\n"
           "\n  1. Switch positions 4 and 5\n"
           "  2. Switch positions 1 and 2\n"
           "  3. Switch positions 3 and 4\n"
           "  4. Switch positions 2 and 3\n"
           "  5. Switch positions 4 and 5\n"
           "  6. Switch positions 3 and 4\n"
           "  7. Switch positions 2 and 3\n"
           RESET);

    printf(GREEN
           "\n  Result: [1, 2, 3, 4, 5]\n"
           RESET);

    printf(DIM
           "\n  Follow this sequence from the original array.\n"
           "  If you have made different moves, use UNDO or restart.\n"
           RESET);
}



int partieTri(Player *p) {

    int t[5] = {4, 1, 5, 2, 3};

    
    int coups[20];

    int nbCoups = 0;
    int gagne = 0;

    const char *msg = NULL;

    afficherEnteteTri();

    printf(CYAN BOLD
           "\n                 ORIGINAL TABLE\n"
           RESET);

    afficherTableauTri(t, nbCoups);

    printf(YELLOW "\n  Starting points: 20\n" RESET);

    printSeparator();

    pauseScreen();

    while (1) {

        afficherEnteteTri();

        printf(WHITE "\n  Moves: " CYAN "%d" RESET
               WHITE "    Points: " YELLOW "%d" RESET
               WHITE "    Lives: " RED "%d\n" RESET,
               nbCoups, pointsTri(nbCoups), p->lives);

        afficherTableauTri(t, nbCoups);

        if (msg != NULL) {

            printf(YELLOW "\n  %s\n" RESET, msg);

            msg = NULL;
        }

        printSmallSeparator();

        printf(CYAN "  [01] " WHITE "SWITCH\n");
        printf(CYAN "  [02] " WHITE "HINT\n");
        printf(CYAN "  [03] " WHITE "UNDO\n");
        printf(DIM "  [00] LEAVE GAME\n" RESET);

        int c = readChoice();

        /* LEAVE */

        if (c == 0) {

            return 0;
        }

       

        else if (c == 1) {

            printf(WHITE
                   "\n  Choose two adjacent positions:\n"
                   RESET);

            for (int i = 0; i < 4; i++) {

                printf(CYAN
                       "  [%02d] " WHITE
                       "Position %d <-> %d   (%d <-> %d)\n"
                       RESET,
                       i + 1,
                       i + 1, i + 2,
                       t[i], t[i + 1]);
            }

            printf(DIM "  [00] CANCEL\n" RESET);

            int s = readChoice();

            if (s >= 1 && s <= 4) {

                int pos = s - 1;

                if (!coupAutorise(t, pos, nbCoups)) {

                    msg = "Number 5 is locked during the first 2 moves!";
                }

                else {

                    echanger(t, pos);

                    coups[nbCoups] = pos;

                    nbCoups++;

                    if (estTrie(t)) {

                        gagne = 1;
                        break;
                    }

                    if (pointsTri(nbCoups) <= 0) {

                        gagne = 0;
                        break;
                    }

                    msg = "Switch completed successfully!";
                }
            }

            else if (s != 0) {

                msg = "Invalid position!";
            }
        }

      

        else if (c == 2) {

            afficherEnteteTri();

            afficherIndiceTri();

            printSeparator();

            pauseScreen();
        }

        

        else if (c == 3) {

            if (nbCoups == 0) {

                msg = "Nothing to undo!";
            }

            else {

                nbCoups--;

                echanger(t, coups[nbCoups]);

                msg = "Last move undone successfully!";
            }
        }

        else {

            msg = "Invalid choice!";
        }
    }

    

    afficherEnteteTri();

    if (gagne) {

        int pts = pointsTri(nbCoups);

        p->totalScore += pts;
        p->xp += pts;
        p->level = 1 + p->xp / 100;

        printf(GREEN BOLD
               "\n                 [ TABLE SORTED! ]\n"
               RESET);

        afficherTableauTri(t, nbCoups);

        printf(WHITE
               "\n  Moves completed : %d\n",
               nbCoups);

        printf(YELLOW
               "  Points earned   : +%d\n"
               RESET, pts);

        printf(WHITE
               "  Total score     : %d\n"
               RESET, p->totalScore);
    }

    else {

        p->lives--;

       
        printf(RED BOLD
               "\n                [ CHALLENGE FAILED ]\n"
               RESET);

        printf(WHITE
               "\n  Points reached 0 after %d moves.\n",
               nbCoups);

        printf(RED
               "  Lives remaining : %d/%d\n"
               RESET, p->lives, VIES_DEPART);

        if (p->lives <= 0) {

            printf(RED BOLD
                   "\n                  [ GAME OVER ]\n"
                   RESET);

            p->lives = VIES_DEPART;

           

            printf(DIM
                   "\n  Your lives have been restored to %d.\n"
                   RESET, VIES_DEPART);

            printSeparator();

            pauseScreen();

            return 0;
        }
    }

   

    while (1) {

        printSmallSeparator();

        printf(CYAN "  [01] " WHITE "RETURN\n");
        printf(CYAN "  [02] " WHITE "PLAY AGAIN\n" RESET);

        int c = readChoice();

        if (c == 1)
            return 0;

        if (c == 2)
            return 1;

        printf(RED "\n  Invalid choice!\n" RESET);
    }
}



void room4_sorting_machine(Player *p) {

    if (p == NULL)
        return;

    if (p->lives <= 0)
        p->lives = VIES_DEPART;

    while (1) {

        afficherEnteteTri();

        printf(CYAN "  [01] " WHITE "RETURN\n");
        printf(CYAN "  [02] " WHITE "RULES\n");
        printf(CYAN "  [03] " GREEN "START CHALLENGE\n" RESET);

        printSeparator();

        int choix = readChoice();

        if (choix == 1) {

            return;
        }

        else if (choix == 2) {

            afficherReglesTri();
        }

        else if (choix == 3) {

            while (partieTri(p)) {
                /* Replay when requested */
            }

            return;
        }

        else {

            printf(RED "\n  Invalid choice!\n" RESET);

            pauseScreen();
        }
    }
}
