
#include <stdio.h>
#include <math.h>

int main() {
    int num, temp, digits = 0, sum = 0;

    printf("Enter a number: ");
    scanf("%d", &num);

    temp = num;

    int copy = num;

    while (copy > 0) {
        digits++;
        copy /= 10;
    }

    copy = temp;

    while (copy > 0) {
        int digit = copy % 10;
        sum += pow(digit, digits);
        digits--;
        copy /= 10;
    }

    if (sum == num)
        printf("%d is a Disarium number", num);
    else
        printf("%d is not a Disarium number", num);

    return 0;
}
