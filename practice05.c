
#include <stdio.h>

int main() {
    int n, i, min, maxDiff;

    printf("Enter array size: ");
    scanf("%d", &n);

    int arr[n];

    printf("Enter array elements:\n");

    for (i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    min = arr[0];
    maxDiff = arr[1] - arr[0];

    for (i = 1; i < n; i++) {
        if (arr[i] - min > maxDiff) {
            maxDiff = arr[i] - min;
        }

        if (arr[i] < min) {
            min = arr[i];
        }
    }

    if (maxDiff > 0)
        printf("Maximum difference: %d", maxDiff);
    else
        printf("No positive difference exists");

    return 0;
}
