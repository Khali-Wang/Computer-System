#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "life.h"
#include <time.h>

int main(int argc, char** argv) {
    int steps = 0;

    if (argc == 3) {
        steps = atoi(argv[1]);

    }
    if (argc != 3) {
        printf("Usage:\n"
               "  %s STEPS FILENAME\n"
               "    Run parallel computation and print out result\n", argv[0]);
        return 1;
    }
    FILE* in = fopen(argv[2], "r");
    if (!in) {
        perror(argv[2]);
        return 1;
    }
    LifeBoard* board = calloc(1, sizeof(LifeBoard));
    if (!board) {
        fclose(in);
        return 1;
    }
    read_life_board(in, board);
    fclose(in);
    if (!board->cells) {
        destroy_life_board(board);
        return 1;
    }


    clock_t start, end;
    double cpu_time_used;

    start = clock(); // 开始计时
    simulate_life_parallel(4, board, steps);
    end = clock(); // 结束计时

    cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC; // 计算时间
    fprintf(stderr, "Function execution time of parallel: %f seconds\n", cpu_time_used);

    print_life_board(board);
    destroy_life_board(board);
    return 0;
}
