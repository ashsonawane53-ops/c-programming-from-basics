
#include <stdio.h>
#include <string.h>

int main() {
    char str[100];
    int i, j, count;
    int visited[100] = {0};

    printf("Enter a string: ");
    fgets(str, sizeof(str), stdin);

    for(i = 0; str[i] != '\0'; i++) {

        if(str[i] == ' ' || str[i] == '\n' || visited[i]) {
            continue;
        }

        count = 1;

        for(j = i + 1; str[j] != '\0'; j++) {
            if(str[i] == str[j]) {
                count++;
                visited[j] = 1;
            }
        }

        printf("%c = %d\n", str[i], count);
    }

    return 0;
}
