
#include <stdio.h>
#include <string.h>
#include <time.h>

int main() {
    char text[200];
    char target[] = "Practice makes programming perfect";

    int correct = 0, total, i;
    double start, end, minutes, wpm, accuracy;

    printf("===== TYPING SPEED TEST =====\n\n");
    printf("Type this sentence:\n");
    printf("%s\n\n", target);

    printf("Press Enter and start typing:\n");
    getchar();

    start = (double)clock();

    fgets(text, sizeof(text), stdin);

    end = (double)clock();

    minutes = (end - start) / CLOCKS_PER_SEC / 60.0;

    total = strlen(target);

    for(i = 0; i < total; i++) {
        if(text[i] == target[i]) {
            correct++;
        }
    }

    wpm = (correct / 5.0) / minutes;
    accuracy = (correct * 100.0) / total;

    printf("\n===== YOUR RESULTS =====\n");
    printf("Correct Characters: %d\n", correct);
    printf("Total Characters: %d\n", total);
    printf("Accuracy: %.2f%%\n", accuracy);
    printf("Typing Speed: %.2f WPM\n", wpm);

    return 0;
}
