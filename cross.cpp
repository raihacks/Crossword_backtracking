#include <stdio.h>
#include <string.h>
#include <conio.h>

#define SIZE 10
#define MAX_WORDS 10

char grid[SIZE][SIZE+1];
char words[MAX_WORDS][SIZE];
int wordCount;


void printGrid() {
    int i;
    for (i = 0; i < SIZE; i++) {
        printf("%s\n", grid[i]);
    }
}

int canPlaceHorizontally(int row, int col, char *word) {
    int len = strlen(word);
    int i;

    if (col + len > SIZE)
        return 0;

    for (i = 0; i < len; i++) {
        if (grid[row][col + i] != '-' && grid[row][col + i] != word[i])
            return 0;
    }

    return 1;
}

int canPlaceVertically(int row, int col, char *word) {
    int len = strlen(word);
    int i;

    if (row + len > SIZE)
        return 0;

    for (i = 0; i < len; i++) {
        if (grid[row + i][col] != '-' && grid[row + i][col] != word[i])
            return 0;
    }

    return 1;
}

void placeHorizontally(int row, int col, char *word, int track[]) {
    int i;
    for (i = 0; i < strlen(word); i++) {
        if (grid[row][col + i] == '-') {
            grid[row][col + i] = word[i];
            track[i] = 1;
        } else {
            track[i] = 0;
        }
    }
}

void unplaceHorizontally(int row, int col, char *word, int track[]) {
    int i;
    for (i = 0; i < strlen(word); i++) {
        if (track[i]) {
            grid[row][col + i] = '-';
        }
    }
}

void placeVertically(int row, int col, char *word, int track[]) {
    int i;
    for (i = 0; i < strlen(word); i++) {
        if (grid[row + i][col] == '-') {
            grid[row + i][col] = word[i];
            track[i] = 1;
        } else {
            track[i] = 0;
        }
    }
}

void unplaceVertically(int row, int col, char *word, int track[]) {
    int i;
    for (i = 0; i < strlen(word); i++) {
        if (track[i]) {
            grid[row + i][col] = '-';
        }
    }
}

int solveCrossword(int index) {
    int i, j;

    if (index == wordCount)
        return 1;

    char *word = words[index];

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (canPlaceHorizontally(i, j, word)) {
                int track[SIZE];
                placeHorizontally(i, j, word, track);
                if (solveCrossword(index + 1))
                    return 1;
                unplaceHorizontally(i, j, word, track);
            }

            if (canPlaceVertically(i, j, word)) {
                int track[SIZE];
                placeVertically(i, j, word, track);
                if (solveCrossword(index + 1))
                    return 1;
                unplaceVertically(i, j, word, track);
            }
        }
    }

    return 0;
}

int main() {
    int i;

    clrscr();

    char tempGrid[SIZE][SIZE+1] = {
        "+-++++++++",
        "+-++++++++",
        "+-++++++++",
        "+-----++++",
        "+-+++-++++",
        "+-+++-++++",
        "+++++-++++",
        "++------++",
        "+++++-++++",
        "+++++-++++"
    };

    for (i = 0; i < SIZE; i++) {
        strcpy(grid[i], tempGrid[i]);
    }

    wordCount = 5;
    strcpy(words[0], "JUMP");
    strcpy(words[1], "RUN");
    strcpy(words[2], "WRITE");
    strcpy(words[3], "EAT");
    strcpy(words[4], "SLEEP");

    if (solveCrossword(0)) {
        printf("Crossword solved:\n");
        printGrid();
    } else {
        printf("No solution exists.\n");
    }

    printf("\nPress any key to exit...");
    getch(); // Use getchar() if you're using GCC
    return 0;
}
