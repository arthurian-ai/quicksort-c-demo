#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void swap(int *a, int *b) {
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (arr[j] <= pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

void quicksort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quicksort(arr, low, pi - 1);
        quicksort(arr, pi + 1, high);
    }
}

static int is_sorted(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        if (arr[i - 1] > arr[i]) return 0;
    }
    return 1;
}

static void print_arr(const char *label, int arr[], int n) {
    printf("%s: [", label);
    for (int i = 0; i < n; i++) {
        printf("%d%s", arr[i], i < n - 1 ? ", " : "");
    }
    printf("]\n");
}

static int run_test(const char *name, int arr[], int n) {
    int copy[n];
    memcpy(copy, arr, n * sizeof(int));
    quicksort(copy, 0, n - 1);
    int ok = is_sorted(copy, n);
    printf("[%s] %s\n", ok ? "PASS" : "FAIL", name);
    if (!ok) {
        print_arr("  result", copy, n);
    }
    return ok;
}

int main(void) {
    int passed = 0, total = 0;

#define TEST(name, ...) do { \
    int _a[] = {__VA_ARGS__}; \
    int _n = sizeof(_a) / sizeof(_a[0]); \
    passed += run_test(name, _a, _n); \
    total++; \
} while (0)

    TEST("already sorted",       1, 2, 3, 4, 5);
    TEST("reverse sorted",       5, 4, 3, 2, 1);
    TEST("random order",         3, 1, 4, 1, 5, 9, 2, 6, 5, 3);
    TEST("all equal",            7, 7, 7, 7);
    TEST("single element",       42);
    TEST("two elements",         2, 1);
    TEST("negative numbers",    -5, -1, -3, -2, -4);
    TEST("mixed pos/neg",        3, -1, 0, -5, 2);
    TEST("large range",          100, -100, 0, 50, -50, 25);

#undef TEST

    printf("\n%d/%d tests passed\n", passed, total);
    return passed == total ? 0 : 1;
}
