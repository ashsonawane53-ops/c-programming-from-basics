
#include <stdio.h>

int main() {
    int num, temp, digits[10], n = 0;
    int sum, i, found = 0;

    printf("Enter a number: ");
    scanf("%d", &num);

    temp = num;

    while (temp > 0) {
        digits[n++] = temp % 10;
        temp /= 10;
    }

    for (i = 0; i < n / 2; i++) {
        int t = digits[i];
        digits[i] = digits[n - 1 - i];
        digits[n - 1 - i] = t;
    }

    while (1) {
        sum = 0;

        for (i = 0; i < n; i++) {
            sum += digits[i];
        }

        if (sum == num) {
            found = 1;
            break;
        }

        if (sum > num)
            break;

        for (i = 0; i < n - 1; i++) {
            digits[i] = digits[i + 1];
        }

        digits[n - 1] = sum;
    }

    if (found)
        printf("%d is a Keith number", num);
    else
        printf("%d is not a Keith number", num);

    return 0;
}
