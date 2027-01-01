# 🏦 Bank Management System in C

A console-based **Bank Management System** developed in C using structures (`struct`) and binary file handling (`accounts.dat`). This project allows users to create accounts, manage deposits and withdrawals, check balances, and securely delete records with persistent local storage.



## 📌 Features

- ➕ **Create New Account:** Open a new bank account with duplicate account number validation.
- 📋 **View All Accounts:** Display all registered accounts and balances in a formatted table.
- 🔍 **Search Account / Check Balance:** Look up specific account details using the Account Number.
- 💰 **Deposit Money:** Add funds to an existing account with real-time file updates.
- 💸 **Withdraw Money:** Withdraw funds with built-in insufficient balance protection.
- 🗑️ **Delete Account:** Permanently remove an account record using temporary file replacement.
- 💾 **Persistent Storage:** All account data is automatically saved in a binary file (`accounts.dat`).


## 🛠️ Technologies Used

- **Language:** C (Standard C99/C11)
- **Standard Libraries:**
  - `stdio.h` (Input/Output & File Handling)
  - `stdlib.h` (Process Control)
  - `string.h` (String Manipulation)
- **Platform Compatibility:** Cross-platform (Windows, Linux, macOS, and GitHub Codespaces)

## ▶️ How to Run

### 1. Clone the Repository
```bash
git clone [https://github.com/morshed360-code/Bank-Management-System-C.git](https://github.com/morshed360-code/Bank-Management-System-C.git)
cd Bank-Management-System-C
```

### 2. Compile the Code
```bash
gcc main.c -o bank_app
```

### 3. Run the Application
- **On Windows (PowerShell / CMD):**
```bash
./bank_app
```
- **On Linux / macOS / GitHub Codespaces:**
```bash
./bank_app
```

## 📸 Main Menu Preview

```text
=====================================
      BANK MANAGEMENT SYSTEM         
=====================================
1. Create New Account
2. View All Accounts
3. Search Account / Check Balance
4. Deposit Money
5. Withdraw Money
6. Delete Account
7. Exit
-------------------------------------
Enter your choice:
```

---

## 🎯 Learning Outcomes

This project demonstrates core C programming concepts:
- Organizing complex data using `struct`
- Binary file operations (`fopen`, `fread`, `fwrite`, `fclose`)
- In-place record modification using `rb+` mode and `fseek()`
- Deleting records from binary files via temporary file handling (`remove`, `rename`)
- Input validation and buffer handling

---

## 👤 Author

- **Morshed** (`@morshed360-code`)
- Beginner C Programmer