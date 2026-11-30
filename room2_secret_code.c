#include "algo_escape.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define VIES_DEPART 3
#define MAX_ESSAIS 12


#define RESET   "\033[0m"
#define BOLD    "\033[1m"
#define DIM     "\033[90m"
#define CYAN    "\033[96m"
#define PURPLE  "\033[95m"
#define WHITE   "\033[97m"
#define GREEN   "\033[92m"
#define RED     "\033[91m"
#define YELLOW  "\033[93m"


typedef struct Essai {
    int chiffres[4];
    int bien;
    int mal;
    struct Essai *suivant;
} Essai;

Essai *ajouterEssai(Essai *tete, const int ch[],
                    int bien, int mal) {

    Essai *n = malloc(sizeof(Essai));

    if (n == NULL)
        return tete;

    memcpy(n->chiffres, ch, 4 * sizeof(int));

    n->bien = bien;
    n->mal = mal;
    n->suivant = NULL;

    if (tete == NULL)
        return n;

    Essai *c = tete;

    while (c->suivant != NULL)
        c = c->suivant;

    c->suivant = n;

    return tete;
}

void libererEssais(Essai *tete) {

    while (tete != NULL) {

        Essai *suiv = tete->suivant;

        free(tete);

        tete = suiv;
    }
}

void genererSecret(int secret[]) {

    for (int i = 0; i < 4; i++)
        secret[i] = rand() % 10;
}



void evaluer(const int secret[], const int essai[],
             int *bien, int *mal) {

    int cs[10] = {0};
    int ce[10] = {0};

    *bien = 0;
    *mal = 0;

    for (int i = 0; i < 4; i++) {

        if (secret[i] == essai[i]) {
            (*bien)++;
        }
        else {
            cs[secret[i]]++;
            ce[essai[i]]++;
        }
    }

    for (int d = 0; d < 10; d++) {

        *mal += (cs[d] < ce[d])
                ? cs[d] : ce[d];
    }
}

int pointsMastermind(int essais) {

    if (essais <= 6)
        return 20;

    return 10;
}


int lireEssai(int essai[]) {

    char buf[100];
    int k = 0;

    if (!fgets(buf, sizeof(buf), stdin))
        return -1;

    if (strchr(buf, '\n') == NULL) {

        int c;

        while ((c = getchar()) != '\n' && c != EOF);
    }

    char *debut = buf;

    while (isspace((unsigned char)*debut))
        debut++;

    if (debut[0] == '0' &&
        (debut[1] == '\n' || debut[1] == '\0'))
        return -1;

    for (int i = 0;
         debut[i] != '\0' && debut[i] != '\n';
         i++) {

        if (isspace((unsigned char)debut[i]))
            continue;

        if (!isdigit((unsigned char)debut[i]))
            return 0;

        if (k >= 4)
            return 0;

        essai[k++] = debut[i] - '0';
    }

    return (k == 4) ? 1 : 0;
}



static void afficherEnteteCode(void) {

    clearScreen();

    printSeparator();

    printf(PURPLE BOLD
           "\n                 ROOM 02\n"
           RESET);

    printf(CYAN BOLD
           "               THE SECRET CODE\n"
           RESET);

    printf(DIM
           "          THINK. DECODE. CRACK THE SYSTEM.\n"
           RESET);

    printSeparator();
}

static void afficherReglesCode(void) {

    afficherEnteteCode();

    printf(WHITE
           "\n  MISSION BRIEFING\n"
           "  ------------------------------------------------------------\n"
           "  1. Discover the secret 4-digit code.\n"
           "  2. Each digit is between 0 and 9.\n"
           "  3. Repeated digits are allowed.\n"
           "  4. You have 12 attempts to crack the code.\n"
           "  5. Correctly positioned digits are reported as WELL PLACED.\n"
           "  6. Correct digits in the wrong position are MISPLACED.\n"
           "  7. Type 0 to leave the challenge.\n"
           RESET);

    printf(YELLOW
           "\n  REWARD SYSTEM\n"
           "  ------------------------------------------------------------\n"
           "  20 points : Win in 6 attempts or fewer.\n"
           "  10 points : Win in 7 to 12 attempts.\n"
           "  1 lost life : Fail to discover the code.\n"
           RESET);

    printSeparator();

    pauseScreen();
}

static void afficherSecret(const int secret[]) {

    printf(WHITE "\n  The secret code was: " CYAN BOLD);

    for (int i = 0; i < 4; i++)
        printf("%d ", secret[i]);

    printf(RESET "\n");
}

static void afficherHistorique(Essai *hist) {

    int num = 1;

    for (Essai *e = hist;
         e != NULL;
         e = e->suivant, num++) {

        printf(DIM "  #%02d  " RESET WHITE, num);

        for (int j = 0; j < 4; j++)
            printf("%d ", e->chiffres[j]);

        printf(RESET " -> " GREEN
               "Well placed: %d" RESET
               "   " YELLOW
               "Misplaced: %d\n" RESET,
               e->bien, e->mal);
    }
}


static int jouerManche(Player *p) {

    int secret[4];
    int essai[4];

    int nbEssais = 0;
    int gagne = 0;

    Essai *hist = NULL;

    genererSecret(secret);

    while (nbEssais < MAX_ESSAIS && !gagne) {

        afficherEnteteCode();

        printf(DIM
               "  Find the 4-digit code (digits 0-9).\n"
               "  Repeated digits are allowed.\n"
               RESET);

        printf(WHITE "\n  Attempts: " CYAN
               "%d/%d" RESET
               WHITE "   Lives: " RED "%d" RESET
               WHITE "   Score: " YELLOW "%d\n\n" RESET,
               nbEssais, MAX_ESSAIS,
               p->lives, p->totalScore);

        afficherHistorique(hist);

        printSmallSeparator();

        printf(DIM
               "\n  Enter 4 digits (example: 1234).\n"
               "  Type 0 to leave.\n"
               RESET);

        printf(CYAN "\n  Attempt %d >> " RESET,
               nbEssais + 1);

        int r = lireEssai(essai);

        if (r == -1) {

            libererEssais(hist);

            return -1;
        }

        if (r == 0) {

            printf(RED
                   "\n  Invalid input! Enter exactly 4 digits.\n"
                   RESET);

            pauseScreen();

            continue;
        }

        int bien, mal;

        evaluer(secret, essai, &bien, &mal);

        Essai *ancienneTete = hist;

        hist = ajouterEssai(hist, essai, bien, mal);

        if (hist == ancienneTete &&
            hist != NULL &&
            hist->suivant == NULL) {
            /* Allocation failure is non-fatal. */
        }

        nbEssais++;

        if (bien == 4)
            gagne = 1;
    }

    libererEssais(hist);

    clearScreen();

    printSeparator();

    if (gagne) {

        int pts = pointsMastermind(nbEssais);

        p->totalScore += pts;
        p->xp += pts;
        p->level = 1 + p->xp / 100;

       
        printf(GREEN BOLD
               "\n                 [ CODE CRACKED! ]\n"
               RESET);

        afficherSecret(secret);

        printf(WHITE
               "\n  Attempts used : %d/%d\n",
               nbEssais, MAX_ESSAIS);

        printf(YELLOW
               "  Points earned : +%d\n"
               RESET, pts);

        printf(WHITE
               "  Total score   : %d\n"
               RESET, p->totalScore);

        printSeparator();

        pauseScreen();

        return 1;
    }

    

    p->lives--;

   
    printf(RED BOLD
           "\n               [ CODE NOT CRACKED ]\n"
           RESET);

    afficherSecret(secret);

    printf(RED
           "\n  Lives remaining: %d/%d\n"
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

    printf(YELLOW
           "\n  A new secret code will be generated.\n"
           RESET);

    printSeparator();

    pauseScreen();

    return 0;
}


void room2_secret_code(Player *p) {

    static int graineInitialisee = 0;

    if (p == NULL)
        return;

    if (!graineInitialisee) {

        srand((unsigned int)time(NULL));

        graineInitialisee = 1;
    }

    if (p->lives <= 0)
        p->lives = VIES_DEPART;

    while (1) {

        afficherEnteteCode();

        printf(CYAN "  [01] " WHITE "RETURN\n");
        printf(CYAN "  [02] " WHITE "RULES\n");
        printf(CYAN "  [03] " GREEN "START CHALLENGE\n" RESET);

        printSeparator();

        int choix = readChoice();

        if (choix == 1) {
            return;
        }

        else if (choix == 2) {
            afficherReglesCode();
        }

        else if (choix == 3) {

            while (p->lives > 0) {

                int resultat = jouerManche(p);

                if (resultat == 1 || resultat == -1)
                    return;

                if (p->lives <= 0)
                    return;
            }
        }

        else {

            printf(RED
                   "\n  Invalid selection!\n"
                   RESET);

            pauseScreen();
        }
    }
}
