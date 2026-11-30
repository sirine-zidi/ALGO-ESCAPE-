
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include "algo_escape.h"
#define ROWS 7
#define COLS 9
#define MAX_CELLS (ROWS * COLS)
#define RESET   "\033[0m"
#define PURPLE  "\033[35m"
#define CYAN    "\033[36m"
#define GREEN   "\033[32m"
#define RED     "\033[31m"
#define YELLOW  "\033[33m"
#define BOLD    "\033[1m"


typedef struct Node {
    int row;
    int col;
    struct Node *next;
} Node;


typedef struct {
    int row;
    int col;
} Position;

typedef struct {
    Position data[MAX_CELLS];
    int front;
    int rear;
} Queue;


char maze[ROWS][COLS + 1] = {
    "#########",
    "#S......#",
    "###.##..#",
    "#...#...#",
    "#.###.#.#",
    "#.....#E#",
    "#########"
};


Node *createNode(int row, int col) {

    Node *newNode = malloc(sizeof(Node));

    if (newNode == NULL) {
        printf(RED "Memory allocation error!\n" RESET);
        exit(EXIT_FAILURE);
    }

    newNode->row = row;
    newNode->col = col;
    newNode->next = NULL;

    return newNode;
}

void addPath(Node **head, int row, int col) {

    Node *newNode = createNode(row, col);

    if (*head == NULL) {
        *head = newNode;
        return;
    }

    Node *current = *head;

    while (current->next != NULL) {
        current = current->next;
    }

    current->next = newNode;
}


int countPath(Node *head) {

    int count = 0;
    Node *current = head;

    while (current != NULL) {
        count++;
        current = current->next;
    }

    return count;
}


void freePath(Node *head) {

    Node *current = head;

    while (current != NULL) {

        Node *temp = current;
        current = current->next;

        free(temp);
    }
}


char getDirection(Node *previous, Node *current) {

    if (current->row < previous->row)
        return 'N';

    if (current->row > previous->row)
        return 'S';

    if (current->col > previous->col)
        return 'E';

    return 'O';
}


void displayPlayerPath(Node *head) {

    printf(YELLOW "\nYOUR MOVEMENT SEQUENCE: " RESET);

    if (head == NULL || head->next == NULL) {
        printf("(No movements)");
        return;
    }

    Node *previous = head;
    Node *current = head->next;

    while (current != NULL) {

        printf("%c", getDirection(previous, current));

        previous = current;
        current = current->next;
    }

    printf("\n");
}



void initQueue(Queue *q) {
    q->front = 0;
    q->rear = 0;
}

int isQueueEmpty(Queue *q) {
    return q->front == q->rear;
}

void enqueue(Queue *q, int row, int col) {

    if (q->rear < MAX_CELLS) {

        q->data[q->rear].row = row;
        q->data[q->rear].col = col;

        q->rear++;
    }
}

Position dequeue(Queue *q) {
    return q->data[q->front++];
}


void displayMaze(char map[ROWS][COLS + 1],
                 int playerRow, int playerCol) {

    printf("\n");

    for (int i = 0; i < ROWS; i++) {

        for (int j = 0; j < COLS; j++) {

            if (i == playerRow && j == playerCol) {
                printf(CYAN BOLD " P " RESET);
            }

            else if (map[i][j] == '#') {
                printf(PURPLE BOLD "###" RESET);
            }

            else if (map[i][j] == 'S') {
                printf(GREEN BOLD " S " RESET);
            }

            else if (map[i][j] == 'E') {
                printf(YELLOW BOLD " E " RESET);
            }

            else if (map[i][j] == '*') {
                printf(YELLOW BOLD " * " RESET);
            }

            else {
                printf("   ");
            }
        }

        printf("\n");
    }
}


void findPositions(Position *start, Position *end) {

    start->row = -1;
    start->col = -1;

    end->row = -1;
    end->col = -1;

    for (int i = 0; i < ROWS; i++) {

        for (int j = 0; j < COLS; j++) {

            if (maze[i][j] == 'S') {
                start->row = i;
                start->col = j;
            }

            if (maze[i][j] == 'E') {
                end->row = i;
                end->col = j;
            }
        }
    }
}


int isValid(int row, int col,
            int visited[ROWS][COLS]) {

    return row >= 0 && row < ROWS &&
           col >= 0 && col < COLS &&
           maze[row][col] != '#' &&
           !visited[row][col];
}


int BFS(Position start, Position end,
        char path[MAX_CELLS + 1]) {

    int visited[ROWS][COLS] = {0};

    int parentRow[ROWS][COLS];
    int parentCol[ROWS][COLS];

    char moveUsed[ROWS][COLS];

    
    for (int i = 0; i < ROWS; i++) {

        for (int j = 0; j < COLS; j++) {

            parentRow[i][j] = -1;
            parentCol[i][j] = -1;

            moveUsed[i][j] = '\0';
        }
    }

    /* N, S, E, O */
    int dr[] = {-1, 1, 0, 0};
    int dc[] = {0, 0, 1, -1};

    char directions[] = {'N', 'S', 'E', 'O'};

    Queue q;
    initQueue(&q);

    
    enqueue(&q, start.row, start.col);

    visited[start.row][start.col] = 1;

    while (!isQueueEmpty(&q)) {

        Position current = dequeue(&q);

      
        if (current.row == end.row &&
            current.col == end.col) {

            break;
        }

       
        for (int d = 0; d < 4; d++) {

            int nr = current.row + dr[d];
            int nc = current.col + dc[d];

            if (isValid(nr, nc, visited)) {

                visited[nr][nc] = 1;

                parentRow[nr][nc] = current.row;
                parentCol[nr][nc] = current.col;

                moveUsed[nr][nc] = directions[d];

                enqueue(&q, nr, nc);
            }
        }
    }

   
    if (!visited[end.row][end.col]) {
        return -1;
    }

   
    char reversePath[MAX_CELLS];

    int length = 0;

    int row = end.row;
    int col = end.col;

    while (row != start.row || col != start.col) {

        reversePath[length++] = moveUsed[row][col];

        int previousRow = parentRow[row][col];
        int previousCol = parentCol[row][col];

        row = previousRow;
        col = previousCol;
    }

    for (int i = 0; i < length; i++) {

        path[i] = reversePath[length - 1 - i];
    }

    path[length] = '\0';

    return length;
}



void visualizeSolution(Position start, char path[]) {

    char solution[ROWS][COLS + 1];

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            solution[i][j] = maze[i][j];
        }

        solution[i][COLS] = '\0';
    }

    int row = start.row;
    int col = start.col;

    
    for (int i = 0; path[i] != '\0'; i++) {

        if (path[i] == 'N')
            row--;

        else if (path[i] == 'S')
            row++;

        else if (path[i] == 'E')
            col++;

        else if (path[i] == 'O')
            col--;

        if (solution[row][col] != 'E') {
            solution[row][col] = '*';
        }
    }

    printf(CYAN BOLD "\nSHORTEST PATH VISUALIZATION\n" RESET);

    displayMaze(solution, -1, -1);
}



void room3_maze(Player *p) {

    int playerRow = 1;
    int playerCol = 1;

    int moves = 0;
    int abandoned = 0;

    char direction;

    Node *path = NULL;

    Position start;
    Position end;

    char shortestPath[MAX_CELLS + 1];

    findPositions(&start, &end);

    
    addPath(&path, playerRow, playerCol);

    printf("\033[2J\033[H");

    printf(PURPLE BOLD
    "\n====================================================\n"
    "                     ROOM 03\n"
    "                      THE MAZE\n"
    "====================================================\n"
    RESET);

    printf(CYAN
    "\nYou awaken inside a forgotten algorithmic labyrinth.\n"
    "The exit is somewhere beyond these walls.\n"
    "Find your way out!\n"
    RESET);

    printf(YELLOW
    "\nCONTROLS:\n"
    "  W - Move Up\n"
    "  S - Move Down\n"
    "  A - Move Left\n"
    "  D - Move Right\n"
    "  Q - Quit the room\n"
    RESET);

    printf("\nLegend:\n");
    printf(CYAN " P " RESET "Player\n");
    printf(PURPLE "###" RESET "Wall\n");
    printf(GREEN " S " RESET "Start\n");
    printf(YELLOW " E " RESET "Exit\n");
    printf(YELLOW " * " RESET "Shortest path\n");

    
    while (1) {

        displayMaze(maze, playerRow, playerCol);

        printf("\nMoves: %d\n", moves);

        printf(CYAN BOLD "\nYour move: " RESET);

        if (scanf(" %c", &direction) != 1) {
            abandoned = 1;
            break;
        }

        direction = (char)tolower((unsigned char)direction);

        if (direction == 'q') {

            printf(RED "\nYou abandoned the maze...\n" RESET);

            abandoned = 1;
            break;
        }

        int newRow = playerRow;
        int newCol = playerCol;

        switch (direction) {

            case 'w':
                newRow--;
                break;

            case 's':
                newRow++;
                break;

            case 'a':
                newCol--;
                break;

            case 'd':
                newCol++;
                break;

            default:

                printf(RED
                "\nInvalid direction! Use W, A, S or D.\n"
                RESET);

                continue;
        }

        
        if (newRow < 0 || newRow >= ROWS ||
            newCol < 0 || newCol >= COLS ||
            maze[newRow][newCol] == '#') {

            printf(RED "\nA wall blocks your way!\n" RESET);

            continue;
        }

        
        playerRow = newRow;
        playerCol = newCol;

        moves++;

      
        addPath(&path, playerRow, playerCol);

       
        if (maze[playerRow][playerCol] == 'E') {
            break;
        }
    }

   

    printf("\033[2J\033[H");

    if (!abandoned) {

        printf(GREEN BOLD
        "\n====================================================\n"
        "                   MAZE COMPLETED!\n"
        "====================================================\n"
        RESET);

        printf(CYAN
        "\nYou successfully escaped the labyrinth!\n"
        RESET);
    }

    else {

        printf(RED BOLD
        "\n====================================================\n"
        "                   MAZE ABANDONED\n"
        "====================================================\n"
        RESET);
    }

    printf(YELLOW "\nYOUR RESULTS\n" RESET);

    printf("Total moves: %d\n", moves);

    printf("Path positions recorded: %d\n", countPath(path));

    displayPlayerPath(path);

  

    printf(CYAN BOLD
    "\n====================================================\n"
    "             BFS - SHORTEST PATH SEARCH\n"
    "====================================================\n"
    RESET);

    int shortestDistance = BFS(start, end, shortestPath);

    if (shortestDistance == -1) {

        printf(RED "\nNo path exists between S and E!\n" RESET);
    }

    else {

        printf(GREEN "\nSHORTEST PATH FOUND!\n" RESET);

        printf(YELLOW "\nOptimal movement sequence: " RESET);

        printf(CYAN "%s\n" RESET, shortestPath);

        printf("Shortest distance: %d moves\n", shortestDistance);

        printf("\nYour moves: %d\n", moves);

        if (!abandoned) {

            if (moves == shortestDistance) {

                printf(GREEN
                "\nPERFECT! You found a shortest path!\n"
                RESET);
            }

            else {

                printf(YELLOW
                "\nYou used %d extra moves.\n"
                RESET, moves - shortestDistance);
            }
        }

        
        visualizeSolution(start, shortestPath);

        printf(GREEN
        "\n[+] BFS COMPLETED\n"
        "[+] SHORTEST PATH DISPLAYED\n"
        RESET);
    }

    freePath(path);

    printf("\nPress Enter to return...");

    int ch;

   
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }

    if (ch != EOF) {
        getchar();
    }
}


