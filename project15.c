
#include <stdio.h>

void convertToBinary(unsigned char ch) {
    int binary[8];
    int i;

    for(i = 7; i >= 0; i--) {
        binary[i] = ch % 2;
        ch = ch / 2;
    }

    for(i = 0; i < 8; i++) {
        printf("%d", binary[i]);
    }
}

int main() {
    char text[100];
    int i;

    printf("Enter a message: ");
    fgets(text, sizeof(text), stdin);

    printf("\nBinary Encoded Message:\n");

    for(i = 0; text[i] != '\0' && text[i] != '\n'; i++) {
        convertToBinary((unsigned char)text[i]);
        printf(" ");
    }

    printf("\n");

    return 0;
}
