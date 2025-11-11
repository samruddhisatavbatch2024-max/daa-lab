
#include <stdio.h>
#include <stdlib.h>

void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) printf("%d ", arr[i]);
    printf("\n");
}

void merge(int arr[], int l, int m, int r, int size) {
    int n1 = m - l + 1;
    int n2 = r - m;
    int *L = malloc(n1 * sizeof(int));
    int *R = malloc(n2 * sizeof(int));
    for (int i = 0; i < n1; i++) L[i] = arr[l + i];
    for (int j = 0; j < n2; j++) R[j] = arr[m + 1 + j];
    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) arr[k++] = L[i++];
        else arr[k++] = R[j++];
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
    printf("After merging [%d..%d]: ", l, r);
    printArray(arr, size);
    free(L);
    free(R);
}

void mergeSort(int arr[], int l, int r, int size) {
    if (l < r) {
        int m = l + (r - l) / 2;
        mergeSort(arr, l, m, size);
        mergeSort(arr, m+1, r, size);
        merge(arr, l, m, r, size);
    }
}

int main() {
    int arr[] = {12, 11, 13, 5, 6, 7};
    int size = sizeof(arr) / sizeof(arr[0]);
    printf("Original array: ");
    printArray(arr, size);
    mergeSort(arr, 0, size - 1, size);
    printf("Final sorted array: ");
    printArray(arr, size);
    return 0;
}
