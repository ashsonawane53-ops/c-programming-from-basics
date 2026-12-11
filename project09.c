
#include <stdio.h>

int main() {
    int a[10][10], n;
    int i, j, flag = 1;

    printf("Enter matrix size: ");
    scanf("%d", &n);

    printf("Enter matrix elements:\n");

    for(i = 0; i < n; i++) {
        for(j = 0; j < n; j++) {
            scanf("%d", &a[i][j]);
        }
    }

    for(i = 0; i < n; i++) {
        for(j = 0; j < n; j++) {
            if(a[i][j] != a[j][i]) {
                flag = 0;
                break;
            }
        }
    }

    if(flag == 1) {
        printf("The matrix is symmetric.");
    }
    else {
        printf("The matrix is not symmetric.");
    }

    return 0;
}
