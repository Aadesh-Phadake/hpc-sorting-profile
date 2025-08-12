#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 18250  // 50 years of daily data

// Swap function
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Bubble Sort
void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(&arr[j], &arr[j + 1]);
            }
        }
    }
}

// Partition function for QuickSort
int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (arr[j] < pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

// QuickSort
void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

int main() {
    int *arr1 = malloc(SIZE * sizeof(int));
    int *arr2 = malloc(SIZE * sizeof(int));
    if (!arr1 || !arr2) {
        printf("Memory allocation failed\n");
        return 1;
    }

    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        int val = rand();
        arr1[i] = val; // for Bubble Sort
        arr2[i] = val; // for QuickSort
    }

    // Bubble Sort timing
    clock_t start = clock();
    bubbleSort(arr1, SIZE);
    clock_t end = clock();
    double bubble_time = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Bubble Sort of %d elements took %.2f seconds.\n", SIZE, bubble_time);

    // QuickSort timing
    start = clock();
    quickSort(arr2, 0, SIZE - 1);
    end = clock();
    double quick_time = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("QuickSort of %d elements took %.2f seconds.\n", SIZE, quick_time);

    free(arr1);
    free(arr2);
    return 0;
}
