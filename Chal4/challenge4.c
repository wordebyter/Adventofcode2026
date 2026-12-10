#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define bufsize 1024

enum color {RED, ORANGE, YELLOW, GREEN, BLUE, PURPLE};

int compare(char str1[bufsize], char str2[bufsize], int len1, int len2) {
    // printf("line: %d %s", len1, str1);
    // printf("gen: %d %s\n", len2, str2);
    for (int i = 0; i < len1; i++) {
        // printf("%c, %c\n\n", str1[i], str2[i % len2]);
        if (str1[i] == '?') {
            continue;
        }
        if (str1[i] == str2[i % len2]) {
            continue;
        }
        return 0;
    }
    return 1;
}

int solveline(char line[bufsize]) {
    char colors[6] = {'r', 'o', 'y', 'g', 'b', 'v'};
    int len = strlen(line) - 2;
    char generated[bufsize] = {'\0'};
    for (int j = 1; 1; j++) {
        int instructions = 0;
        int k = j;
        int pos = 0;
        while (k > 0) {
            k--;
            generated[pos] = colors[k % 6];
            k = k / 6;
            pos++;
            instructions++;
        }
        // printf("gen: %s\n", generated);
        // printf("line: %s\n", line);
        if (compare(line, generated, len, pos)) {
            return instructions;
        }
    }
}

int main(int argc, char *argv[]) {
    FILE *fp = fopen("challenge4.txt", "r");
    char line[bufsize];
    int total = 0;

    while(fgets(line, sizeof(line), fp) != NULL) {
        // printf("%s", line);
        total = total + solveline(line);
    }
    printf("total: %d\n", total);
    return 0;
}