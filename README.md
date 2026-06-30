# Bank Management System

A comprehensive command-line banking application built in C++ using fundamental data structures. This system allows customers to manage their accounts and enables administrators to oversee banking operations.

## Table of Contents
- [Features](#features)
- [System Requirements](#system-requirements)
- [How to Compile](#how-to-compile)
- [How to Run](#how-to-run)
- [Usage Guide](#usage-guide)
- [Data Structures](#data-structures)
- [Default Credentials](#default-credentials)
- [Project Structure](#project-structure)

## Features

### Customer Features
- **User Authentication**
  - Customer signup with secure password protection
  - Customer login with credentials validation
  
- **Account Management**
  - View account information (ID, Name, Email, Phone, Balance)
  - Quick balance check
  - Mini statement (last 5 transactions with current balance)
  - Change password anytime

- **Financial Transactions**
  - Deposit money (max limit: $10,000,000)
  - Withdraw money with balance verification
  - Transfer money to other customers
  - Complete transaction history tracking

- **Loan Management**
  - Apply for loans
  - Check loan application status (pending/approved/rejected)
  - Automatic notifications on loan decisions

### Admin Features
- **Customer Management**
  - View all registered customers
  - Search customers by name
  - Remove customers from the system
  - Sort customers by balance (highest first)

- **Account Analytics**
  - View bank account summary
  - Total customers count
  - Total bank balance
  - Pending loan applications count
  - Average balance per customer

- **Loan Processing**
  - View pending loan applications
  - Approve or reject loans
  - Automatic fund crediting on approval
  - Customer notifications

## System Requirements

- **Operating System**: Windows, Linux, or macOS
- **Compiler**: GCC, Clang, or MSVC (supporting C++11 or later)
- **Memory**: Minimum 50 MB RAM
- **Storage**: Minimal (< 1 MB)

## How to Compile

### On Windows (using MinGW or TDM-GCC):
```bash
g++ -o "Bank Management System.exe" "Bank Management System.cpp"
```

### On Linux/macOS:
```bash
g++ -o "Bank Management System" "Bank Management System.cpp"
```

### Using other compilers:
```bash
clang++ -o "Bank Management System" "Bank Management System.cpp"
```

## How to Run

### On Windows:
```bash
"Bank Management System.exe"
```

### On Linux/macOS:
```bash
./Bank Management System
```

## Usage Guide

### Main Menu
When you start the application, you'll see:
```
=== Welcome to Bank Management System ===
1. Customer Login
2. Customer Signup
3. Admin Login
4. Exit
```

### Customer Workflow

#### Sign Up
1. Choose option 2 from main menu
2. Enter unique Customer ID
3. Provide Name, Email, Phone
4. Set a secure password
5. Set initial balance (up to $10,000,000)

#### Login
1. Choose option 1 from main menu
2. Enter your Customer ID and password
3. Access customer menu with following options:

**Customer Menu Options:**
```
1. View Account Info      - Display all account details
2. Quick Balance Check    - See current balance instantly
3. Mini Statement         - Last 5 transactions summary
4. Deposit Money          - Add funds to account
5. Withdraw Money         - Remove funds from account
6. Transfer Money         - Send funds to another customer
7. View Transaction History - Full transaction records
8. Apply for Loan         - Submit loan application
9. Check Loan Status      - View loan application status
10. Change Password       - Update account password
11. Logout                - Exit customer menu
```

### Admin Workflow

#### Login
1. Choose option 3 from main menu
2. Enter admin password: `admin123`
3. Access admin menu with following options:

**Admin Menu Options:**
```
1. View All Customers         - List all registered customers
2. Search Customer by Name    - Find specific customer
3. Remove Customer            - Delete customer account
4. Sort Customers by Balance  - View customers by balance (highest first)
5. View Account Summary       - Bank statistics and analytics
6. Process Loan Applications  - Approve/Reject pending loans
7. Back to Main Menu          - Return to main menu
```

#### Processing Loans
1. Choose option 6 from admin menu
2. View pending loan applications in queue
3. Select approve (1) or reject (2)
4. Customer receives automatic notification

## Data Structures

### Stack
- **Purpose**: Store transaction history for each customer
- **Size**: 100 transactions per customer (max)
- **Operations**: Push (add transaction), Pop (remove), Display (view last 5)

### Queue
- **Purpose**: Manage loan applications in FIFO order
- **Size**: 100 loan applications (max)
- **Operations**: Push (submit application), Pop (process), Display

### Doubly Linked List
- **Purpose**: Maintain customer database
- **Flexibility**: Dynamic size, supports insertion/deletion at any position
- **Operations**: Add, Remove, Search, Sort, Display

## Default Credentials

### Admin Access
- **Password**: `admin123`

### Sample Test Customer (if created)
- **ID**: test123
- **Password**: password123
- **Initial Balance**: $5000

## Project Structure

```
Bank Management System/
├── Bank Management System.cpp    (Main source file - 814 lines)
└── README.md                      (This file)
```

## Key Classes

### Customer
Handles all customer operations:
- Deposit/Withdraw/Transfer money
- Change password
- View account info
- View transaction history
- Loan notifications

### BankSystem
Main system controller:
- Customer login/signup
- Admin login
- Menu navigation
- Loan processing
- Customer search and summary

### CustomerList
Manages customer database:
- Add/Remove customers
- Find customers by ID
- Sort by balance
- Display all customers

### Stack
Transaction history storage:
- Push/Pop operations
- Display last 5 transactions
- Empty check

### Queue
Loan application management:
- FIFO processing
- Display pending applications
- Circular queue implementation

## Constraints & Limits

- **Max Customers**: Theoretically unlimited (memory dependent)
- **Max Deposit**: $10,000,000 per transaction
- **Max Balance**: No specific limit (double precision)
- **Max Transactions per Customer**: 100 (stack size)
- **Max Pending Loans**: 100 (queue size)
- **Admin Password**: Cannot be changed (hardcoded)
- **Data Persistence**: No (session-based only, data lost after exit)

## Important Notes

1. **No Data Persistence**: All customer and transaction data is lost when the program exits. To save data, you would need to implement file I/O.

2. **Password Storage**: Passwords are stored in plain text for simplicity. In production, use hashing (bcrypt, SHA-256, etc.).

3. **Account Limits**: The $10,000,000 deposit limit is enforced for security. Adjust `MAX_DEPOSIT_LIMIT` in the `Customer` class if needed.

4. **Transaction History**: Only the last 5 transactions are displayed in the transaction history view due to stack limitations. All transactions are stored but older ones require full history view.

5. **Admin Access**: Single admin account with hardcoded password. Change `adminPassword` in BankSystem constructor for security.

## Future Enhancements

- File I/O for persistent data storage
- Password encryption and hashing
- Database integration
- Transaction timestamps
- Interest calculation on accounts
- Multi-admin support
- Monthly statements
- Transaction reports and analytics
- Account freeze/lock features
- Emergency contact system

## Troubleshooting

### Compilation Error: "'cout' is not declared"
- Ensure `#include <iostream>` is present
- Use `using namespace std;` or prefix with `std::`

### Compilation Error: string not found
- Ensure `#include <string>` is present

### Application crashes when entering large numbers
- Check that input values don't exceed double precision limits
- Deposit limit is capped at $10,000,000

### Loan applications not showing
- Ensure loans were submitted via option 8 in customer menu
- Use admin option 6 to process loans

## License

This is an educational project for university coursework.

## Author

Created as a university project demonstrating data structures and OOP concepts in C++.

---

**Last Updated**: January 2026
**C++ Standard**: C++11 or later
**Lines of Code**: 814
