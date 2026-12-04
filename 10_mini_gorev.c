#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define N 50000000L

int main(void)
{
    double *a = malloc(N * sizeof *a);
    if (!a) return 1;
    for (long i = 0; i < N; i++) a[i] = (double)((i * 7919) % 1000) / 10.0;

    double toplam = 0.0, enb = a[0];
    double t = omp_get_wtime();

    #pragma omp parallel for reduction(+:toplam) reduction(max:enb)
    for (long i = 0; i < N; i++) {
        toplam += a[i];
        if (a[i] > enb) enb = a[i];
    }

    t = omp_get_wtime() - t;
    printf("thread=%d  ortalama=%.6f  enbuyuk=%.1f  sure=%.4f s\n",
           omp_get_max_threads(), toplam / N, enb, t);
    free(a);
    return 0;
}
