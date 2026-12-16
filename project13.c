
#include <stdio.h>
#include <string.h>
#include <ctype.h>

int main() {
    char password[100];
    int upper = 0, lower = 0;
    int digit = 0, special = 0;
    int i, score = 0;

    printf("Enter your password: ");
    scanf("%99s", password);

    for(i = 0; password[i] != '\0'; i++) {

        if(isupper((unsigned char)password[i]))
            upper = 1;

        else if(islower((unsigned char)password[i]))
            lower = 1;

        else if(isdigit((unsigned char)password[i]))
            digit = 1;

        else
            special = 1;
    }

    if(strlen(password) >= 8)
        score++;

    if(upper)
        score++;

    if(lower)
        score++;

    if(digit)
        score++;

    if(special)
        score++;

    printf("\nPassword Strength: ");

    if(score <= 2)
        printf("Weak");
    else if(score <= 4)
        printf("Moderate");
    else
        printf("Strong");

    printf("\nStrength Score: %d/5\n", score);

    return 0;
}
