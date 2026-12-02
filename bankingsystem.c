
#include <stdio.h>
#include <stdlib.h>

struct Account
{
    int accountNumber;
    char name[50];
    float balance;
};

// Function to save account information
void saveAccount(struct Account acc)
{
    FILE *fp = fopen("account.dat", "wb");

    if (fp == NULL)
    {
        printf("Error saving account!\n");
        return;
    }

    fwrite(&acc, sizeof(struct Account), 1, fp);

    fclose(fp);
}

// Function to deposit money
void deposit(struct Account *acc)
{
    float amount;

    printf("Enter amount to deposit: ");
    scanf("%f", &amount);

    if (amount <= 0)
    {
        printf("Invalid amount!\n");
        return;
    }

    acc->balance += amount;

    saveAccount(*acc);

    printf("Deposit successful!\n");
    printf("New Balance: %.2f\n", acc->balance);
}

// Function to withdraw money
void withdraw(struct Account *acc)
{
    float amount;

    printf("Enter amount to withdraw: ");
    scanf("%f", &amount);

    if (amount <= 0)
    {
        printf("Invalid amount!\n");
    }
    else if (amount > acc->balance)
    {
        printf("Insufficient balance!\n");
    }
    else
    {
        acc->balance -= amount;

        saveAccount(*acc);

        printf("Withdrawal successful!\n");
        printf("Remaining Balance: %.2f\n", acc->balance);
    }
}

// Function to check balance
void balanceEnquiry(struct Account acc)
{
    printf("\n--- Account Information ---\n");
    printf("Account Number: %d\n", acc.accountNumber);
    printf("Account Name: %s\n", acc.name);
    printf("Current Balance: %.2f\n", acc.balance);
}

// Main function
int main()
{
    struct Account acc;
    FILE *fp;

    // Check if account already exists
    fp = fopen("account.dat", "rb");

    if (fp == NULL)
    {
        // Create a new account
        printf("Welcome to the Banking System!\n");

        printf("Enter Account Number: ");
        scanf("%d", &acc.accountNumber);

        printf("Enter Account Holder Name: ");
        scanf(" %49[^\n]", acc.name);

        acc.balance = 0;

        saveAccount(acc);

        printf("\nAccount created successfully!\n");
    }
    else
    {
        fread(&acc, sizeof(struct Account), 1, fp);
        fclose(fp);

        printf("Welcome back, %s!\n", acc.name);
    }

    int choice;

    do
    {
        printf("\n===== BANKING SYSTEM =====\n");
        printf("1. Deposit\n");
        printf("2. Withdraw\n");
        printf("3. Balance Enquiry\n");
        printf("4. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                deposit(&acc);
                break;

            case 2:
                withdraw(&acc);
                break;

            case 3:
                balanceEnquiry(acc);
                break;

            case 4:
                printf("Thank you for using our Banking System!\n");
                break;

            default:
                printf("Invalid choice! Please try again.\n");
        }

    } while (choice != 4);

    return 0;
}
