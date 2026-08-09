#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int memory[1000] = {0};
int pointer = 0;
int mode = 0;
char line[4096];

void run(char* inp) {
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

void run_file(char* filename) {
    FILE *file = fopen(filename, "r");
    while (fgets(line, sizeof(line), file) != NULL) {
        run(line);
    }
    fclose(file);
}

int main(int argc, char** argv) {
    if (argc >= 2) {
        for (int i = 1; i < argc; i++) {
            run_file(argv[i]);
        }
    } else {
        printf("Usage: <UCRE Binary file> [input files]");
    }
    return 0;
}
