#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char *argv[]) {
    if(argc != 2) {
        printf("run like this: %s <points>\n", argv[0]);
        return 1;
    }

    long long n = atoll(argv[1]);
    long long count = 0;
    
    struct timespec st, et;

    srand(time(NULL));
    clock_gettime(CLOCK_MONOTONIC, &st);

    long long i;
    for(i = 0; i < n; i++) {
        double x = (double)rand() / RAND_MAX * 2.0 - 1.0;
        double y = (double)rand() / RAND_MAX * 2.0 - 1.0;
        
        if((x * x + y * y) <= 1.0)
            count++;
    }

    clock_gettime(CLOCK_MONOTONIC, &et);
    
    double t = (et.tv_sec - st.tv_sec) + (et.tv_nsec - st.tv_nsec) / 1e9;
    double pi = 4.0 * count / n;

    printf("%lld, %f, %f\n", n, pi, t);

    return 0;
}
