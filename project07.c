
#include <stdio.h>

int main() {
    int start, end, num, temp;
    int digit, sum, power, count, i;

    printf("Enter starting number: ");
    scanf("%d", &start);

    printf("Enter ending number: ");
    scanf("%d", &end);

    printf("Armstrong numbers are:\n");

    for(num = start; num <= end; num++) {
        temp = num;
        count = 0;
        sum = 0;

        int copy = num;

        while(copy > 0) {
            count++;
            copy = copy / 10;
        }

        copy = num;

        while(copy > 0) {
            digit = copy % 10;
            power = 1;

            for(i = 1; i <= count; i++) {
                power = power * digit;
            }

            sum = sum + power;
            copy = copy / 10;
        }

        if(num >= 0 && sum == num) {
            printf("%d ", num);
        }
    }

    return 0;
}
