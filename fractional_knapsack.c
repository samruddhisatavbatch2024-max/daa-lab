
#include <stdio.h>
#include <stdlib.h>

typedef struct Item {
    int value, weight;
} Item;

int cmp(const void *a, const void *b) {
    double r1 = (double)((Item*)a)->value / ((Item*)a)->weight;
    double r2 = (double)((Item*)b)->value / ((Item*)b)->weight;
    if (r1 < r2) return 1;
    else if (r1 > r2) return -1;
    return 0;
}

void fractionalKnapsack(int W, Item arr[], int n) {
    qsort(arr, n, sizeof(Item), cmp);
    printf("Items sorted by value/weight ratio:\n");
    for (int i=0;i<n;i++) printf("value=%d weight=%d ratio=%.2f\n", arr[i].value, arr[i].weight, (double)arr[i].value/arr[i].weight);
    int curWeight = 0;
    double finalvalue = 0.0;
    for (int i = 0; i < n; i++) {
        if (curWeight + arr[i].weight <= W) {
            curWeight += arr[i].weight;
            finalvalue += arr[i].value;
            printf("Taken whole item %d -> value %d, totalWeight %d\n", i, arr[i].value, curWeight);
        } else {
            int remain = W - curWeight;
            finalvalue += arr[i].value * ((double) remain / arr[i].weight);
            printf("Taken %.2f fraction of item %d -> added value %.2f\n", (double)remain/arr[i].weight, i, arr[i].value * ((double) remain / arr[i].weight));
            break;
        }
    }
    printf("Total value in knapsack = %.2f\n", finalvalue);
}

int main() {
    Item arr[] = {{60,10},{100,20},{120,30}};
    int W = 50;
    int n = sizeof(arr)/sizeof(arr[0]);
    fractionalKnapsack(W, arr, n);
    return 0;
}
