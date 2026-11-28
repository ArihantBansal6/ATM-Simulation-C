#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HISTORY_FILE "transactions.txt"
#define PIN_FILE "pin.txt"
#define BAL_FILE "balance.txt"

void loadPin(int *pin) {
    FILE *fp = fopen(PIN_FILE, "r");
    if (!fp) {
        *pin = 1234;
        return;
    }
    fscanf(fp, "%d", pin);
    fclose(fp);
}

void savePin(int pin) {
    FILE *fp = fopen(PIN_FILE, "w");
    fprintf(fp, "%d", pin);
    fclose(fp);
}

void loadBalance(float *balance) {
    FILE *fp = fopen(BAL_FILE, "r");
    if (!fp) {
        *balance = 5000.0;
        return;
    }
    fscanf(fp, "%f", balance);
    fclose(fp);
}

void saveBalance(float balance) {
    FILE *fp = fopen(BAL_FILE, "w");
    fprintf(fp, "%.2f", balance);
    fclose(fp);
}

void saveTransaction(const char *type, float amount) {
    FILE *fp = fopen(HISTORY_FILE, "a");
    fprintf(fp, "%s %.2f\n", type, amount);
    fclose(fp);
}

void showHistory() {
    FILE *fp = fopen(HISTORY_FILE, "r");
    if (!fp) {
        printf("\nNo previous history found.\n");
        return;
    }

    char type[50];
    float amt;
    int index = 1;

    printf("\n===== MINI STATEMENT =====\n");
    while (fscanf(fp, "%s %f", type, &amt) != EOF) {
        printf("%d. %-10s : ₹%.2f\n", index++, type, amt);
    }

    if (index == 1)
        printf("No transactions found.\n");

    fclose(fp);
}

int main() {
    float balance;
    int pin, userPin, choice;
    float amt;

    loadPin(&pin);
    loadBalance(&balance);

    printf("\n===== ATM MACHINE =====\n");

    for (int i = 1; i <= 3; i++) {
        printf("Enter PIN: ");
        printf("\n1\t2\t3\n3\t5\t6\n7\t8\t9\n\t\t\t");
        scanf("%d", &userPin);

        if (userPin == pin) {
            printf("\nLogin Successful!\n");
            break;
        } else {
            printf("Wrong PIN! Attempts left: %d\n", 3 - i);
        }

        if (i == 3) {
            printf("\nYour card has been blocked!\n");
            return 0;
        }
    }

    while (1) {
        printf("\n==== MAIN MENU ====\n");
        printf("1. Balance Enquiry\n");
        printf("2. Withdraw Money\n");
        printf("3. Deposit Money\n");
        printf("4. Mini Statement\n");
        printf("5. Change PIN\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {

        case 1:
            printf("\nYour Balance: ₹%.2f\n", balance);
            break;

        case 2:
            printf("Enter withdrawal amount: ");
            scanf("%f", &amt);

            if (amt <= 0)
                printf("Invalid amount!\n");
            else if (amt > balance)
                printf("Insufficient balance!\n");
            else {
                balance -= amt;
                saveBalance(balance);

                printf("₹%.2f withdrawn successfully!\n", amt);
                saveTransaction("Withdraw", amt);
            }
            break;

        case 3:
            printf("Enter deposit amount: ");
            scanf("%f", &amt);

            if (amt <= 0)
                printf("Invalid amount!\n");
            else {
                balance += amt;
                saveBalance(balance);

                printf("₹%.2f deposited successfully!\n", amt);
                saveTransaction("Deposit", amt);
            }
            break;

        case 4:
            showHistory();
            break;

        case 5: {
            int newPin, confirm;
            printf("Enter new PIN: ");
            scanf("%d", &newPin);

            printf("Confirm new PIN: ");
            scanf("%d", &confirm);

            if (newPin == confirm && newPin >= 1000 && newPin <= 9999) {
                pin = newPin;
                savePin(pin);

                printf("PIN changed successfully!\n");
            } else {
                printf("PIN mismatch or invalid!\n");
            }
            break;
        }

        case 6:
            printf("\nThank you for using ATM!\n");
            return 0;

        default:
            printf("Invalid choice!\n");
        }
    }

    return 0;
}
