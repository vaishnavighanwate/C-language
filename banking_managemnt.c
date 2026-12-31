#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct Transaction
{
    int transactionId;
    char type[15];
    float amount;
    float balanceAfter;
    char dateTime[30];
    struct Transaction *next;
} Transaction;

typedef struct Customer
{
    char name[50];
    char address[100];
    char phone[15];
    char email[50];
    char accountType[15];
    char dob[15];
    char openingDate[20];
    char accountNumber[17];
    char pin[5];
    float balance;
    Transaction *transactions;
    struct Customer *next;
} Customer;

/* Function Declarations */
void createAccount(Customer **head);
void updateAccount(Customer *head);
void deleteAccount(Customer **head);
void viewAccount(Customer *head);
void viewAllAccounts(Customer *head);
void depositMoney(Customer *head);
void withdrawMoney(Customer *head);
void viewTransactionHistory(Customer *head);
void saveData(Customer *head);
void loadData(Customer **head);
void freeMemory(Customer *head);

// Create new account 
void createAccount(Customer **head)
{
    Customer *newCustomer;
    Customer *temp;
    unsigned long accountValue;
    int accountExists;
    time_t now;
    struct tm *currentDate;

    newCustomer=(Customer*)malloc(sizeof(Customer));

    if(newCustomer == NULL)
    {
        printf("Memory allocation failed\n");
        return;
    }

    printf("Enter customer name\n ");
    scanf(" %[^\n]", newCustomer->name);

    printf("Enter address\n");
    scanf(" %[^\n]", newCustomer->address);

    printf("Enter phone number\n");
    scanf("%s", newCustomer->phone);

    printf("Enter email address\n ");
    scanf("%s", newCustomer->email);

    printf("Enter DOB (DD/MM/YYYY)\n ");
    scanf("%s", newCustomer->dob);

    printf("Enter account type (Savings/Current): ");
    scanf("%s", newCustomer->accountType);

    if(strcmp(newCustomer->accountType, "Savings") != 0 &&
       strcmp(newCustomer->accountType, "Current") != 0)
    {
        printf("Invalid account type\n");
        free(newCustomer);
        return;
    }

    printf("Enter opening balance (minimum 2000)\n ");
    scanf("%f", &newCustomer->balance);

    if(newCustomer->balance < 2000)
    {
        printf("Minimum balance must be 2000\n");
        free(newCustomer);
        return;
    }
    accountValue = (unsigned long)time(NULL);

    do
    {
        sprintf(newCustomer->accountNumber, "%016lu", accountValue);
        accountExists = 0;
        temp = *head;

        while(temp != NULL)
        {
            if(strcmp(temp->accountNumber, newCustomer->accountNumber) == 0)
            {
                accountValue++;
                accountExists = 1;
                break;
            }
            temp = temp->next;
        }
    } while(accountExists);
    sprintf(newCustomer->pin, "%04lu",
            ((unsigned long)time(NULL) % 9000) + 1000);

    now = time(NULL);
    currentDate = localtime(&now);

    strftime(newCustomer->openingDate, sizeof(newCustomer->openingDate),
             "%d/%m/%Y", currentDate);

    newCustomer->transactions = NULL;
    newCustomer->next = NULL;

    if(*head == NULL)
    {
        *head = newCustomer;
    }
    else
    {
        temp = *head;

        while(temp->next != NULL)
        {
            temp = temp->next;
        }

        temp->next = newCustomer;
    }

    printf("\nAccount Created Successfully\n");
    printf("Account Number = %s\n", newCustomer->accountNumber);
    printf("Generated PIN  = %s\n", newCustomer->pin);
}

// Update Account Details
void updateAccount(Customer *head)
{
    Customer *temp;
    char accNo[17];
    char pin[5];
    int choice;
    char newType[15];

    printf("\nEnter Account Number\n ");
    scanf("%16s", accNo);

    temp = head;

    while(temp != NULL)
    {
        if(strcmp(temp->accountNumber, accNo) == 0)
        {
            break;
        }

        temp = temp->next;
    }

    if(temp == NULL)
    {
        printf("Account Not Found!\n");
        return;
    }

    printf("Enter 4-digit PIN\n ");
    scanf("%s", pin);

    if(strcmp(temp->pin, pin) != 0)
    {
        printf("Incorrect PIN!\n");
        return;
    }

    do
    {
        printf("\n===== UPDATE ACCOUNT DETAILS =====\n");
        printf("1. Update Name\n");
        printf("2. Update Address\n");
        printf("3. Update Phone Number\n");
        printf("4. Update Email\n");
        printf("5. Update Date of Birth\n");
        printf("6. Update Account Type\n");
        printf("0. Back to Main Menu\n");

        printf("Enter your choice\n ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                printf("Enter New Name\n ");
                scanf(" %[^\n]", temp->name);
                break;

            case 2:
                printf("Enter New Address\n ");
                scanf(" %[^\n]", temp->address);
                break;

            case 3:
                printf("Enter New Phone Number\n ");
                scanf("%s", temp->phone);
                break;

            case 4:
                printf("Enter New Email\n ");
                scanf("%s", temp->email);
                break;

            case 5:
                printf("Enter New Date of Birth (DD/MM/YYYY)\n ");
                scanf("%s", temp->dob);
                break;

            case 6:
                printf("Enter New Account Type (Savings/Current): ");
                scanf("%s", newType);

                if(strcmp(newType, "Savings") == 0 ||
                   strcmp(newType, "Current") == 0)
                {
                    strcpy(temp->accountType, newType);
                    printf("Account Type Updated Successfully\n");
                }
                else
                {
                    printf("Invalid Account Type\n");
                }
                break;

            case 0:
                printf("Returning to Main Menu...\n");
                break;

            default:
                printf("Invalid Choice\n");
        }

    } while(choice != 0);
}


// delete account

void deleteAccount(Customer **head)
{
    Customer *temp;
    Customer *prev = NULL;
    Transaction *t;

    char accNo[17];
    char pin[5];
    char confirm;

    if(*head == NULL)
    {
        printf("No Accounts Available\n");
        return;
    }

    printf("Enter Account Number\n");
    scanf("%16s", accNo);

    temp = *head;

    while(temp != NULL)
    {
        if(strcmp(temp->accountNumber, accNo)== 0)
        {
            break;
        }

        prev = temp;
        temp = temp->next;
    }

    if(temp== NULL)
    {
        printf("Account Not Found\n");
        return;
    }

    printf("Enter Account PIN ");
    scanf("%s", pin);

    if(strcmp(temp->pin, pin) != 0)
    {
        printf("Incorrect PIN!\n");
        return;
    }

    printf("\n===== ACCOUNT DETAILS =====\n");
    printf("Account Number : %s\n", temp->accountNumber);
    printf("Customer Name  : %s\n", temp->name);
    printf("Account Type   : %s\n", temp->accountType);
    printf("Balance        : %.2f\n", temp->balance);
    printf("Phone Number   : %s\n", temp->phone);

    printf("\nAre you sure you want to delete this account? (Y/N): ");
    scanf(" %c", &confirm);

    if(confirm == 'Y' || confirm == 'y')
    {
        if(prev == NULL)
        {
            *head = temp->next;
        }
        else
        {
            prev->next = temp->next;
        }

        t = temp->transactions;

        while(t != NULL)
        {
            Transaction *t1 = t;
            t = t->next;
            free(t1);
        }

        free(temp);

        printf("Account Deleted Successfully\n");
    }
    else if(confirm == 'N' || confirm == 'n')
    {
        printf("Account Deletion Cancelled\n");
    }
    else
    {
        printf("Invalid Confirmation\n");
    }
}
// View an Account Details
void viewAccount(Customer *head)
{
    Customer *temp;
    char accNo[17];
    char pin[5];

    if(head == NULL)
    {
        printf("No Accounts Available\n");
        return;
    }

    printf("Enter Account Number\n");
    scanf("%16s", accNo);

    temp = head;

    while(temp != NULL)
    {
        if(strcmp(temp->accountNumber, accNo) == 0)
        {
            break;
        }

        temp = temp->next;
    }

    if(temp == NULL)
    {
        printf("Account Not Found!\n");
        return;
    }

    printf("Enter Account PIN: ");
    scanf("%s", pin);

    if(strcmp(temp->pin, pin) != 0)
    {
        printf("Incorrect PIN!\n");
        return;
    }

    printf("\n========== ACCOUNT DETAILS ==========\n");

    printf("1. Account Number      : %s\n", temp->accountNumber);
    printf("2. Customer Name       : %s\n", temp->name);
    printf("3. Account Type        : %s\n", temp->accountType);
    printf("4. Available Balance   : %.2f\n", temp->balance);
    printf("5. Date of Birth       : %s\n", temp->dob);
    printf("6. Contact Number      : %s\n", temp->phone);
    printf("7. Email Address       : %s\n", temp->email);
    printf("8. Residential Address : %s\n", temp->address);
    printf("9. Account Opening Date: %s\n", temp->openingDate);
    printf("10. Masked PIN         : ****\n");

    printf("=====================================\n");
}

void saveData(Customer *head)
{
    FILE *fp;
    Customer *temp;
    Transaction *t;

    Customer customerData;
    Transaction transactionData;

    int count;

    fp=fopen("customersDetails.dat", "wb");

    if(fp==NULL)
    {
        printf("File Opening Failed!\n");
        return;
    }

    temp=head;

    while(temp!=NULL)
    {
        customerData = *temp;

        customerData.transactions = NULL;
        customerData.next = NULL;

        fwrite(&customerData, sizeof(Customer), 1, fp);

        count = 0;
        t = temp->transactions;

        while(t != NULL)
        {
            count++;
            t = t->next;
        }
        fwrite(&count, sizeof(int), 1, fp);
        t = temp->transactions;
        while(t != NULL)
        {
            transactionData = *t;
            transactionData.next = NULL;
            fwrite(&transactionData, sizeof(Transaction), 1, fp);
            t = t->next;
        }
        temp = temp->next;
    }
    fclose(fp);
    printf("\nAccount Details Saved Successfully!\n");
}
void loadData(Customer **head)
{
    FILE *fp;

    Customer *newCustomer;
    Customer *temp;

    Transaction *newTransaction;
    Transaction *t;

    Customer customerData;
    Transaction transactionData;

    int count;
    int i;

    fp = fopen("customersDetails.dat", "rb");

    if(fp == NULL)
    {
        return;
    }

    while(fread(&customerData, sizeof(Customer), 1, fp) == 1)
    {
        if(fread(&count, sizeof(int), 1, fp) != 1 || count < 0)
        {
            break;
        }

        newCustomer = (Customer *)malloc(sizeof(Customer));

        if(newCustomer == NULL)
        {
            break;
        }

        *newCustomer = customerData;

        newCustomer->transactions = NULL;
        newCustomer->next = NULL;

        t = NULL;
        for(i = 0; i < count; i++)
        {
            if(fread(&transactionData, sizeof(Transaction), 1, fp) != 1)
            {
                break;
            }

            newTransaction = (Transaction *)malloc(sizeof(Transaction));

            if(newTransaction == NULL)
            {
                break;
            }

            *newTransaction = transactionData;
            newTransaction->next = NULL;

            if(newCustomer->transactions == NULL)
            {
                newCustomer->transactions = newTransaction;
            }
            else
            {
                t->next = newTransaction;
            }

            t = newTransaction;
        }
        if(i != count)
        {
            t = newCustomer->transactions;

            while(t != NULL)
            {
                Transaction *tempTransaction = t;
                t = t->next;
                free(tempTransaction);
            }

            free(newCustomer);
            break;
        }
        if(*head == NULL)
        {
            *head = newCustomer;
        }
        else
        {
            temp = *head;

            while(temp->next != NULL)
            {
                temp = temp->next;
            }

            temp->next = newCustomer;
        }
    }

    fclose(fp);
}
void freeMemory(Customer *head)
{
    Customer *temp;
    Transaction *t;
    Transaction *t1;

    while(head != NULL)
    {
        temp = head;
        head = head->next;

        t = temp->transactions;

        while(t != NULL)
        {
            t1 = t;
            t = t->next;
            free(t1);
        }

        free(temp);
    }
}

int main()
{
    int choice;
    Customer *head = NULL;

    loadData(&head);

    do
    {
        printf("\n");
        printf("+--------------------------------------+\n");
        printf("|       BANKING MANAGEMENT MENU        |\n");
        printf("+--------------------------------------+\n");
        printf("| 1. Create New Account                |\n");
        printf("| 2. Update Account Details            |\n");
        printf("| 3. Delete Account                    |\n");
        printf("| 4. View An Account's Details         |\n");
        printf("| 5. Deposit Money                     |\n");
        printf("| 6. Withdraw Money                    |\n");
        printf("| 7. View All Account Details          |\n");
        printf("| 8. Transaction History               |\n");
        printf("| 9. Save The Account Details          |\n");
        printf("| 0. Exit                              |\n");
        printf("+--------------------------------------+\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                createAccount(&head);
                break;

            case 2:
                updateAccount(head);
                break;

            case 3:
                deleteAccount(&head);
                break;

            case 4:
                viewAccount(head);
                break;

            case 5:
                depositMoney(head);
                break;

            case 6:
                withdrawMoney(head);
                break;

            case 7:
                viewAllAccounts(head);
                break;

            case 8:
                viewTransactionHistory(head);
                break;

            case 9:
                saveData(head);
                printf("Account details saved successfully!\n");
                break;

            case 0:
                saveData(head);
                freeMemory(head);
                printf("Thank you for using Banking Management System!\n");
                break;

            default:
                printf("Invalid choice! Please try again.\n");
        }

    } while(choice != 0);

    return 0;
}
void depositMoney(Customer *head)
{
    Customer *temp;
    Transaction *newTransaction;
    Transaction *t;

    char accNo[17];
    char pin[5];

    float amount;
    int id = 1;

    if(head == NULL)
    {
        printf("\nNo Accounts Available!\n");
        return;
    }
    printf("\nEnter Account Number: ");
    scanf("%16s", accNo);

    temp = head;

    while(temp != NULL)
    {
        if(strcmp(temp->accountNumber, accNo) == 0)
        {
            break;
        }

        temp = temp->next;
    }

    if(temp == NULL)
    {
        printf("\nAccount Not Found!\n");
        return;
    }

    printf("Enter Account PIN: ");
    scanf("%4s", pin);

    if(strcmp(temp->pin, pin) != 0)
    {
        printf("\nIncorrect PIN!\n");
        return;
    }

    printf("Enter Deposit Amount: ");
    scanf("%f", &amount);

    /* Validate Amount */
    if(amount <= 0)
    {
        printf("\nInvalid Deposit Amount!\n");
        return;
    }

    newTransaction = (Transaction *)malloc(sizeof(Transaction));

    if(newTransaction == NULL)
    {
        printf("\nMemory Allocation Failed!\n");
        return;
    }
    if(temp->transactions == NULL)
    {
        id = 1;
    }
    else
    {
        t = temp->transactions;

        while(t->next != NULL)
        {
            t = t->next;
        }

        id = t->transactionId + 1;
    }
    temp->balance = temp->balance + amount;
    newTransaction->transactionId = id;
    strcpy(newTransaction->type, "Deposit");
    newTransaction->amount = amount;

    newTransaction->balanceAfter = temp->balance;

    time_t now = time(NULL);
    struct tm *currentTime = localtime(&now);

    strftime(newTransaction->dateTime,
             sizeof(newTransaction->dateTime),
             "%d-%m-%Y %H:%M:%S",
             currentTime);

    newTransaction->next = NULL;
    if(temp->transactions == NULL)
    {
        temp->transactions = newTransaction;
    }
    else
    {
        t->next = newTransaction;
    }
    printf("\nMoney Deposited Successfully!\n");
    printf("Deposited Amount : %.2f\n", amount);
    printf("Updated Balance  : %.2f\n", temp->balance);
    printf("Transaction ID   : %d\n", id);
}

// Withdraw money

void withdrawMoney(Customer *head)
{
    Customer *temp;
    Transaction *newTransaction;
    Transaction *t;

    char accNo[17];
    char pin[5];

    float amount;
    int id = 1;
    if(head == NULL)
    {
        printf("\nNo Accounts Available!\n");
        return;
    }
    printf("\nEnter Account Number: ");
    scanf("%16s", accNo);
    temp = head;

    while(temp != NULL)
    {
        if(strcmp(temp->accountNumber, accNo) == 0)
        {
            break;
        }

        temp = temp->next;
    }

    if(temp == NULL)
    {
        printf("\nAccount Not Found!\n");
        return;
    }

    /* Verify PIN */
    printf("Enter Account PIN: ");
    scanf("%4s", pin);

    if(strcmp(temp->pin, pin) != 0)
    {
        printf("\nIncorrect PIN!\n");
        return;
    }

    /* Accept Withdrawal Amount */
    printf("Enter Withdrawal Amount: ");
    scanf("%f", &amount);
    if(amount <= 0)
    {
        printf("\nInvalid Withdrawal Amount!\n");
        return;
    }

    /* Check Available Balance */
    if(amount > temp->balance)
    {
        printf("\nInsufficient Balance!\n");
        printf("Available Balance: %.2f\n", temp->balance);
        return;
    }
    newTransaction = (Transaction *)malloc(sizeof(Transaction));

    if(newTransaction == NULL)
    {
        printf("\nMemory Allocation Failed!\n");
        return;
    }
    if(temp->transactions == NULL)
    {
        id = 1;
    }
    else
    {
        t = temp->transactions;

        while(t->next != NULL)
        {
            t = t->next;
        }

        id = t->transactionId + 1;
    }
    temp->balance = temp->balance - amount;


    newTransaction->transactionId = id;

    strcpy(newTransaction->type, "Withdraw");

    newTransaction->amount = amount;

    newTransaction->balanceAfter = temp->balance;

    time_t now = time(NULL);
    struct tm *currentTime = localtime(&now);

    strftime(newTransaction->dateTime,
             sizeof(newTransaction->dateTime),
             "%d-%m-%Y %H:%M:%S",
             currentTime);

    newTransaction->next = NULL;

    if(temp->transactions == NULL)
    {
        temp->transactions = newTransaction;
    }
    else
    {
        t->next = newTransaction;
    }

    printf("\nMoney Withdrawn Successfully!\n");
    printf("Withdrawn Amount = %.2f\n", amount);
    printf("Remaining Balance= %.2f\n", temp->balance);
    printf("Transaction ID = %d\n", id);
}

void viewAllAccounts(Customer *head)
{
    Customer *temp;

    if(head == NULL)
    {
        printf("\nNo Accounts Available!\n");
        return;
    }

    temp = head;

    printf("\n========== ALL CUSTOMER ACCOUNT DETAILS ==========\n");

    while(temp != NULL)
    {
        printf("\n---------------------------------------------\n");

        printf("Account Number   = %s\n", temp->accountNumber);
        printf("Customer Name    = %s\n", temp->name);
        printf("Account Type     = %s\n", temp->accountType);
        printf("Available Balance= %.2f\n", temp->balance);
        printf("Contact Number   = %s\n", temp->phone);
        printf("Email Address    = %s\n", temp->email);
        printf("Date of Birth    = %s\n", temp->dob);
        printf("Address          = %s\n", temp->address);
        printf("Opening Date     = %s\n", temp->openingDate);

        temp = temp->next;
    }

    printf("\n===============================================\n");
}

// TRANSACTION HISTORY
void viewTransactionHistory(Customer *head)
{
    Customer *temp;
    Transaction *t;

    char accNo[17];
    char pin[5];

    if(head == NULL)
    {
        printf("\nNo Accounts Available!\n");
        return;
    }
    printf("\nEnter Account Number: ");
    scanf("%16s", accNo);

    /* Search Account */
    temp = head;

    while(temp != NULL)
    {
        if(strcmp(temp->accountNumber, accNo) == 0)
        {
            break;
        }

        temp = temp->next;
    }

    if(temp == NULL)
    {
        printf("Account Not Found!\n");
        return;
    }

    printf("Enter Account PIN: ");
    scanf("%4s", pin);

    if(strcmp(temp->pin, pin) != 0)
    {
        printf("Incorrect PIN!\n");
        return;
    }
    if(temp->transactions == NULL)
    {
        printf("No Transaction History Available!\n");
        return;
    }
    printf("================ TRANSACTION HISTORY ================\n");

    printf("%-15s %-15s %-12s %-12s %-20s\n",
           "Transaction ID", "Type", "Amount", "Balance", "Date & Time");

    printf("--------------------------------------------------------------------------\n");

    t = temp->transactions;

    while(t != NULL)
    {
        printf("%-15d %-15s %-12.2f %-12.2f %-20s\n",
               t->transactionId,
               t->type,
               t->amount,
               t->balanceAfter,
               t->dateTime);

        t = t->next;
    }

    printf("--------------------------------------------------------------------------\n");
}
