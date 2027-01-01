#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Account {
    int accNumber;
    char name[50];
    double balance;
};


void createAccount();
void viewAllAccounts();
void searchAccount();
void depositMoney();
void withdrawMoney();
void deleteAccount();
int accountExists(int accNum);

const char *FILE_NAME = "accounts.dat";

int main() {
    int choice;

    while (1) {
        printf("\n================================\n");
        printf("      BANK MANAGEMENT SYSTEM         \n");
        printf(" =================================\n");
        printf("1. Create New Account\n");
        printf("2. View All Accounts\n");
        printf("3. Search Account / Check Balance\n");
        printf("4. Deposit Money\n");
        printf("5. Withdraw Money\n");
        printf("6. Delete Account\n");
        printf("7. Exit\n");
        printf("\n");
        printf("Enter your choice: ");
        
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Please enter a number.\n");
            while (getchar() != '\n'); 
            continue;
        }

        switch (choice) {
            case 1: createAccount(); break;
            case 2: viewAllAccounts(); break;
            case 3: searchAccount(); break;
            case 4: depositMoney(); break;
            case 5: withdrawMoney(); break;
            case 6: deleteAccount(); break;
            case 7:
                printf("\nThank you for using Bank Management System. Goodbye!\n");
                exit(0);
            default:
                printf("\nInvalid choice! Please select between 1 and 7.\n");
        }
    }
    return 0;
}


int accountExists(int accNum) {
    FILE *fp = fopen(FILE_NAME, "rb");
    if (fp == NULL) return 0;

    struct Account acc;
    while (fread(&acc, sizeof(struct Account), 1, fp)) {
        if (acc.accNumber == accNum) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

void createAccount() {
    struct Account acc;
    printf("\n--- Create New Account ---\n");
    printf("Enter Account Number: ");
    scanf("%d", &acc.accNumber);

    if (accountExists(acc.accNumber)) {
        printf("Error: Account Number %d already exists!\n", acc.accNumber);
        return;
    }

    printf("Enter Account Holder Name: ");
    getchar(); 
    fgets(acc.name, sizeof(acc.name), stdin);
    acc.name[strcspn(acc.name, "\n")] = 0; 

    printf("Enter Initial Deposit Amount: ");
    scanf("%lf", &acc.balance);

    if (acc.balance < 0) {
        printf("Error: Initial deposit cannot be negative!\n");
        return;
    }

    FILE *fp = fopen(FILE_NAME, "ab");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    fwrite(&acc, sizeof(struct Account), 1, fp);
    fclose(fp);
    printf("Success! Account created for %s.\n", acc.name);
}


void viewAllAccounts() {
    FILE *fp = fopen(FILE_NAME, "rb");
    if (fp == NULL) {
        printf("\nNo accounts found! Create an account first.\n");
        return;
    }

    struct Account acc;
    int count = 0;
    printf("\n------------------------------------------------------------\n");
    printf("%-15s %-25s %-15s\n", "Account No", "Account Holder", "Balance (BDT)");
    printf("------------------------------------------------------------\n");

    while (fread(&acc, sizeof(struct Account), 1, fp)) {
        printf("%-15d %-25s %-15.2lf\n", acc.accNumber, acc.name, acc.balance);
        count++;
    }

    if (count == 0) {
        printf("No records available.\n");
    }
    printf("------------------------------------------------\n");
    fclose(fp);
}


void searchAccount() {
    int accNum, found = 0;
    printf("\nEnter Account Number to search: ");
    scanf("%d", &accNum);

    FILE *fp = fopen(FILE_NAME, "rb");
    if (fp == NULL) {
        printf("No database found!\n");
        return;
    }

    struct Account acc;
    while (fread(&acc, sizeof(struct Account), 1, fp)) {
        if (acc.accNumber == accNum) {
            printf("\n--- Account Details ---\n");
            printf("Account Number : %d\n", acc.accNumber);
            printf("Holder Name    : %s\n", acc.name);
            printf("Current Balance: %.2lf BDT\n", acc.balance);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Account Number %d not found!\n", accNum);
    }
    fclose(fp);
}


void depositMoney() {
    int accNum, found = 0;
    double amount;

    printf("\nEnter Account Number: ");
    scanf("%d", &accNum);

    FILE *fp = fopen(FILE_NAME, "rb+");
    if (fp == NULL) {
        printf("No accounts found!\n");
        return;
    }

    struct Account acc;
    while (fread(&acc, sizeof(struct Account), 1, fp)) {
        if (acc.accNumber == accNum) {
            printf("Account Holder: %s | Current Balance: %.2lf\n", acc.name, acc.balance);
            printf("Enter Amount to Deposit: ");
            scanf("%lf", &amount);

            if (amount <= 0) {
                printf("Error: Deposit amount must be greater than 0!\n");
            } else {
                acc.balance += amount;
                
                fseek(fp, -(long)sizeof(struct Account), SEEK_CUR);
                fwrite(&acc, sizeof(struct Account), 1, fp);
                printf("Success! %.2lf deposited. New Balance: %.2lf BDT\n", amount, acc.balance);
            }
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Account Number %d not found!\n", accNum);
    }
    fclose(fp);
}


void withdrawMoney() {
    int accNum, found = 0;
    double amount;

    printf("\nEnter Account Number: ");
    scanf("%d", &accNum);

    FILE *fp = fopen(FILE_NAME, "rb+");
    if (fp == NULL) {
        printf("No accounts found!\n");
        return;
    }

    struct Account acc;
    while (fread(&acc, sizeof(struct Account), 1, fp)) {
        if (acc.accNumber == accNum) {
            printf("Account Holder: %s | Current Balance: %.2lf\n", acc.name, acc.balance);
            printf("Enter Amount to Withdraw: ");
            scanf("%lf", &amount);

            if (amount <= 0) {
                printf("Error: Withdrawal amount must be greater than 0!\n");
            } else if (amount > acc.balance) {
                printf("Error: Insufficient balance! Available: %.2lf BDT\n", acc.balance);
            } else {
                acc.balance -= amount;
                fseek(fp, -(long)sizeof(struct Account), SEEK_CUR);
                fwrite(&acc, sizeof(struct Account), 1, fp);
                printf("Success! %.2lf withdrawn. Remaining Balance: %.2lf BDT\n", amount, acc.balance);
            }
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Account Number %d not found!\n", accNum);
    }
    fclose(fp);
}

void deleteAccount() {
    int accNum, found = 0;
    printf("\nEnter Account Number to Delete: ");
    scanf("%d", &accNum);

    FILE *fp = fopen(FILE_NAME, "rb");
    if (fp == NULL) {
        printf("No accounts found!\n");
        return;
    }

    FILE *tempFp = fopen("temp.dat", "wb");
    if (tempFp == NULL) {
        printf("Error creating temporary file!\n");
        fclose(fp);
        return;
    }

    struct Account acc;
    while (fread(&acc, sizeof(struct Account), 1, fp)) {
        if (acc.accNumber == accNum) {
            found = 1; 
        } else {
            fwrite(&acc, sizeof(struct Account), 1, tempFp);
        }
    }

    fclose(fp);
    fclose(tempFp);

    if (found) {
        remove(FILE_NAME);
        rename("temp.dat", FILE_NAME);
        printf("Success! Account Number %d has been deleted.\n", accNum);
    } else {
        remove("temp.dat");
        printf("Account Number %d not found!\n", accNum);
    }
}