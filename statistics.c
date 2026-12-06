#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <errno.h>

double mean(const int a[], size_t n) {
    double sum = 0;
    for (size_t i = 0; i < n; i++) sum += a[i];
    return sum / n;
}
int compare(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}
double median(const int a[], size_t n) {
    return n % 2 ? a[n/2] : ((double)a[n/2-1] + a[n/2])/2;
}
void mode(const int a[], size_t n) {
    size_t best = 0;
    for (size_t i = 0; i < n;) {
        size_t j = i+1;
        while (j < n && a[j] == a[i]) j++;
        if (j-i > best) best = j-i;
        i = j;
    }
    printf("Mode:");
    for (size_t i = 0; i < n;) {
        size_t j = i+1;
        while (j < n && a[j] == a[i]) j++;
        if (j-i == best) printf(" %d", a[i]);
        i = j;
    }
    puts("");
}
int main(int argc, char *argv[]) {
    if (argc < 2) { fprintf(stderr, "Enter at least one integer.\n"); return 1; }
    size_t n = (size_t)(argc-1);
    int *a = malloc(n * sizeof *a);
    if (!a) return 1;
    for (size_t i = 0; i < n; i++) {
        char *end; errno = 0;
        long v = strtol(argv[i+1], &end, 10);
        if (errno || end == argv[i+1] || *end || v < INT_MIN || v > INT_MAX) {
            fprintf(stderr, "Invalid integer.\n"); free(a); return 1;
        }
        a[i] = (int)v;
    }
    printf("Mean: %.2f\n", mean(a,n));
    qsort(a,n,sizeof *a,compare);
    printf("Median: %.2f\n", median(a,n));
    mode(a,n); free(a); return 0;
}
