/*
 * ============================================================================
 *  Bank Account Management System
 *  Course   : 26GE005 - Problem Solving Using C (Mini Project)
 *  Team     : 14 (Bannari Amman Institute of Technology)
 *  Members  : RAGUL N S (7376261EC349)
 *             PRAVEEN SANKAR S (7376261EC343)
 *             MOULISHWARA G (7376261EC292)
 *  Faculty  : Dr. Saveetha R
 *
 *  Key Concepts (Module 1 & Module 2):
 *    - Data types, operators, expressions, switch, if-else, loops
 *    - Character arrays, strings and string handling functions
 *    - Modular functions with prototypes and parameter passing
 *    - Structures and typedef (Account, Transaction)
 *    - Pointers to structures (const Account *acc)
 *    - Binary file handling (fopen, fread, fwrite, fseek, fclose)
 *    - Input validation and file error handling
 * ============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>

/* ---------- Constants ---------- */
#define ACCOUNTS_FILE      "accounts.dat"
#define TRANSACTIONS_FILE  "transactions.dat"

#define NAME_LEN           40
#define TYPE_LEN           12
#define PHONE_LEN          15
#define TXN_TYPE_LEN       16
#define NOTE_LEN           40

#define MIN_ACC_NO         1001
#define SAVINGS_MIN_BAL    500.00
#define CURRENT_MIN_BAL    1000.00
#define MAX_TXN_AMOUNT     1000000.00

/* ---------- Data Structures ---------- */
typedef struct {
    int    accNo;
    char   holderName[NAME_LEN];
    char   accountType[TYPE_LEN];
    char   phone[PHONE_LEN];
    double balance;
    int    isActive;              /* 1 = Active, 0 = Closed */
} Account;

typedef struct {
    int    accNo;
    char   type[TXN_TYPE_LEN];    /* OPENING, DEPOSIT, WITHDRAW, etc. */
    double amount;
    double balanceAfter;
    char   note[NOTE_LEN];
} Transaction;

/* ---------- Function Prototypes ---------- */
/* Input & validation helpers */
void   readLine(char *buffer, int size);
int    readInt(const char *prompt, int *outValue);
int    readDouble(const char *prompt, double *outValue);
int    isValidName(const char *name);
int    isValidPhone(const char *phone);
double getMinBalance(const char *accountType);

/* File & record helpers */
int    accountExists(int accNo);
int    findAccountByNo(int accNo, Account *outAcc, long *outOffset);
int    saveAccountUpdate(const Account *acc, long offset);
void   logTransaction(int accNo, const char *type, double amount,
                      double balanceAfter, const char *note);
void   printAccountSummary(const Account *acc);

/* Core menu operations */
void   createAccount(void);
void   displayAllAccounts(void);
void   searchAccount(void);
void   depositMoney(void);
void   withdrawMoney(void);
void   transferMoney(void);
void   viewTransactions(void);
void   closeAccount(void);
void   displayMenu(void);

/* ============================================================================
 *  Input & Validation Helpers
 * ============================================================================ */

/* Reads a line safely using fgets() and trims leading/trailing whitespace. */
void readLine(char *buffer, int size)
{
    size_t len;
    size_t start = 0;

    if (fgets(buffer, size, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }

    len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    } else {
        /* Discard remaining characters if input exceeded buffer size */
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
            /* intentionally empty */
        }
    }

    /* Trim trailing whitespace */
    len = strlen(buffer);
    while (len > 0 && isspace((unsigned char)buffer[len - 1])) {
        buffer[--len] = '\0';
    }

    /* Trim leading whitespace */
    while (buffer[start] != '\0' && isspace((unsigned char)buffer[start])) {
        start++;
    }
    if (start > 0) {
        memmove(buffer, buffer + start, strlen(buffer + start) + 1);
    }
}

/* Safely parses an integer from a full input line. Returns 1 on success. */
int readInt(const char *prompt, int *outValue)
{
    char buf[64];
    char *endPtr;
    long val;

    printf("%s", prompt);
    readLine(buf, (int)sizeof(buf));
    if (buf[0] == '\0') {
        return 0;
    }

    val = strtol(buf, &endPtr, 10);
    if (*endPtr != '\0' || val < INT_MIN || val > INT_MAX) {
        return 0;
    }

    *outValue = (int)val;
    return 1;
}

/* Safely parses a floating-point amount. Returns 1 on success. */
int readDouble(const char *prompt, double *outValue)
{
    char buf[64];
    char *endPtr;
    double val;

    printf("%s", prompt);
    readLine(buf, (int)sizeof(buf));
    if (buf[0] == '\0') {
        return 0;
    }

    val = strtod(buf, &endPtr);
    if (*endPtr != '\0' || val != val || val > 1e300 || val < -1e300) {
        return 0;
    }

    *outValue = val;
    return 1;
}

/* Validates that holder name is non-empty and contains only letters/spaces. */
int isValidName(const char *name)
{
    int hasLetter = 0;
    int i;

    for (i = 0; name[i] != '\0'; i++) {
        unsigned char c = (unsigned char)name[i];
        if (isalpha(c)) {
            hasLetter = 1;
        } else if (c != ' ') {
            return 0;
        }
    }
    return hasLetter;
}

/* Validates that phone number contains exactly 10 numeric digits. */
int isValidPhone(const char *phone)
{
    int i;
    if (strlen(phone) != 10) {
        return 0;
    }
    for (i = 0; i < 10; i++) {
        if (!isdigit((unsigned char)phone[i])) {
            return 0;
        }
    }
    return 1;
}

/* Returns required minimum balance for a given account type. */
double getMinBalance(const char *accountType)
{
    if (strcmp(accountType, "Current") == 0) {
        return CURRENT_MIN_BAL;
    }
    return SAVINGS_MIN_BAL;
}

/* ============================================================================
 *  File & Record Helpers
 * ============================================================================ */

/* Returns 1 if an account number already exists (active or closed). */
int accountExists(int accNo)
{
    Account acc;
    FILE *fp = fopen(ACCOUNTS_FILE, "rb");
    if (fp == NULL) {
        return 0;   /* Data file not created yet */
    }

    while (fread(&acc, sizeof(Account), 1, fp) == 1) {
        if (acc.accNo == accNo) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

/*
 * Searches for an account by number.
 * If found, copies record into *outAcc, stores its byte offset in *outOffset,
 * and returns 1. Returns 0 if not found or file missing.
 */
int findAccountByNo(int accNo, Account *outAcc, long *outOffset)
{
    Account temp;
    long pos = 0;
    FILE *fp = fopen(ACCOUNTS_FILE, "rb");
    if (fp == NULL) {
        return 0;
    }

    while (fread(&temp, sizeof(Account), 1, fp) == 1) {
        if (temp.accNo == accNo) {
            if (outAcc != NULL) {
                *outAcc = temp;
            }
            if (outOffset != NULL) {
                *outOffset = pos;
            }
            fclose(fp);
            return 1;
        }
        pos += (long)sizeof(Account);
    }

    fclose(fp);
    return 0;
}

/* Overwrites an existing account record at the given file byte offset. */
int saveAccountUpdate(const Account *acc, long offset)
{
    FILE *fp = fopen(ACCOUNTS_FILE, "r+b");
    if (fp == NULL) {
        printf("Error: unable to open %s for update.\n", ACCOUNTS_FILE);
        return 0;
    }

    if (fseek(fp, offset, SEEK_SET) != 0) {
        printf("Error: failed to locate account record.\n");
        fclose(fp);
        return 0;
    }

    if (fwrite(acc, sizeof(Account), 1, fp) != 1) {
        printf("Error: failed to write updated account record.\n");
        fclose(fp);
        return 0;
    }

    fclose(fp);
    return 1;
}

/* Appends a transaction record to the binary transaction history file. */
void logTransaction(int accNo, const char *type, double amount,
                    double balanceAfter, const char *note)
{
    Transaction txn;
    FILE *fp;

    memset(&txn, 0, sizeof(Transaction));
    txn.accNo = accNo;
    strncpy(txn.type, type, TXN_TYPE_LEN - 1);
    txn.amount = amount;
    txn.balanceAfter = balanceAfter;
    strncpy(txn.note, note, NOTE_LEN - 1);

    fp = fopen(TRANSACTIONS_FILE, "ab");
    if (fp == NULL) {
        printf("Warning: could not record transaction in %s.\n",
               TRANSACTIONS_FILE);
        return;
    }

    if (fwrite(&txn, sizeof(Transaction), 1, fp) != 1) {
        printf("Warning: failed to write transaction entry.\n");
    }
    fclose(fp);
}

/* Displays formatted account details using a pointer to const Account. */
void printAccountSummary(const Account *acc)
{
    printf("\n----------- ACCOUNT SUMMARY -----------\n");
    printf("Account Number : %d\n", acc->accNo);
    printf("Holder Name    : %s\n", acc->holderName);
    printf("Account Type   : %s\n", acc->accountType);
    printf("Phone Number   : %s\n", acc->phone);
    printf("Current Balance: Rs. %.2f\n", acc->balance);
    printf("Min. Balance   : Rs. %.2f\n", getMinBalance(acc->accountType));
    printf("Status         : %s\n", acc->isActive ? "Active" : "Closed");
    printf("---------------------------------------\n");
}

/* ============================================================================
 *  Core Menu Operations
 * ============================================================================ */

/* Option 1: Creates and validates a new bank account. */
void createAccount(void)
{
    Account acc;
    int typeChoice;
    double minBal;
    FILE *fp;

    memset(&acc, 0, sizeof(Account));
    printf("\n--- Create New Account ---\n");

    if (!readInt("Enter Account Number (>= 1001): ", &acc.accNo) ||
        acc.accNo < MIN_ACC_NO) {
        printf("Error: account number must be an integer >= %d.\n", MIN_ACC_NO);
        return;
    }

    if (accountExists(acc.accNo)) {
        printf("Error: account number %d already exists.\n", acc.accNo);
        return;
    }

    printf("Enter Holder Name             : ");
    readLine(acc.holderName, NAME_LEN);
    if (!isValidName(acc.holderName)) {
        printf("Error: name must contain only letters and spaces.\n");
        return;
    }

    printf("Account Type (1. Savings / 2. Current)\n");
    if (!readInt("Select Type (1 or 2)          : ", &typeChoice) ||
        (typeChoice != 1 && typeChoice != 2)) {
        printf("Error: invalid account type selection.\n");
        return;
    }

    if (typeChoice == 1) {
        strcpy(acc.accountType, "Savings");
    } else {
        strcpy(acc.accountType, "Current");
    }

    printf("Enter 10-digit Phone Number   : ");
    readLine(acc.phone, PHONE_LEN);
    if (!isValidPhone(acc.phone)) {
        printf("Error: phone number must contain exactly 10 digits.\n");
        return;
    }

    minBal = getMinBalance(acc.accountType);
    printf("Minimum opening deposit for %s is Rs. %.2f\n",
           acc.accountType, minBal);
    if (!readDouble("Enter Initial Deposit (Rs.)   : ", &acc.balance) ||
        acc.balance < minBal || acc.balance > MAX_TXN_AMOUNT) {
        printf("Error: initial deposit must be between Rs. %.2f and Rs. %.2f.\n",
               minBal, MAX_TXN_AMOUNT);
        return;
    }

    acc.isActive = 1;

    fp = fopen(ACCOUNTS_FILE, "ab");
    if (fp == NULL) {
        printf("Error: unable to open %s for writing.\n", ACCOUNTS_FILE);
        return;
    }

    if (fwrite(&acc, sizeof(Account), 1, fp) != 1) {
        printf("Error: failed to save account record.\n");
        fclose(fp);
        return;
    }
    fclose(fp);

    logTransaction(acc.accNo, "OPENING", acc.balance, acc.balance,
                   "Initial opening deposit");
    printf("Account %d created successfully for %s.\n",
           acc.accNo, acc.holderName);
}

/* Option 2: Displays a table of all accounts stored in the binary file. */
void displayAllAccounts(void)
{
    Account acc;
    int total = 0;
    int active = 0;
    FILE *fp = fopen(ACCOUNTS_FILE, "rb");

    if (fp == NULL) {
        printf("\nNo accounts found yet. Create an account first.\n");
        return;
    }

    printf("\n%-7s %-20s %-9s %-12s %12s %-8s\n",
           "AccNo", "Holder Name", "Type", "Phone", "Balance(Rs)", "Status");
    printf("-------------------------------------------------------------------------\n");

    while (fread(&acc, sizeof(Account), 1, fp) == 1) {
        printf("%-7d %-20.20s %-9s %-12s %12.2f %-8s\n",
               acc.accNo,
               acc.holderName,
               acc.accountType,
               acc.phone,
               acc.balance,
               acc.isActive ? "Active" : "Closed");
        total++;
        if (acc.isActive) {
            active++;
        }
    }
    fclose(fp);

    printf("-------------------------------------------------------------------------\n");
    printf("Total accounts: %d  (Active: %d, Closed: %d)\n",
           total, active, total - active);
}

/* Option 3: Searches for an account by number and displays its summary. */
void searchAccount(void)
{
    Account acc;
    int accNo;

    printf("\n--- Search Account ---\n");
    if (!readInt("Enter Account Number: ", &accNo)) {
        printf("Error: invalid account number.\n");
        return;
    }

    if (!findAccountByNo(accNo, &acc, NULL)) {
        printf("Account number %d not found.\n", accNo);
        return;
    }

    printAccountSummary(&acc);
}

/* Option 4: Deposits a validated amount into an active account. */
void depositMoney(void)
{
    Account acc;
    long offset = 0;
    int accNo;
    double amount;

    printf("\n--- Deposit Money ---\n");
    if (!readInt("Enter Account Number: ", &accNo)) {
        printf("Error: invalid account number.\n");
        return;
    }

    if (!findAccountByNo(accNo, &acc, &offset)) {
        printf("Account number %d not found.\n", accNo);
        return;
    }

    if (!acc.isActive) {
        printf("Error: account %d is closed. Deposit rejected.\n", accNo);
        return;
    }

    if (!readDouble("Enter Deposit Amount (Rs.): ", &amount) ||
        amount <= 0.0 || amount > MAX_TXN_AMOUNT) {
        printf("Error: amount must be between Rs. 0.01 and Rs. %.2f.\n",
               MAX_TXN_AMOUNT);
        return;
    }

    acc.balance += amount;
    if (!saveAccountUpdate(&acc, offset)) {
        return;
    }

    logTransaction(acc.accNo, "DEPOSIT", amount, acc.balance, "Cash deposit");
    printf("Deposit successful. Updated balance: Rs. %.2f\n", acc.balance);
}

/* Option 5: Withdraws money while enforcing account minimum balance rules. */
void withdrawMoney(void)
{
    Account acc;
    long offset = 0;
    int accNo;
    double amount;
    double minBal;

    printf("\n--- Withdraw Money ---\n");
    if (!readInt("Enter Account Number: ", &accNo)) {
        printf("Error: invalid account number.\n");
        return;
    }

    if (!findAccountByNo(accNo, &acc, &offset)) {
        printf("Account number %d not found.\n", accNo);
        return;
    }

    if (!acc.isActive) {
        printf("Error: account %d is closed. Withdrawal rejected.\n", accNo);
        return;
    }

    if (!readDouble("Enter Withdrawal Amount (Rs.): ", &amount) ||
        amount <= 0.0 || amount > MAX_TXN_AMOUNT) {
        printf("Error: amount must be between Rs. 0.01 and Rs. %.2f.\n",
               MAX_TXN_AMOUNT);
        return;
    }

    minBal = getMinBalance(acc.accountType);
    if (acc.balance - amount < minBal) {
        printf("Error: insufficient funds. %s requires min. balance Rs. %.2f\n",
               acc.accountType, minBal);
        printf("Maximum withdrawable amount: Rs. %.2f\n",
               acc.balance - minBal > 0.0 ? acc.balance - minBal : 0.0);
        return;
    }

    acc.balance -= amount;
    if (!saveAccountUpdate(&acc, offset)) {
        return;
    }

    logTransaction(acc.accNo, "WITHDRAW", amount, acc.balance, "Cash withdrawal");
    printf("Withdrawal successful. Remaining balance: Rs. %.2f\n", acc.balance);
}

/* Option 6: Transfers money safely between two distinct active accounts. */
void transferMoney(void)
{
    Account src, dest;
    long srcOffset = 0, destOffset = 0;
    int srcNo, destNo;
    double amount, minBal;
    char note[NOTE_LEN];

    printf("\n--- Transfer Money ---\n");
    if (!readInt("Enter Source Account Number     : ", &srcNo) ||
        !readInt("Enter Destination Account Number: ", &destNo)) {
        printf("Error: invalid account number.\n");
        return;
    }

    if (srcNo == destNo) {
        printf("Error: source and destination accounts cannot be the same.\n");
        return;
    }

    if (!findAccountByNo(srcNo, &src, &srcOffset)) {
        printf("Source account %d not found.\n", srcNo);
        return;
    }
    if (!findAccountByNo(destNo, &dest, &destOffset)) {
        printf("Destination account %d not found.\n", destNo);
        return;
    }

    if (!src.isActive || !dest.isActive) {
        printf("Error: both accounts must be active for a transfer.\n");
        return;
    }

    if (!readDouble("Enter Transfer Amount (Rs.)     : ", &amount) ||
        amount <= 0.0 || amount > MAX_TXN_AMOUNT) {
        printf("Error: amount must be between Rs. 0.01 and Rs. %.2f.\n",
               MAX_TXN_AMOUNT);
        return;
    }

    minBal = getMinBalance(src.accountType);
    if (src.balance - amount < minBal) {
        printf("Error: insufficient funds in %d (min. balance Rs. %.2f).\n",
               src.accNo, minBal);
        return;
    }

    src.balance -= amount;
    dest.balance += amount;

    if (!saveAccountUpdate(&src, srcOffset)) {
        return;
    }
    if (!saveAccountUpdate(&dest, destOffset)) {
        /* Roll back source account if destination write fails */
        src.balance += amount;
        saveAccountUpdate(&src, srcOffset);
        return;
    }

    snprintf(note, sizeof(note), "To account %d", dest.accNo);
    logTransaction(src.accNo, "TRANSFER_OUT", amount, src.balance, note);

    snprintf(note, sizeof(note), "From account %d", src.accNo);
    logTransaction(dest.accNo, "TRANSFER_IN", amount, dest.balance, note);

    printf("Transferred Rs. %.2f from %d to %d.\n",
           amount, src.accNo, dest.accNo);
    printf("Source balance: Rs. %.2f | Destination balance: Rs. %.2f\n",
           src.balance, dest.balance);
}

/* Option 7: Prints transaction history (mini statement) for an account. */
void viewTransactions(void)
{
    Transaction txn;
    Account acc;
    int accNo;
    int count = 0;
    FILE *fp;

    printf("\n--- Transaction History (Mini Statement) ---\n");
    if (!readInt("Enter Account Number: ", &accNo)) {
        printf("Error: invalid account number.\n");
        return;
    }

    if (!findAccountByNo(accNo, &acc, NULL)) {
        printf("Account number %d not found.\n", accNo);
        return;
    }

    fp = fopen(TRANSACTIONS_FILE, "rb");
    if (fp == NULL) {
        printf("No transaction history recorded yet.\n");
        return;
    }

    printf("\nMini Statement for %d - %s (%s)\n",
           acc.accNo, acc.holderName, acc.isActive ? "Active" : "Closed");
    printf("%-14s %12s %14s  %s\n",
           "Type", "Amount(Rs)", "Balance(Rs)", "Note");
    printf("-----------------------------------------------------------------\n");

    while (fread(&txn, sizeof(Transaction), 1, fp) == 1) {
        if (txn.accNo == accNo) {
            printf("%-14s %12.2f %14.2f  %s\n",
                   txn.type, txn.amount, txn.balanceAfter, txn.note);
            count++;
        }
    }
    fclose(fp);

    printf("-----------------------------------------------------------------\n");
    printf("Total transactions: %d\n", count);
}

/* Option 8: Soft-closes an active account and records final settlement. */
void closeAccount(void)
{
    Account acc;
    long offset = 0;
    int accNo;
    char confirm[16];
    double payout;

    printf("\n--- Close Account ---\n");
    if (!readInt("Enter Account Number to close: ", &accNo)) {
        printf("Error: invalid account number.\n");
        return;
    }

    if (!findAccountByNo(accNo, &acc, &offset)) {
        printf("Account number %d not found.\n", accNo);
        return;
    }

    if (!acc.isActive) {
        printf("Account %d is already closed.\n", accNo);
        return;
    }

    printf("Holder: %s | Balance: Rs. %.2f\n", acc.holderName, acc.balance);
    printf("Confirm closure? (y/n): ");
    readLine(confirm, (int)sizeof(confirm));
    if (confirm[0] != 'y' && confirm[0] != 'Y') {
        printf("Account closure cancelled.\n");
        return;
    }

    payout = acc.balance;
    acc.balance = 0.0;
    acc.isActive = 0;

    if (!saveAccountUpdate(&acc, offset)) {
        return;
    }

    logTransaction(acc.accNo, "CLOSE", payout, 0.0, "Final payout on closure");
    printf("Account %d closed. Final payout amount: Rs. %.2f\n",
           acc.accNo, payout);
}

/* Prints the main menu options. */
void displayMenu(void)
{
    printf("\n===== BANK ACCOUNT MANAGEMENT SYSTEM =====\n");
    printf("1. Create New Account\n");
    printf("2. Display All Accounts\n");
    printf("3. Search Account Summary\n");
    printf("4. Deposit Money\n");
    printf("5. Withdraw Money\n");
    printf("6. Transfer Money\n");
    printf("7. View Transaction History\n");
    printf("8. Close Account\n");
    printf("9. Exit\n");
}

/* ============================================================================
 *  Main Function
 * ============================================================================ */
int main(void)
{
    int choice = 0;

    do {
        displayMenu();
        if (!readInt("Enter your choice (1-9): ", &choice)) {
            if (feof(stdin)) {
                printf("\nEnd of input reached. Exiting.\n");
                break;
            }
            printf("Invalid input. Please enter a number from 1 to 9.\n");
            continue;
        }

        switch (choice) {
            case 1: createAccount();      break;
            case 2: displayAllAccounts(); break;
            case 3: searchAccount();      break;
            case 4: depositMoney();       break;
            case 5: withdrawMoney();      break;
            case 6: transferMoney();      break;
            case 7: viewTransactions();   break;
            case 8: closeAccount();       break;
            case 9: printf("Thank you for using Bank Account Management System.\n");
                    break;
            default:
                    printf("Invalid choice. Please select an option between 1 and 9.\n");
        }
    } while (choice != 9);

    return 0;
}
