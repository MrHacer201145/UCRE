#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int memory[1000] = {0};
int pointer = 0;
int mode = 0;
char *inp = NULL;

void run() {
    for (int i = 0; inp[i] != '\x0'; i++) {
        char obj = inp[i];
        if (obj == 'U') {
            if (mode == 0) {
                printf("%c", memory[pointer]);
            } else {
                memory[pointer] = getchar();
                pointer++;
            }
        } else if (obj == 'C') {
            if (mode == 0) { mode = 1; }
            else if (mode == 1) { mode = 2; }
            else if (mode == 2) { mode = 0; }
        } else if (obj == 'R') {
            if (memory[pointer - 2] == memory[pointer - 1]) {
                i = memory[pointer];
            }
        } else if (obj == 'E') {
            if (mode == 0) { memory[pointer]++; }
            else if (mode == 1) { memory[pointer]--; }
            else { pointer--; }
        } else {
            memory[pointer] = obj;
            pointer++;
        }
    }
}

int main() {
    size_t bsize = 0;
    ssize_t nread = getline(&inp, &bsize, stdin);
    inp[nread - 1] = '\0';
    run();
    free(inp);
    return 0;
}
