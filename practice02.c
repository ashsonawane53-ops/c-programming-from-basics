
#include <stdio.h>

int main() {
    int n, i, max;

    printf("Enter array size: ");
    scanf("%d", &n);

    int arr[n];

    printf("Enter array elements:\n");

    for (i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    max = arr[n - 1];

    printf("Leaders in the array:\n");
    printf("%d ", max);

    for (i = n - 2; i >= 0; i--) {
        if (arr[i] > max) {
            max = arr[i];
            printf("%d ", max);
        }
    }

    return 0;
}
