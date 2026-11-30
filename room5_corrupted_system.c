
#include <stdio.h>
#include <stdlib.h>
#include "algo_escape.h"


void clearScreen(void);
void pauseScreen(void);
int readChoice(void);
void printSeparator(void);
void printSmallSeparator(void);


#define RESET   "\033[0m"
#define BOLD    "\033[1m"
#define CYAN    "\033[96m"
#define PURPLE  "\033[95m"
#define GREEN   "\033[92m"
#define RED     "\033[91m"
#define YELLOW  "\033[93m"
#define WHITE   "\033[97m"
#define DIM     "\033[90m"
typedef struct Node {
    int value;
    struct Node *left;
    struct Node *right;
} Node;


Node *createtreeNode(int value) {
    Node *newNode = malloc(sizeof(Node));

    if (newNode == NULL) {
        printf(RED "\n  Memory allocation failed!\n" RESET);
        return NULL;
    }

    newNode->value = value;
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}


Node *buildTree(void) {
    Node *root = createtreeNode(8);
    if (!root) return NULL;

    root->left = createtreeNode(3);
    root->right = createtreeNode(10);

    if (!root->left || !root->right) goto error;

    root->left->left = createtreeNode(1);
    root->left->right = createtreeNode(6);
    root->right->right = createtreeNode(14);

    if (!root->left->left || !root->left->right ||
        !root->right->right) goto error;

    root->left->right->left = createtreeNode(4);
    root->left->right->right = createtreeNode(7);
    root->right->right->left = createtreeNode(13);

    if (!root->left->right->left ||
        !root->left->right->right ||
        !root->right->right->left) goto error;

    return root;

error:
   
    void freeTree(Node *node);
    freeTree(root);
    return NULL;
}



void inorder(Node *root) {
    if (root == NULL)
        return;

    inorder(root->left);
    printf("%d ", root->value);
    inorder(root->right);
}


int countLeaves(Node *root) {
    if (root == NULL)
        return 0;

    if (root->left == NULL && root->right == NULL)
        return 1;

    return countLeaves(root->left) +
           countLeaves(root->right);
}


int treeHeight(Node *root) {
    if (root == NULL)
        return 0;

    int leftHeight = treeHeight(root->left);
    int rightHeight = treeHeight(root->right);

    return 1 + (leftHeight > rightHeight ?
                leftHeight : rightHeight);
}


void freeTree(Node *root) {
    if (root == NULL)
        return;

    freeTree(root->left);
    freeTree(root->right);
    free(root);
}



void showTree(void) {
    printf(CYAN BOLD
    "\n              CORRUPTED DATA TREE\n\n"
    RESET);

    printf(WHITE
    "                       8\n"
    "                     /   \\\n"
    "                    3     10\n"
    "                   / \\      \\\n"
    "                  1   6      14\n"
    "                     / \\    /\n"
    "                    4   7  13\n"
    RESET);
}

void room5Header(void) {
    clearScreen();

    printSeparator();

    printf(PURPLE BOLD
    "\n              ROOM 05: THE CORRUPTED SYSTEM\n"
    RESET);

    printf(DIM
    "                 SYSTEM RECOVERY PROTOCOL\n"
    RESET);

    printSeparator();
}

void room5Rules(void) {
    room5Header();

    printf(YELLOW BOLD
    "\n                  MISSION OBJECTIVE\n\n"
    RESET);

    printf(WHITE
    "  The central system has been corrupted.\n"
    "  Its binary tree contains important data.\n\n"
    "  You must complete three recovery stages:\n\n"
    CYAN "  [01] " WHITE "Restore the inorder traversal.\n"
    CYAN "  [02] " WHITE "Identify the number of leaf nodes.\n"
    CYAN "  [03] " WHITE "Calculate the tree height.\n\n"
    RESET);

    printf(GREEN
    "  Correct answer: +10 points and +15 XP.\n"
    RESET);

    printf(RED
    "  Incorrect answer: -1 life.\n"
    RESET);

    printf(DIM
    "\n  You must preserve at least one life to continue.\n"
    RESET);

    printSeparator();
    pauseScreen();
}



int askQuestion(const char *question,
                const char *option1,
                const char *option2,
                const char *option3,
                int correctAnswer,
                Player *p,
                int stage) {

    printf(CYAN BOLD "\n  [ STAGE %02d ]\n" RESET, stage);

    printf(WHITE "\n  %s\n\n" RESET, question);

    printf("  [1] %s\n", option1);
    printf("  [2] %s\n", option2);
    printf("  [3] %s\n", option3);

    printf(DIM "\n  Select your answer:" RESET);

    int answer = readChoice();

    if (answer == correctAnswer) {
        printf(GREEN BOLD
        "\n  [ ACCESS RESTORED ] Correct answer!\n"
        RESET);

        p->totalScore += 10;
        p->xp += 15;
        p->level = p->xp / 100 + 1;

        printf(YELLOW "  +10 POINTS   +15 XP\n" RESET);
        return 1;
    }

    printf(RED BOLD
    "\n  [ SYSTEM ERROR ] Incorrect answer!\n"
    RESET);

    p->lives--;

    printf(RED "  -1 LIFE | Remaining lives: %d\n" RESET,
           p->lives);

    return 0;
}


void playCorruptedSystem(Player *p) {
    Node *root = buildTree();

    if (root == NULL) {
        printf(RED "\n  Could not initialize the binary tree.\n" RESET);
        pauseScreen();
        return;
    }

    int completed = 0;

    room5Header();

    printf(YELLOW BOLD
    "\n              [ WARNING: SYSTEM CORRUPTED ]\n"
    RESET);

    printf(WHITE
    "\n  An unknown error has damaged the central database.\n"
    "  Your mission is to restore its binary tree.\n"
    RESET);

    showTree();

    printf(DIM
    "\n  Recovery protocol initiated...\n"
    RESET);

    printSeparator();
    pauseScreen();

   
    room5Header();

    printf(WHITE
    "\n  Which sequence represents the INORDER traversal?\n"
    "  (Left -> Root -> Right)\n"
    RESET);

    showTree();

    completed += askQuestion(
        "Choose the correct sequence:",
        "1 3 4 6 7 8 10 13 14",
        "1 3 6 4 7 8 10 13 14",
        "8 3 1 6 4 7 10 14 13",
        1, p, 1
    );

    if (p->lives <= 0)
        goto gameOver;

    pauseScreen();

    
    room5Header();

    showTree();

    completed += askQuestion(
        "How many LEAF NODES does this tree contain?",
        "3 leaf nodes",
        "4 leaf nodes",
        "5 leaf nodes",
        2, p, 2
    );

    if (p->lives <= 0)
        goto gameOver;

    pauseScreen();

    room5Header();

    showTree();

    completed += askQuestion(
        "What is the HEIGHT of this tree in levels?",
        "3 levels",
        "4 levels",
        "5 levels",
        2, p, 3
    );

    if (p->lives <= 0)
        goto gameOver;

    pauseScreen();

    room5Header();

    printf(GREEN BOLD
    "\n              [ SYSTEM SUCCESSFULLY RESTORED ]\n"
    RESET);

    printf(WHITE
    "\n  Recovery stages completed: %d/3\n"
    "  Points earned: %d\n"
    "  Total score: %d\n"
    "  XP: %d\n"
    "  Lives remaining: %d\n",
    completed, completed * 10,
    p->totalScore, p->xp, p->lives);

    printf(GREEN BOLD
    "\n  Congratulations! You repaired the corrupted system.\n"
    RESET);

    printf(PURPLE BOLD
    "\n             >>> ROOM 05 CLEARED <<<\n"
    RESET);

    printSeparator();

    goto cleanup;

gameOver:
    room5Header();

    printf(RED BOLD
    "\n                [ SYSTEM FAILURE ]\n"
    RESET);

    printf(WHITE
    "\n  You have run out of lives.\n"
    "  Recovery protocol terminated.\n"
    RESET);

    printSeparator();

cleanup:
    freeTree(root);
    pauseScreen();
}



void room5_corrupted_system(Player *p) {
    int choice;

    do {
        room5Header();

        printf(CYAN BOLD
        "\n                  SYSTEM CONTROL\n\n"
        RESET);

        printf(GREEN "  [01] " WHITE "START RECOVERY MISSION\n");
        printf(CYAN  "  [02] " WHITE "MISSION RULES\n");
        printf(RED   "\n  [00] " WHITE "RETURN TO LABORATORY\n" RESET);

        printSeparator();

        choice = readChoice();

        switch (choice) {
            case 1:
                playCorruptedSystem(p);
                break;

            case 2:
                room5Rules();
                break;

            case 0:
                return;

            default:
                printf(RED "\n  Invalid selection!\n" RESET);
                pauseScreen();
        }

    } while (choice != 0);
}
