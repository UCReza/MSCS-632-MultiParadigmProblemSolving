#include <stdio.h>
#include <stdlib.h>

/* Compare function for qsort */
int compare_ints(const void *a, const void *b) {
    int ia = *(const int *)a;
    int ib = *(const int *)b;
    return (ia > ib) - (ia < ib);
}

/* Calculate mean of an integer array */
double calculate_mean(const int *arr, int n) {
    if (n == 0) return 0.0;

    long long sum = 0;
    for (int i = 0; i < n; i++) {
        sum += arr[i];
    }
    return (double)sum / (double)n;
}

/* Calculate median of a sorted integer array */
double calculate_median(const int *sorted, int n) {
    if (n == 0) return 0.0;

    if (n % 2 == 1) {
        return (double)sorted[n / 2];
    } else {
        int mid1 = sorted[n / 2 - 1];
        int mid2 = sorted[n / 2];
        return ((double)mid1 + (double)mid2) / 2.0;
    }
}

/*
 * Calculate mode(s) of a sorted array.
 * modes_out: pointer to an int* that will be allocated inside.
 * Returns: number of modes.
 */
int calculate_mode(const int *sorted, int n, int **modes_out) {
    if (n == 0) {
        *modes_out = NULL;
        return 0;
    }

    int max_count = 1;
    int current_count = 1;

    /* First pass: find max frequency */
    for (int i = 1; i < n; i++) {
        if (sorted[i] == sorted[i - 1]) {
            current_count++;
        } else {
            if (current_count > max_count) {
                max_count = current_count;
            }
            current_count = 1;
        }
    }
    if (current_count > max_count) {
        max_count = current_count;
    }

    /* Second pass: count how many values have max_count */
    int mode_count = 0;
    current_count = 1;
    for (int i = 1; i < n; i++) {
        if (sorted[i] == sorted[i - 1]) {
            current_count++;
        } else {
            if (current_count == max_count) {
                mode_count++;
            }
            current_count = 1;
        }
    }
    if (current_count == max_count) {
    mode_count++;
    }

    /* Allocate array for modes */
    int *modes = (int *)malloc(mode_count * sizeof(int));
    if (!modes) {
        fprintf(stderr, "Memory allocation failed for modes.\n");
        exit(EXIT_FAILURE);
    }

    /* Third pass: fill modes array */
    current_count = 1;
    int index = 0;
    for (int i = 1; i < n; i++) {
        if (sorted[i] == sorted[i - 1]) {
            current_count++;
        } else {
            if (current_count == max_count) {
                modes[index++] = sorted[i - 1];
            }
            current_count = 1;
        }
    }
    if (current_count == max_count) {
        modes[index++] = sorted[n - 1];
    }

    *modes_out = modes;
    return mode_count;
}

int main(void) {
    /* Default demo list */
    int data[] = {10, 2, 38, 23, 38, 23, 21};
    int n = sizeof(data) / sizeof(data[0]);

    int *sorted = (int *)malloc(n * sizeof(int));
    if (!sorted) {
        fprintf(stderr, "Memory allocation failed.\n");
        return EXIT_FAILURE;
    }

    /* Copy and sort */
    for (int i = 0; i < n; i++) {
        sorted[i] = data[i];
    }
    qsort(sorted, n, sizeof(int), compare_ints);

    double mean = calculate_mean(data, n);
    double median = calculate_median(sorted, n);

    int *modes = NULL;
    int mode_count = calculate_mode(sorted, n, &modes);

    printf("Input list: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");

    printf("Mean: %.2f\n", mean);
    printf("Median: %.2f\n", median);

    printf("Mode(s): ");
    for (int i = 0; i < mode_count; i++) {
        printf("%d ", modes[i]);
    }
    printf("\n");

    free(sorted);
    free(modes);

    return 0;
}
