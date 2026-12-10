#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define BUFSIZE 1024

enum color {RED, ORANGE, YELLOW, GREEN, BLUE, PURPLE};

int compare(char* str1, char* str2, int len1, int len2) {
    // printf("%s\n", str1);
    // printf("%s\n", str2);
    for (int i = 0; i < len1; i++) {
        if (str1[i] == '?') {
            continue;
        }
        if (str1[i] == str2[i % len2]) {
            continue;
        }
        if (str2[i % len2] == '?') {
            str2[i % len2] = str1[i];
            continue;
        }
        return 0;
    }
    return 1;
}

int solveline(char* line) {
    printf("%s\n", line);
    char colors[6] = {'r', 'o', 'y', 'g', 'b', 'v'};
    int instructions = 1;
    while (1) {
        char* str = (char*)malloc(instructions);
        for (int i = 0; i < instructions; i++) {
            str[i] = line[i];
            if (compare(line, str, strlen(line), instructions)) {
                printf("ins: %d\n", instructions);
                return instructions;
            }
        }
        instructions++;
    }
}

// int main(int argc, char *argv[]) {
//     FILE *fp = fopen("challenge4.txt", "r");
//     char line[bufsize];
//     int total = 0;

//     while(fgets(line, sizeof(line), fp) != NULL) {
//         // printf("%s", line);
//         total = total + solveline(line);
//     }
//     printf("total: %d\n", total);
//     return 0;
// }

char* copystring(const char* content, long n) {
    char* c = (char*)malloc(n + 1);
    int j = 0;
    for (long i = 0; i < n-2; i++) {
        if (content[i] == EOF) {
            // printf("s\n", c);
            return c;
        }
        if (content[i] == 10) {
            continue;
        }
        if (content[i] == 13) {
            continue;
        }
        // printf("%c\n", content[j]);
        // printf("%d\n", content[j]);
        c[j] = content[i];
        j++;
    }
    c[j] = '\0';
    printf("total: %d\n", solveline(c));
    return c;
}

char* read_file_as_one_line(const char* filename) {
    FILE* file = fopen(filename, "rb");
    if (file == NULL) {
        perror("Failed to open file");
        return NULL;
    }

    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    rewind(file);

    char* buffer = (char*)malloc(file_size + 1);
    if (buffer == NULL) {
        perror("Failed to allocate memory");
        fclose(file);
        return NULL;
    }

    size_t bytes_read = fread(buffer, 1, file_size, file);
    fclose(file);

    size_t j = 0;
    for (size_t i = 0; i < bytes_read; i++) {
        if (buffer[i] != '\n' && buffer[i] != '\r') {
            buffer[j++] = buffer[i];
        }
    }
    buffer[j] = '\0';

    return buffer;
}

int main() {
    char* line = read_file_as_one_line("challenge4.txt");
    if (line == NULL) return 1;

    printf("%s\n", line);
    printf("total: %d\n", solveline(line));

    free(line);
    return 0;
}