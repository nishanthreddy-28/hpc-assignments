#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

int filt[3][3] = {
    {-1, 0, 1},
    {-2, 0, 2},
    {-1, 0, 1}
};

struct thread_args {
    int start;
    int end;
    int size;
    int *img;
    int *out;
};

void* worker(void* arg) {
    struct thread_args* args = (struct thread_args*)arg;
    int n = args->size;
    
    for(int r = args->start; r < args->end; r++) {
        for(int c = 1; c < n - 1; c++) {
            int val = 0;
            for(int i = -1; i <= 1; i++) {
                for(int j = -1; j <= 1; j++) {
                    val += args->img[(r + i) * n + (c + j)] * filt[i + 1][j + 1];
                }
            }
            args->out[r * n + c] = val;
        }
    }
    return NULL;
}

int main(int argc, char *argv[]) {
    if(argc != 3) {
        printf("args: <N> <threads>\n");
        return 1;
    }

    int sz = atoi(argv[1]);
    int t_count = atoi(argv[2]);

    int *img = (int *)malloc(sz * sz * sizeof(int));
    int *res = (int *)malloc(sz * sz * sizeof(int));

    for(int i = 0; i < sz * sz; i++) {
        img[i] = rand() % 256;
    }

    pthread_t *tids = malloc(t_count * sizeof(pthread_t));
    struct thread_args *targs = malloc(t_count * sizeof(struct thread_args));

    struct timespec st, et;
    clock_gettime(CLOCK_MONOTONIC, &st);

    int rows = sz - 2;
    int chunk = rows / t_count;
    int extra = rows % t_count;

    int curr = 1;
    for(int i = 0; i < t_count; i++) {
        targs[i].img = img;
        targs[i].out = res;
        targs[i].size = sz;
        targs[i].start = curr;
        
        int r_count = chunk;
        if(i < extra) r_count++;
        
        targs[i].end = curr + r_count;
        curr += r_count;

        pthread_create(&tids[i], NULL, worker, &targs[i]);
    }

    for(int i = 0; i < t_count; i++) {
        pthread_join(tids[i], NULL);
    }

    clock_gettime(CLOCK_MONOTONIC, &et);
    double t = (et.tv_sec - st.tv_sec) + (et.tv_nsec - st.tv_nsec) / 1e9;

    printf("%d, %d, %f\n", sz, t_count, t);

    free(tids);
    free(targs);
    free(img);
    free(res);
    return 0;
}
