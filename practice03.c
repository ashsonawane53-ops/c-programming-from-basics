
#include <stdio.h>

int main() {
    int n, i, j, count, found = 0;

    printf("Enter array size: ");
    scanf("%d", &n);

    int arr[n];

    printf("Enter array elements:\n");

    for (i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    for (i = 0; i < n; i++) {
        count = 0;

        for (j = 0; j < n; j++) {
            if (arr[i] == arr[j]) {
                count++;
            }
        }

        if (count == 1) {
            printf("First non-repeating element: %d", arr[i]);
            found = 1;
            break;
        }
    }

    if (found == 0) {
        printf("No non-repeating element found");
    }

    return 0;
}
