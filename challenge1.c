#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define bufSize 1024
#define arraySize 1024

int main(int argc, char *argv[]) {
    FILE* fp;
    char buf[bufSize];
    int nums[arraySize] = {0};
    int i = 0;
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
    int max = 0;
    int max_count = 0;
    int sec = 0;
    int sec_count = 0;
    int third = 0;
    int third_count = 0;
    while (fgets(buf, sizeof(buf), fp) != NULL)
    {
        buf[strlen(buf)-1] = '\0';
        // printf("%s\n", buf);
        int num = atoi(buf);
        nums[num]++;
        c = nums[num];
        if (c > max_count) {
            if (num == max) {
                max_count = c;
                continue;
            }
            third_count = sec_count;
            sec_count = max_count;
            max_count = c;
            third = sec;
            sec = max;
            max = num;
            continue;
        }
        if (c > sec_count) {
            if (num == sec) {
                sec_count = c;
                continue;
            }
            third_count = sec_count;
            sec_count = c;
            third = sec;
            sec = num;
            continue;
        }
        if (c > third_count) {
            third_count = c;
            third = num;
        }
    }
    fclose(fp);
    printf("most: %d %d\n", max, max_count);
    printf("sec: %d %d\n", sec, sec_count);
    printf("third: %d %d\n", third, third_count);
    printf("together: %d\n", max*sec*third);

    return 0;
}