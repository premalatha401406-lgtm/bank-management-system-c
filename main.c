#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Structure Definition
struct clientData
{
    unsigned int acctNum;
    char lastName[15];
    char firstName[15];
    double balance;
    char mobile[15];
    int pin;
};

// Function Prototypes
unsigned int enterChoice(void);

void createTextFile(FILE *fPtr);
void addRecord(FILE *fPtr);
void updateRecord(FILE *fPtr);
void deleteRecord(FILE *fPtr);
void searchRecord(FILE *fPtr);
void displayAll(FILE *fPtr);
void transferMoney(FILE *fPtr);

void transactionLog(unsigned int acc,
                    char action[],
                    double amount);

// Main Function
int main()
{
    FILE *cfPtr;
    unsigned int choice;

    // Open existing file
    cfPtr = fopen("credit.dat", "rb+");

    // Create file if not exists
    if (cfPtr == NULL)
    {
        cfPtr = fopen("credit.dat", "wb+");

        if (cfPtr == NULL)
        {
            printf("File could not be opened.\n");
            exit(1);
        }

        struct clientData blankClient =
        {
            0, "", "", 0.0, "", 0
        };

        // Create 100 blank records
        for (int i = 0; i < 100; i++)
        {
            fwrite(&blankClient,
                   sizeof(struct clientData),
                   1,
                   cfPtr);
        }
    }

    printf("\n=====================================\n");
    printf("      BANK MANAGEMENT SYSTEM\n");
    printf("=====================================\n");

    while ((choice = enterChoice()) != 8)
    {
        switch (choice)
        {
            case 1:
                createTextFile(cfPtr);
                break;

            case 2:
                addRecord(cfPtr);
                break;

            case 3:
                updateRecord(cfPtr);
                break;

            case 4:
                deleteRecord(cfPtr);
                break;

            case 5:
                searchRecord(cfPtr);
                break;

            case 6:
                displayAll(cfPtr);
                break;

            case 7:
                transferMoney(cfPtr);
                break;

            default:
                printf("Invalid Choice.\n");
        }
    }

    fclose(cfPtr);

    printf("\nProgram Ended Successfully.\n");

    return 0;
}

// Menu Function
unsigned int enterChoice(void)
{
    unsigned int choice;

    printf("\n============== MENU ==============\n");

    printf("1. Store Accounts to Text File\n");
    printf("2. Add New Account\n");
    printf("3. Update Account\n");
    printf("4. Delete Account\n");
    printf("5. Search Account\n");
    printf("6. Display All Accounts\n");
    printf("7. Transfer Money\n");
    printf("8. Exit\n");

    printf("==================================\n");

    printf("Enter your choice: ");

    scanf("%u", &choice);

    return choice;
}

// Add Record
void addRecord(FILE *fPtr)
{
    struct clientData client =
    {
        0, "", "", 0.0, "", 0
    };

    unsigned int accountNum;

    printf("Enter account number (1-100): ");
    scanf("%u", &accountNum);

    // Validation
    if (accountNum < 1 || accountNum > 100)
    {
        printf("Invalid Account Number.\n");
        return;
    }

    // Move pointer
    fseek(fPtr,
          (accountNum - 1) *
          sizeof(struct clientData),
          SEEK_SET);

    fread(&client,
          sizeof(struct clientData),
          1,
          fPtr);

    if (client.acctNum != 0)
    {
        printf("Account already exists.\n");
        return;
    }

    printf("Enter First Name: ");
    scanf("%s", client.firstName);

    printf("Enter Last Name: ");
    scanf("%s", client.lastName);

    printf("Enter Balance: ");
    scanf("%lf", &client.balance);

    printf("Enter Mobile Number: ");
    scanf("%s", client.mobile);

    printf("Set 4-digit PIN: ");
    scanf("%d", &client.pin);

    client.acctNum = accountNum;

    // Move pointer again
    fseek(fPtr,
          (accountNum - 1) *
          sizeof(struct clientData),
          SEEK_SET);

    fwrite(&client,
           sizeof(struct clientData),
           1,
           fPtr);

    printf("Account Added Successfully.\n");

    transactionLog(accountNum,
                   "ACCOUNT CREATED",
                   client.balance);
}

// Update Record
void updateRecord(FILE *fPtr)
{
    struct clientData client =
    {
        0, "", "", 0.0, "", 0
    };

    unsigned int account;
    double amount;

    printf("Enter account number: ");
    scanf("%u", &account);

    // Move pointer
    fseek(fPtr,
          (account - 1) *
          sizeof(struct clientData),
          SEEK_SET);

    fread(&client,
          sizeof(struct clientData),
          1,
          fPtr);

    if (client.acctNum == 0)
    {
        printf("Account does not exist.\n");
        return;
    }

    printf("\nCurrent Balance : %.2f\n",
           client.balance);

    printf("Enter amount (+ deposit / - withdraw): ");

    scanf("%lf", &amount);

    // Balance Validation
    if (client.balance + amount < 0)
    {
        printf("Insufficient Balance.\n");
        return;
    }

    client.balance += amount;

    // IMPORTANT FIX
    // Avoid overflow warning
    fseek(fPtr,
          -(long)sizeof(struct clientData),
          SEEK_CUR);

    fwrite(&client,
           sizeof(struct clientData),
           1,
           fPtr);

    printf("Updated Balance : %.2f\n",
           client.balance);

    transactionLog(account,
                   "BALANCE UPDATED",
                   amount);
}

// Delete Record
void deleteRecord(FILE *fPtr)
{
    struct clientData client;

    struct clientData blankClient =
    {
        0, "", "", 0.0, "", 0
    };

    unsigned int account;

    printf("Enter account number to delete: ");
    scanf("%u", &account);

    fseek(fPtr,
          (account - 1) *
          sizeof(struct clientData),
          SEEK_SET);

    fread(&client,
          sizeof(struct clientData),
          1,
          fPtr);

    if (client.acctNum == 0)
    {
        printf("Account does not exist.\n");
        return;
    }

    fseek(fPtr,
          (account - 1) *
          sizeof(struct clientData),
          SEEK_SET);

    fwrite(&blankClient,
           sizeof(struct clientData),
           1,
           fPtr);

    printf("Account Deleted Successfully.\n");

    transactionLog(account,
                   "ACCOUNT DELETED",
                   0);
}

// Search Record
void searchRecord(FILE *fPtr)
{
    struct clientData client =
    {
        0, "", "", 0.0, "", 0
    };

    unsigned int account;

    printf("Enter account number to search: ");
    scanf("%u", &account);

    fseek(fPtr,
          (account - 1) *
          sizeof(struct clientData),
          SEEK_SET);

    fread(&client,
          sizeof(struct clientData),
          1,
          fPtr);

    if (client.acctNum == 0)
    {
        printf("Account Not Found.\n");
    }
    else
    {
        printf("\n========== ACCOUNT DETAILS ==========\n");

        printf("Account Number : %u\n",
               client.acctNum);

        printf("Name           : %s %s\n",
               client.firstName,
               client.lastName);

        printf("Balance        : %.2f\n",
               client.balance);

        printf("Mobile         : %s\n",
               client.mobile);

        printf("=====================================\n");
    }
}

// Display All Accounts
void displayAll(FILE *fPtr)
{
    struct clientData client;

    rewind(fPtr);

    printf("\n%-6s %-15s %-15s %-10s %-15s\n",
           "AccNo",
           "FirstName",
           "LastName",
           "Balance",
           "Mobile");

    printf("==============================================================\n");

    while (fread(&client,
                 sizeof(struct clientData),
                 1,
                 fPtr))
    {
        if (client.acctNum != 0)
        {
            printf("%-6u %-15s %-15s %-10.2f %-15s\n",
                   client.acctNum,
                   client.firstName,
                   client.lastName,
                   client.balance,
                   client.mobile);
        }
    }
}

// Transfer Money
void transferMoney(FILE *fPtr)
{
    struct clientData sender;
    struct clientData receiver;

    unsigned int senderAcc;
    unsigned int receiverAcc;

    double amount;

    printf("Enter Sender Account Number: ");
    scanf("%u", &senderAcc);

    printf("Enter Receiver Account Number: ");
    scanf("%u", &receiverAcc);

    printf("Enter Amount to Transfer: ");
    scanf("%lf", &amount);

    // Read Sender
    fseek(fPtr,
          (senderAcc - 1) *
          sizeof(struct clientData),
          SEEK_SET);

    fread(&sender,
          sizeof(struct clientData),
          1,
          fPtr);

    // Read Receiver
    fseek(fPtr,
          (receiverAcc - 1) *
          sizeof(struct clientData),
          SEEK_SET);

    fread(&receiver,
          sizeof(struct clientData),
          1,
          fPtr);

    // Validation
    if (sender.acctNum == 0 ||
        receiver.acctNum == 0)
    {
        printf("Invalid Account.\n");
        return;
    }

    if (sender.balance < amount)
    {
        printf("Insufficient Balance.\n");
        return;
    }

    // Transfer
    sender.balance -= amount;
    receiver.balance += amount;

    // Update Sender
    fseek(fPtr,
          (senderAcc - 1) *
          sizeof(struct clientData),
          SEEK_SET);

    fwrite(&sender,
           sizeof(struct clientData),
           1,
           fPtr);

    // Update Receiver
    fseek(fPtr,
          (receiverAcc - 1) *
          sizeof(struct clientData),
          SEEK_SET);

    fwrite(&receiver,
           sizeof(struct clientData),
           1,
           fPtr);

    printf("Transfer Successful.\n");

    transactionLog(senderAcc,
                   "TRANSFER SENT",
                   amount);

    transactionLog(receiverAcc,
                   "TRANSFER RECEIVED",
                   amount);
}

// Create Text File
void createTextFile(FILE *fPtr)
{
    FILE *writePtr;

    struct clientData client;

    writePtr = fopen("accounts.txt", "w");

    if (writePtr == NULL)
    {
        printf("File could not be opened.\n");
        return;
    }

    rewind(fPtr);

    fprintf(writePtr,
            "%-6s %-15s %-15s %-10s %-15s\n",
            "AccNo",
            "FirstName",
            "LastName",
            "Balance",
            "Mobile");

    while (fread(&client,
        
                 sizeof(struct clientData),
                 1,
                 fPtr))
    {
        if (client.acctNum != 0)
        {
            fprintf(writePtr,
                    "%-6u %-15s %-15s %-10.2f %-15s\n",
                    client.acctNum,
                    client.firstName,
                    client.lastName,
                    client.balance,
                    client.mobile);
        }
    }

    fclose(writePtr);

    printf("accounts.txt created successfully.\n");
}

// Transaction Log
void transactionLog(unsigned int acc,
                    char action[],
                    double amount)
{
    FILE *logPtr;

    time_t t;

    time(&t);

    logPtr = fopen("transactions.txt", "a");

    if (logPtr == NULL)
    {
        return;
    }

    fprintf(logPtr,
            "Time: %s"
            "Account: %u | "
            "Action: %s | "
            "Amount: %.2f\n",
            ctime(&t),
            acc,
            action,
            amount);

    fclose(logPtr);
}