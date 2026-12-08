#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    FILE *fp = fopen("c2test.txt", "r");
    if (fp == NULL) {
        perror("Error opening file");
        return 1;
    }
    char ch;
    int distance = 0;
    int tot = 0;
    while (ch = fgetc(fp)) {
        if (ch == -1) {
            break;
        }
        tot++;
        distance = tot * 6 - 5;

    }
    printf("Total distance: %d\n", distance);
    return 0;
    
}