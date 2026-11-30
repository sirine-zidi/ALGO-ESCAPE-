
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "algo_escape.h"
#define MAX_NUMBERS 10
#define MAX_OPERATIONS 100
#define CYAN    "\033[96m"
#define PURPLE  "\033[95m"
#define GREEN   "\033[92m"
#define RED     "\033[91m"
#define YELLOW  "\033[93m"
#define WHITE   "\033[97m"
#define RESET   "\033[0m"

typedef struct {
    int a, b, result;
    char op;
} Operation;


typedef struct {
    Operation data[MAX_OPERATIONS];
    int top;
} Stack;

void initStack(Stack *s) {
    s->top = -1;
}

int isEmpty(Stack *s) {
    return s->top == -1;
}

int push(Stack *s, Operation op) {
    if (s->top == MAX_OPERATIONS - 1)
        return 0;

    s->data[++s->top] = op;
    return 1;
}

Operation pop(Stack *s) {
    return s->data[s->top--];
}


int readInt(void) {
    char line[100];
    int value;

    if (fgets(line, sizeof(line), stdin) == NULL)
        return -1;

    if (sscanf(line, "%d", &value) != 1)
        return -1;

    return value;
}


void displayRoom(int numbers[], int count, int target, int score) {
    printf("\033[2J\033[H");

    printf(CYAN);
    printf("====================================================\n");
    printf("              ALGO ESCAPE - ROOM 01                 \n");
    printf("                  NUMBER VAULT                      \n");
    printf("====================================================\n");
    printf(RESET);

    printf(PURPLE " TARGET: %d\n" RESET, target);
    printf(YELLOW " SCORE: %d\n\n" RESET, score);

    printf(WHITE " AVAILABLE NUMBERS:\n\n" RESET);

    for (int i = 0; i < count; i++) {
        printf("   [%d] %d\n", i + 1, numbers[i]);
    }

    printf("\n");
    printf(CYAN "----------------------------------------------------\n" RESET);
    printf(" 1. Combine two numbers\n");
    printf(" 2. Undo last operation\n");
    printf(" 3. Request hint\n");
    printf(" 4. Give up / return\n");
    printf(CYAN "----------------------------------------------------\n" RESET);
}


void removeNumber(int numbers[], int *count, int index) {
    for (int i = index; i < *count - 1; i++) {
        numbers[i] = numbers[i + 1];
    }

    (*count)--;
}


int solve(int numbers[], int count, int target) {
    if (count == 1)
        return numbers[0] == target;

    for (int i = 0; i < count; i++) {
        for (int j = i + 1; j < count; j++) {

            int a = numbers[i];
            int b = numbers[j];

            int rest[MAX_NUMBERS];
            int k = 0;

            for (int x = 0; x < count; x++) {
                if (x != i && x != j)
                    rest[k++] = numbers[x];
            }

            int results[6];
            int r = 0;

            results[r++] = a + b;
            results[r++] = a * b;
            results[r++] = a - b;
            results[r++] = b - a;

            if (b != 0 && a % b == 0)
                results[r++] = a / b;

            if (a != 0 && b % a == 0)
                results[r++] = b / a;

            for (int x = 0; x < r; x++) {
                rest[k] = results[x];

                if (solve(rest, k + 1, target))
                    return 1;
            }
        }
    }

    return 0;
}


void room1_vault(Player *p){
    int numbers[MAX_NUMBERS] = {2, 3, 4, 6};
    int count = 4;
    int target = 24;
    int score = 100;
    int choice;

    Stack history;
    initStack(&history);

    while (1) {
        displayRoom(numbers, count, target, score);

        if (count == 1 && numbers[0] == target) {
            printf(GREEN "\n ACCESS GRANTED!\n" RESET);
            printf(GREEN " YOU SOLVED THE NUMBER VAULT!\n" RESET);
            printf(YELLOW " FINAL SCORE: %d\n" RESET, score);

            printf("\nPress Enter to return...");
            getchar();
            return;
        }

        printf("\nChoose an action: ");
        choice = readInt();

        if (choice == 1) {
            int i, j;

            if (count < 2) {
                printf(RED "Not enough numbers!\n" RESET);
                getchar();
                continue;
            }

            printf("Choose first number index: ");
            i = readInt();

            printf("Choose second number index: ");
            j = readInt();

            if (i < 1 || i > count ||
                j < 1 || j > count || i == j) {
                printf(RED "Invalid indices!\n" RESET);
                getchar();
                continue;
            }

            i--;
            j--;

            int a = numbers[i];
            int b = numbers[j];
            int result = 0;
            char op;

            printf("\nChoose operation (+ - * /): ");
            char line[100];

            if (fgets(line, sizeof(line), stdin) == NULL)
                continue;

            op = line[0];

            if (op == '+')
                result = a + b;
            else if (op == '-')
                result = a - b;
            else if (op == '*')
                result = a * b;
            else if (op == '/') {
                if (b == 0 || a % b != 0) {
                    printf(RED "Division must be exact!\n" RESET);
                    getchar();
                    continue;
                }

                result = a / b;
            }
            else {
                printf(RED "Invalid operation!\n" RESET);
                getchar();
                continue;
            }

            Operation newOp;
            newOp.a = a;
            newOp.b = b;
            newOp.result = result;
            newOp.op = op;

            if (!push(&history, newOp)) {
                printf(RED "Operation history is full!\n" RESET);
                getchar();
                continue;
            }

            if (i > j) {
                removeNumber(numbers, &count, i);
                removeNumber(numbers, &count, j);
            } else {
                removeNumber(numbers, &count, j);
                removeNumber(numbers, &count, i);
            }

            
            numbers[count++] = result;

            printf(GREEN "\n%d %c %d = %d\n" RESET,
                   a, op, b, result);

            getchar();
        }

        else if (choice == 2) {
            if (isEmpty(&history)) {
                printf(YELLOW "Nothing to undo!\n" RESET);
                getchar();
                continue;
            }

            Operation last = pop(&history);

           
            int found = 0;

            for (int i = 0; i < count; i++) {
                if (numbers[i] == last.result) {
                    removeNumber(numbers, &count, i);
                    found = 1;
                    break;
                }
            }

            if (found) {
                numbers[count++] = last.a;
                numbers[count++] = last.b;

                score -= 2;

                printf(YELLOW "Operation undone!\n" RESET);
            }

            getchar();
        }

        else if (choice == 3) {
            printf(PURPLE "\nHINT: Try combining 4 and 6 first!\n" RESET);
            score -= 10;
            getchar();
        }

        else if (choice == 4) {
            printf(RED "\nYou abandoned the Number Vault.\n" RESET);
            getchar();
            return;
        }

        else {
            printf(RED "Invalid choice. Try again.\n" RESET);
            getchar();
        }
    }
}

