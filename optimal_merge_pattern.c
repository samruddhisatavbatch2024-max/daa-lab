
#include <stdio.h>
#include <stdlib.h>

// Use min-heap (priority queue) implemented with simple array for demo
int cmp(const void *a, const void *b) { return (*(int*)a) - (*(int*)b); }

void optimalMerge(int files[], int n) {
    int cost = 0;
    // simple approach: repeatedly pick two smallest by sorting
    // (inefficient but simple and clear for demonstration)
    while (n > 1) {
        // sort ascending
        for (int i=0;i<n-1;i++)
            for (int j=i+1;j<n;j++)
                if (files[i] > files[j]) { int t = files[i]; files[i]=files[j]; files[j]=t; }
        int sum = files[0] + files[1];
        cost += sum;
        printf("Merge %d and %d -> cost %d, total cost %d\n", files[0], files[1], sum, cost);
        files[1] = sum;
        // remove first element (shift left)
        for (int i=0;i<n-1;i++) files[i] = files[i+1];
        files[n-2] = sum;
        n--;
    }
    printf("Total optimal merge cost = %d\n", cost);
}

int main() {
    int files[] = {20, 4, 8, 2};
    int n = sizeof(files)/sizeof(files[0]);
    optimalMerge(files, n);
    return 0;
}
