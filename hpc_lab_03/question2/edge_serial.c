#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void do_edge(int *img, int *out, int n) {
    int filt[3][3] = {
        {-1, 0, 1},
        {-2, 0, 2},
        {-1, 0, 1}
    };

    for(int r = 1; r < n - 1; r++) {
        for(int c = 1; c < n - 1; c++) {
            int val = 0;
            for(int i = -1; i <= 1; i++) {
                for(int j = -1; j <= 1; j++) {
                    val += img[(r + i) * n + (c + j)] * filt[i + 1][j + 1];
                }
            }
            out[r * n + c] = val;
        }
    }
}

int main(int argc, char *argv[]) {
    if(argc != 2) {
        printf("args: <N>\n");
        return 1;
    }

    int sz = atoi(argv[1]);
    int *img = (int *)malloc(sz * sz * sizeof(int));
    int *res = (int *)malloc(sz * sz * sizeof(int));

    for(int i = 0; i < sz * sz; i++) {
        img[i] = rand() % 256;
    }

    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);

    do_edge(img, res, sz);

    clock_gettime(CLOCK_MONOTONIC, &end);
    
    double t = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
    printf("%d, %f\n", sz, t);

    free(img);
    free(res);
    return 0;
}
