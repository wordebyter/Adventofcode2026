#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int mod(int k, int n)
{
    return ( ( k % n ) + n ) % n;
}

int main(int argc, char *argv[]) {
    FILE *fp = fopen("challenge2.txt", "r");
    if (fp == NULL) {
        perror("Error opening file");
        return 1;
    }
    char ch = 'a';
    int distance = 0;
    int increase;
    enum color {RED, ORANGE, YELLOW, GREEN, BLUE, PURPLE};
    enum color current = RED;
    enum color next;

    while (ch = fgetc(fp)) {
        if (ch == -1) {
            break;
        }
        // printf("Read character: %c\n", (char)ch);
        switch (ch) {
            case 'r':
                next = RED;
                break;
            case 'o':
                next = ORANGE;
                break;
            case 'y':
                next = YELLOW;
                break;
            case 'g':
                next = GREEN;
                break;
            case 'b':
                next = BLUE;
                break;
            case 'v':
                next = PURPLE;
                break;
        }
        // printf("Num: %d", (-1 % 6));
        increase = mod(next - 1 - current, 6) + 1;
        // printf("Increase: %d\n", increase);
        // printf("Current %d\n", current);
        // printf("Next %d\n", next);
        // if (next > current) {
        //     increase = next - current;
        // }
        // else {
        //     increase = 6 + next - current;
        // }
        // printf("Increase: %d\n", increase);
        distance = distance + increase;
        current = next;
    }
    printf("Total distance: %d\n", distance);
    return 0;
    
}