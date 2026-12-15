
#include <stdio.h>

int main() {
    int image[5][5];
    int i, j, brightness;

    printf("Enter 5x5 grayscale pixel values (0-255):\n");

    for(i = 0; i < 5; i++) {
        for(j = 0; j < 5; j++) {
            scanf("%d", &image[i][j]);

            if(image[i][j] < 0 || image[i][j] > 255) {
                printf("Invalid pixel value!\n");
                return 0;
            }
        }
    }

    printf("\nEnter brightness adjustment (-255 to 255): ");
    scanf("%d", &brightness);

    if(brightness < -255 || brightness > 255) {
        printf("Invalid brightness value!");
        return 0;
    }

    printf("\nAdjusted Image Pixels:\n");

    for(i = 0; i < 5; i++) {
        for(j = 0; j < 5; j++) {

            image[i][j] = image[i][j] + brightness;

            if(image[i][j] > 255)
                image[i][j] = 255;

            if(image[i][j] < 0)
                image[i][j] = 0;

            printf("%4d", image[i][j]);
        }
        printf("\n");
    }

    return 0;
}
