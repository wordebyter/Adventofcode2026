#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define bufSize 1024
#define arraySize 1024

int main(int argc, char *argv[]) {
    FILE* fp;
    char buf[bufSize];
    int nums[arraySize] = {0};
    if (argc != 2) {
        fprintf(stderr,
            "Usage: %s <source-file>\n", argv[0]);
        return 1;
    }
    if ((fp = fopen(argv[1], "r")) == NULL) {
        perror("fopen source file");
        return 1;
    }
    int c;
    int min = -1;
    int min_count = arraySize;
    int sec = -1;
    int sec_count = arraySize;
    int third = -1;
    int third_count = arraySize;
    while (fgets(buf, sizeof(buf), fp) != NULL)
    {
        buf[strlen(buf)-1] = '\0';
        // printf("%s\n", buf);
        int num = atoi(buf);
        nums[num]++;
        c = nums[num];
    }
    for (int i = 0; i<arraySize; i++) {
        int tot = nums[i];
        if (tot == 0) {
            continue;
        }
        if (tot < min_count) {
            third_count = sec_count;
            third = sec;
            sec_count = min_count;
            sec = min;
            min_count = tot;
            min = i;
            continue;
        }
        if (tot < sec_count) {
            third_count = sec_count;
            third = sec;
            sec_count = tot;
            sec = i;
            continue;
        }
        if (tot < third_count) {
            third_count = tot;
            third = i;
        }
    }
    fclose(fp);
    printf("most: %d %d\n", min, min_count);
    printf("sec: %d %d\n", sec, sec_count);
    printf("third: %d %d\n", third, third_count);
    printf("together: %d\n", min*sec*third);

    return 0;
}