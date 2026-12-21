
#include <stdio.h>

int main() {
    int n, i, total = 0, leftSum = 0;

    printf("Enter array size: ");
    scanf("%d", &n);

    int arr[n];

    printf("Enter array elements:\n");

    for (i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
        total += arr[i];
    }

    for (i = 0; i < n; i++) {
        total -= arr[i];

        if (leftSum == total) {
            printf("Equilibrium index: %d", i);
            return 0;
        }

        leftSum += arr[i];
    }

    printf("No equilibrium index found");

    return 0;
}
