
#include <stdio.h>

int main() {
    int pin = 1234, enteredPin;
    int choice, attempts = 0;
    float balance = 5000, amount;

    while(attempts < 3) {
        printf("Enter your ATM PIN: ");
        scanf("%d", &enteredPin);

        if(enteredPin == pin) {
            break;
        }

        attempts++;
        printf("Incorrect PIN!\n");
    }

    if(attempts == 3) {
        printf("Your account is temporarily locked.");
        return 0;
    }

    do {
        printf("\n===== ATM MENU =====\n");
        printf("1. Check Balance\n");
        printf("2. Deposit Money\n");
        printf("3. Withdraw Money\n");
        printf("4. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Available Balance: Rs. %.2f\n", balance);
                break;

            case 2:
                printf("Enter deposit amount: ");
                scanf("%f", &amount);

                if(amount > 0) {
                    balance += amount;
                    printf("Amount deposited successfully!\n");
                }
                else {
                    printf("Invalid amount!\n");
                }
                break;

            case 3:
                printf("Enter withdrawal amount: ");
                scanf("%f", &amount);

                if(amount > 0 && amount <= balance) {
                    balance -= amount;
                    printf("Please collect your cash.\n");
                }
                else {
                    printf("Invalid amount or insufficient balance!\n");
                }
                break;

            case 4:
                printf("Thank you for using our ATM!");
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }

    } while(choice != 4);

    return 0;
}
