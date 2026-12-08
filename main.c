#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int *memory = NULL;
int mem_size = 1000;

int pointer = 0;
int mode = 0;
char line[4096];

void run(char* inp) {
    for (int i = 0; inp[i] != '\x0'; i++) {
        if (pointer + 1 == mem_size - 30) {
            memory = realloc(memory, (mem_size + 20) * sizeof(int));
            memset(memory + mem_size, 0, 20 * sizeof(int));
            mem_size += 20;
            printf("sss\n");
        }

        char obj = inp[i];
        if (obj == 'U') {
            if (mode == 0) {
                putchar(memory[pointer]);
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
        memory = calloc(mem_size, sizeof(int));
        for (int i = 1; i < argc; i++) {
            run_file(argv[i]);
        }
    } else {
        printf("Usage: ./UCRE [input files]\n");
    }
    return 0;
}
