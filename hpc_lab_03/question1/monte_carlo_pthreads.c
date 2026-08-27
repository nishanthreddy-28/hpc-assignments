#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

struct t_data {
    long long pts;
    unsigned int sd;
    long long in;
};

void* calc_pi(void* arg) {
    struct t_data* d = (struct t_data*)arg;
    long long c = 0;
    unsigned int s = d->sd;

    for(long long i=0; i<d->pts; i++) {
        double x = (double)rand_r(&s) / RAND_MAX * 2.0 - 1.0;
        double y = (double)rand_r(&s) / RAND_MAX * 2.0 - 1.0;
        
        if (x*x + y*y <= 1.0) {
            c++;
        }
    }
    d->in = c;
    pthread_exit(NULL);
}

int main(int argc, char *argv[]) {
    if(argc != 3) {
        printf("use: %s <points> <threads>\n", argv[0]);
        exit(1);
    }

    long long n = atoll(argv[1]);
    int t_num = atoi(argv[2]);

    pthread_t* threads = malloc(t_num * sizeof(pthread_t));
    struct t_data* td = malloc(t_num * sizeof(struct t_data));
    
    struct timespec t1, t2;
    clock_gettime(CLOCK_MONOTONIC, &t1);

    long long p_per_t = n / t_num;
    long long rem = n % t_num;

    for(int i=0; i<t_num; i++) {
        td[i].pts = p_per_t;
        if(i == 0) td[i].pts += rem;
        
        td[i].sd = time(NULL) + i;
        pthread_create(&threads[i], NULL, calc_pi, (void*)&td[i]);
    }

    long long total = 0;
    for(int i=0; i<t_num; i++) {
        pthread_join(threads[i], NULL);
        total += td[i].in;
    }

    clock_gettime(CLOCK_MONOTONIC, &t2);
    double elapsed = (t2.tv_sec - t1.tv_sec) + (t2.tv_nsec - t1.tv_nsec) / 1e9;
    double final_pi = 4.0 * total / n;

    printf("%lld, %d, %f, %f\n", n, t_num, final_pi, elapsed);

    free(threads);
    free(td);
    return 0;
}
