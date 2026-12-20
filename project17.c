
#include <stdio.h>

int main() {
    int n, i, count = 1, max = 1;

    printf("Enter array size: ");
    scanf("%d", &n);

    int arr[n];

    printf("Enter array elements:\n");

    for (i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    for (i = 1; i < n; i++) {
        if (arr[i] > arr[i - 1]) {
            count++;
        } else {
            count = 1;
        }

        if (count > max) {
            max = count;
        }
    }

    printf("Longest increasing sequence length: %d", max);

    return 0;
}
