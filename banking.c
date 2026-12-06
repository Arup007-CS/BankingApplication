// Banking Application - Git and GitHub Project
#include <stdio.h>
#include <string.h>
#include <time.h>

struct Account {
    int accNo;
    char name[50];
    float balance;
};

struct Account a;
char history[100][100];
int count = 0;

void record(char msg[]) {
    if (count < 100) {
        time_t t = time(NULL);
        struct tm *tm_info = localtime(&t);
        char date[30];

        strftime(date, sizeof(date),
                 "%d-%m-%Y %H:%M:%S", tm_info);

        sprintf(history[count++], "%s | %s", msg, date);
    }
}

void deposit() {
    float amt;
    printf("Enter deposit amount: ");
    scanf("%f", &amt);

    if (amt <= 0) {
        printf("Invalid amount!\n");
        return;
    }

    a.balance += amt;
    char msg[100];
    sprintf(msg, "Deposited: Rs. %.2f", amt);
    record(msg);

    printf("Deposit successful!\n");
}

void withdraw() {
    float amt;
    printf("Enter withdrawal amount: ");
    scanf("%f", &amt);

    if (amt <= 0)
        printf("Invalid amount!\n");
    else if (amt > a.balance)
        printf("Insufficient balance!\n");
    else {
        a.balance -= amt;
        char msg[100];
        sprintf(msg, "Withdrawn: Rs. %.2f", amt);
        record(msg);
        printf("Withdrawal successful!\n");
    }
}

void balance() {
    printf("Account Balance: Rs. %.2f\n", a.balance);
}

void accountDetails() {
    printf("\n--- Account Details ---\n");
    printf("Account Number: %d\n", a.accNo);
    printf("Customer Name: %s\n", a.name);
    printf("Balance: Rs. %.2f\n", a.balance);
}

void transactions() {
    printf("\n--- Transaction History ---\n");
    if (count == 0)
        printf("No transactions yet.\n");

    for (int i = 0; i < count; i++)
        printf("%d. %s\n", i + 1, history[i]);
}

int main() {
    int choice;

    printf("=== CREATE BANK ACCOUNT ===\n");
    printf("Enter Account Number: ");
    scanf("%d", &a.accNo);

    printf("Enter Customer Name: ");
    scanf(" %49[^\n]", a.name);

    a.balance = 0;

    printf("\nAccount created successfully!\n");

    do {
        printf("\n===== BANKING SYSTEM =====\n");
        printf("1. Deposit Money\n");
        printf("2. Withdraw Money\n");
        printf("3. Check Balance\n");
        printf("4. Transaction History\n");
        printf("5. Exit\n");
	printf("6. Account Details\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: deposit(); break;
            case 2: withdraw(); break;
            case 3: balance(); break;
            case 4: transactions(); break;
            case 5: printf("Thank you!\n"); break;
	case 6: accountDetails();
    break;
            default: printf("Invalid choice!\n");
        }
    } while (choice != 5);

    return 0;
}
