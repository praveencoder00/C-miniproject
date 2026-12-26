# Bank Account Management System (in C)

A modular, menu-driven **Bank Account Management System** developed in C using **structures**, **pointers to structures**, **binary file handling**, and **robust input validation**.

> **Course:** 26GE005 — Problem Solving Using C (Mini Project)  
> **Institution:** Bannari Amman Institute of Technology, Sathyamangalam, Tamil Nadu  
> **Department:** Electronics and Communication Engineering  
> **Team Number:** 14  
> **Course Faculty:** Dr. Saveetha R  
> **Academic Year:** 2026–27 | Semester I  
> **Submission Date:** 26.12.2026

---

## Project Description

This mini project replaces manual account ledgers with a reliable command-line banking program written in standard C (C99). All customer account records and transaction logs are stored persistently in binary files (`accounts.dat` and `transactions.dat`) so that data remains safe across program restarts.

### Key Features

1. **Create New Account** — Supports **Savings** (minimum balance Rs. 500.00) and **Current** (minimum balance Rs. 1,000.00) accounts with duplicate account number prevention, alphabetic name validation, 10-digit phone number validation, and opening deposit checks.
2. **Display All Accounts** — Lists every stored account in a formatted table along with active/closed counts.
3. **Search Account Summary** — Finds an account by account number and prints its complete details using a structure pointer (`const Account *`).
4. **Deposit Money** — Validates active account status and positive deposit amount, updates balance in place with `fseek()`/`fwrite()`, and logs a `DEPOSIT` entry.
5. **Withdraw Money** — Enforces minimum balance rules for Savings and Current accounts and shows the maximum withdrawable amount when funds are insufficient.
6. **Transfer Money** — Transfers funds between two distinct active accounts with minimum balance verification, rollback if the destination write fails, and dual `TRANSFER_OUT` / `TRANSFER_IN` logging.
7. **View Transaction History (Mini Statement)** — Displays the chronological transaction ledger for any account from `transactions.dat`.
8. **Close Account** — Prompts for confirmation, marks the account as `Closed` (soft close preserving history), records the final payout transaction, and rejects future transactions on closed accounts.
9. **Safe Input Handling** — Uses `fgets()`, `strtol()`, and `strtod()` so non-numeric or malformed inputs never cause infinite input loops.

---

## Syllabus Concepts Used

| Concept | Usage in `bank_account.c` | Syllabus Module |
| --- | --- | --- |
| Data types, operators & expressions | Balance updates, min-balance checks, totals | Module 1 |
| Decision making & looping | `switch` menu, `do-while`, `while`, `for`, `if-else` validation | Module 1 |
| Character arrays & strings | `holderName`, `accountType`, `phone`, `note`, `strcmp`, `strcpy`, `strncpy`, `strlen` | Module 1 |
| Functions & prototypes | 20 modular functions separated into helpers and menu operations | Module 2 |
| Structures & `typedef` | `Account` and `Transaction` structures | Module 2 |
| Pointers & pointers to structures | `printAccountSummary(const Account *acc)`, `findAccountByNo()`, `saveAccountUpdate()` | Module 2 |
| Binary file handling | `fopen`, `fread`, `fwrite`, `fseek`, `fclose` on `accounts.dat` and `transactions.dat` | Module 2 |
| Validation & error handling | `NULL` file checks, duplicate ID check, phone/name/balance checks, rollback on write error | Module 2 |

---

## Repository Structure

```text
bank-account-management-c/
├── bank_account.c          # Complete modular C source code
├── Makefile                # Optional build script (make / make run / make clean)
├── .gitignore              # Excludes compiled binaries and runtime .dat files
├── README.md               # Project documentation
└── screenshots/            # Real terminal output screenshots
    ├── 01_compile_and_create.png
    ├── 02_display_and_search.png
    ├── 03_deposit_and_withdraw.png
    ├── 04_transfer_and_statement.png
    └── 05_close_and_exit.png
```

---

## How to Compile and Run

### Linux / macOS (GCC)

```bash
gcc -Wall -Wextra -Wpedantic -std=c99 bank_account.c -o bank_account
./bank_account
```

Or using `make`:

```bash
make
make run
```

### Windows (MinGW / GCC)

```powershell
gcc -Wall -Wextra -Wpedantic -std=c99 bank_account.c -o bank_account.exe
.\bank_account.exe
```

### Code::Blocks / VS Code

1. Open `bank_account.c` in Code::Blocks or VS Code.
2. Build and run using GCC (C99 standard).
3. Runtime files `accounts.dat` and `transactions.dat` are created automatically in the same folder on first account creation.

---

## Output Screenshots

### 1. Compilation & Create Accounts (with Duplicate Check)
![Compile and Create Accounts](screenshots/01_compile_and_create.png)

### 2. Display All Accounts & Search Account Summary
![Display All and Search Account](screenshots/02_display_and_search.png)

### 3. Deposit, Withdrawal & Minimum Balance Validation
![Deposit and Withdraw](screenshots/03_deposit_and_withdraw.png)

### 4. Fund Transfer & Transaction History (Mini Statement)
![Transfer and Mini Statement](screenshots/04_transfer_and_statement.png)

### 5. Close Account, Closed-Account Rejection & Exit
![Close Account and Exit](screenshots/05_close_and_exit.png)

---

## Team Members (Team 14)

| No. | Name | Register Number | Contribution |
| --- | --- | --- | --- |
| 1 | RAGUL N S | 7376261EC349 | System design, `Account`/`Transaction` structures, input & validation helpers, `createAccount()`, and `displayAllAccounts()` |
| 2 | PRAVEEN SANKAR S | 7376261EC343 | Binary file helpers (`findAccountByNo()`, `saveAccountUpdate()`, `logTransaction()`), `depositMoney()`, `withdrawMoney()`, `transferMoney()`, and `closeAccount()` |
| 3 | MOULISHWARA G | 7376261EC292 | `searchAccount()`, `viewTransactions()`, menu integration, testing across edge cases, screenshots, PDF report, and GitHub repository |

---

## References

1. Kernighan, B. W. and Ritchie, D. M., *The C Programming Language*, Prentice Hall, 2nd Edition, 2023.
2. Reema Thareja, *Programming in C*, Oxford University Press, 2nd Edition, 2016.
3. Kanetkar, Y. P., *Let Us C*, BPB Publications, Latest Edition, 2025.
4. GNU Compiler Collection (GCC) Documentation: https://gcc.gnu.org/onlinedocs/
