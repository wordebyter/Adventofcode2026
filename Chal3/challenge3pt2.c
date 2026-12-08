#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define bufSize 1024

int checkSquare(int grid[bufSize][bufSize], int a, int b, int size, int j) {
    int offset;
    if (grid[a][b] == 0) {
        return 0;
    }
    int squares = 0;
    for (offset = 0; offset < size; offset++) { // size = 6; offset = 4
        if (a-offset < 0) {
            continue;
        }
        if (b+offset > j) {
            continue;
        }
        if (a+size-2*offset > j) {
            continue;
        }
        if (a+size-2*offset < 0) {
            continue;
        }
        if (a+size-2*offset < 0) {
            continue;
        }
        if (b+size-offset > j) {
            continue;
        }
        if (b+size > j) {
            continue;
        }
        if (grid[a][b] == 1) {
            if (grid[a+size-offset][b+offset] == 1) {
                if (grid[a-offset][b+size-offset] == 1) {
                    if (grid[a+size-2*offset][b+size] == 1) {
                        squares++;
                    }
                }
            }
        }
    }
    return squares;
}

int main(int argc, char *argv[]) {
    int grid[bufSize][bufSize] = {0};
    FILE *fp = fopen("challenge3.txt", "r");
    char ch;
    int i = 0;
    int j = 0;
    if (fp == NULL) {
        perror("Error opening file");
        return 1;
    }
    // reading in file
    while (ch = fgetc(fp)) {
        if (ch == -1) {
            break;
        }
        if (ch == '#') {
            grid[i][j] = 1;
            i++;
            continue;
        }
        if (ch == '\n') {
            j++;
            i = 0;
            continue;
        }
        i++;
    }
    int m, n;
    for (m=0; m<j; m++) {
        for (n=0; n<j; n++) {
            printf("%d ", grid[n][m]);
            if (n == j-1) {
                printf("\n");
            }
        }
    }

    int a, b;
    int size = 1;
    int squares = 0;
    while (size < j) {
        for (a = 0; a<j; a++) {
            for (b=0; b<j; b++) {
                squares = squares + checkSquare(grid, a, b, size, j);
            }
        }
        size++;
    }
    printf("Squares: %d\n", squares);
    return 0;
    
}