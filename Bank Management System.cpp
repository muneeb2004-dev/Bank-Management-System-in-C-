#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

class Stack {
public:
    string arr[100];
    int topIndex;
    int maxSize;

    Stack() {
        topIndex = -1;
        maxSize = 100;
    }

    void push(string value) {
        if (topIndex >= maxSize - 1) {
            cout << "Stack overflow! Cannot add more transactions." << endl;
            return;
        }
        topIndex++;
        arr[topIndex] = value;
    }

    void pop() {
        if (topIndex < 0) {
            cout << "Stack is empty! No transactions to remove." << endl;
            return;
        }
        topIndex--;
    }

    string top() {
        if (topIndex >= 0) {
            return arr[topIndex];
        }
        return "";
    }

    bool isEmpty() {
        return topIndex < 0;
    }

    void display() {
        cout << "\n=== Transaction History ===" << endl;
        if (isEmpty()) {
            cout << "No transactions yet." << endl;
            return;
        }

        for (int i = topIndex; i >= 0 && i > topIndex - 5; i--) {
            cout << (topIndex - i + 1) << ". " << arr[i] << endl;
        }
    }
};

class CustomerNode {
public:
    string customerId;
    string name;
    string email;
    string phone;
    string password;
    double balance;
    Stack transactionHistory;
    CustomerNode* next;
    CustomerNode* prev;

    CustomerNode(string id, string n, string e, string ph, string pass, double bal) {
        customerId = id;
        name = n;
        email = e;
        phone = ph;
        password = pass;
        balance = bal;
        next = NULL;
        prev = NULL;
    }
};

// Enhanced Queue to store loan applications with customer IDs and amounts
class LoanApplication {
public:
    string customerId;
    string customerName;
    double amount;
    
    LoanApplication() {
        customerId = "";
        customerName = "";
        amount = 0.0;
    }
    
    LoanApplication(string id, string name, double amt) {
        customerId = id;
        customerName = name;
        amount = amt;
    }
};

class Queue {
public:
    LoanApplication arr[100];
    int frontIndex;
    int rearIndex;
    int maxSize;
    int count;
    
    Queue() {
        frontIndex = 0;
        rearIndex = -1;
        maxSize = 100;
        count = 0;
    }

    void push(LoanApplication loan) {
        if (count >= maxSize) {
            cout << "Queue overflow! Cannot add more loan applications." << endl;
            return;
        }
        rearIndex = (rearIndex + 1) % maxSize;
        arr[rearIndex] = loan;
        count++;
    }

    void pop() {
        if (count == 0) {
            cout << "Queue is empty! No loan applications to process." << endl;
            return;
        }
        frontIndex = (frontIndex + 1) % maxSize;
        count--;
    }

    LoanApplication front() {
        if (count > 0) {
            return arr[frontIndex];
        }
        return LoanApplication();
    }

    bool isEmpty() {
        return count == 0;
    }

    void display() {
        cout << "\n=== Loan Applications Queue ===" << endl;
        if (isEmpty()) {
            cout << "No loan applications." << endl;
            return;
        }

        int temp = frontIndex;
        for (int i = 1; i <= count; i++) {
            cout << i << ". Customer: " << arr[temp].customerName 
                 << " (ID: " << arr[temp].customerId 
                 << ") - Amount: $" << fixed << setprecision(2) << arr[temp].amount << endl;
            temp = (temp + 1) % maxSize;
        }
    }
};

class CustomerList {
public:
    CustomerNode* head;
    CustomerNode* tail;

    CustomerList() {
        head = NULL;
        tail = NULL;
    }

    void addCustomer(string id, string name, string email, string phone, string password, double balance) {
        CustomerNode* p = new CustomerNode(id, name, email, phone, password, balance);
        if (head == NULL) {
            head = tail = p;
        } else {
            tail->next = p;
            p->prev = tail;
            tail = p;
        }
        cout << "Customer " << name << " added successfully!" << endl;
    }

    CustomerNode* findCustomer(string id) {
        CustomerNode* temp = head;
        while (temp != NULL) {
            if (temp->customerId == id) {
                return temp;
            }
            temp = temp->next;
        }
        return NULL;
    }

    void removeCustomer(string id) {
        CustomerNode* customer = findCustomer(id);
        if (customer == NULL) {
            cout << "Customer not found!" << endl;
            return;
        }

        if (customer == head && customer == tail) {
            head = tail = NULL;
        }
        else if (customer == head) {
            head = head->next;
            head->prev = NULL;
        }
        else if (customer == tail) {
            tail = tail->prev;
            tail->next = NULL;
        }
        else {
            customer->prev->next = customer->next;
            customer->next->prev = customer->prev;
        }

        delete customer;
        cout << "Customer removed successfully!" << endl;
    }

    void displayAll() {
        cout << "\n=== All Customers ===" << endl;
        CustomerNode* temp = head;
        int count = 1;
        while (temp != NULL) {
            cout << count << ". ID: " << temp->customerId << " | Name: " << temp->name
                 << " | Balance: $" << fixed << setprecision(2) << temp->balance << endl;
            temp = temp->next;
            count++;
        }
        if (head == NULL) {
            cout << "No customers registered." << endl;
        }
    }

    void sortByBalance() {
        if (head == NULL || head->next == NULL) {
            return;
        }

        bool swapped = true;
        while (swapped) {
            swapped = false;
            CustomerNode* temp = head;
            while (temp->next != NULL) {
                if (temp->balance < temp->next->balance) {
                    string tempId = temp->customerId;
                    string tempName = temp->name;
                    string tempEmail = temp->email;
                    string tempPhone = temp->phone;
                    string tempPassword = temp->password;
                    double tempBalance = temp->balance;

                    temp->customerId = temp->next->customerId;
                    temp->name = temp->next->name;
                    temp->email = temp->next->email;
                    temp->phone = temp->next->phone;
                    temp->password = temp->next->password;
                    temp->balance = temp->next->balance;

                    temp->next->customerId = tempId;
                    temp->next->name = tempName;
                    temp->next->email = tempEmail;
                    temp->next->phone = tempPhone;
                    temp->next->password = tempPassword;
                    temp->next->balance = tempBalance;

                    swapped = true;
                }
                temp = temp->next;
            }
        }
        cout << "Customers sorted by balance (highest first)." << endl;
    }
};

class Customer {
public:
    static const double MAX_DEPOSIT_LIMIT;

    void deposit(CustomerNode* customer, double amount, bool isTransfer = false) {
        if (amount <= 0) {
            cout << "Invalid amount!" << endl;
            return;
        }

        if (amount > MAX_DEPOSIT_LIMIT) {
            cout << "Deposit limit exceeded! Maximum deposit allowed is $"
                 << fixed << setprecision(2) << MAX_DEPOSIT_LIMIT << endl;
            return;
        }

        customer->balance += amount;

        if (!isTransfer) {
            string transaction = "Deposited $" + to_string(amount);
            customer->transactionHistory.push(transaction);
            cout << "Successfully deposited $" << fixed << setprecision(2) << amount << endl;
            cout << "New balance: $" << fixed << setprecision(2) << customer->balance << endl;
        }
    }

    bool withdraw(CustomerNode* customer, double amount, bool isTransfer = false) {
        if (amount <= 0) {
            cout << "Invalid amount!" << endl;
            return false;
        }
        if (amount > customer->balance) {
            cout << "Insufficient funds! Current balance: $" << fixed << setprecision(2) << customer->balance << endl;
            return false;
        }
        customer->balance -= amount;

        if (!isTransfer) {
            string transaction = "Withdrew $" + to_string(amount);
            customer->transactionHistory.push(transaction);
            cout << "Successfully withdrew $" << fixed << setprecision(2) << amount << endl;
            cout << "New balance: $" << fixed << setprecision(2) << customer->balance << endl;
        }
        return true;
    }

    void showInfo(CustomerNode* customer) {
        cout << "\n=== Customer Information ===" << endl;
        cout << "ID: " << customer->customerId << endl;
        cout << "Name: " << customer->name << endl;
        cout << "Email: " << customer->email << endl;
        cout << "Phone: " << customer->phone << endl;
        cout << "Balance: $" << fixed << setprecision(2) << customer->balance << endl;
    }

    void showHistory(CustomerNode* customer) {
        customer->transactionHistory.display();
    }

    void showMiniStatement(CustomerNode* customer) {
        cout << "\n=== Mini Statement ===" << endl;
        cout << "Customer: " << customer->name << endl;
        cout << "Current Balance: $" << fixed << setprecision(2) << customer->balance << endl;
        cout << "\nLast 5 Transactions:" << endl;
        if (customer->transactionHistory.isEmpty()) {
            cout << "No transactions yet." << endl;
        } else {
            for (int i = customer->transactionHistory.topIndex; i >= 0 && i > customer->transactionHistory.topIndex - 5; i--) {
                cout << (customer->transactionHistory.topIndex - i + 1) << ". " << customer->transactionHistory.arr[i] << endl;
            }
        }
    }

    void changePassword(CustomerNode* customer, string newPassword) {
        customer->password = newPassword;
        cout << "Password changed successfully!" << endl;
    }

    void addLoanNotification(CustomerNode* customer, string status, double amount) {
        string notification;
        if (status == "approved") {
            notification = "LOAN APPROVED: $" + to_string(amount) + " credited to your account";
        } else {
            notification = "LOAN REJECTED: Application for $" + to_string(amount) + " was declined";
        }
        customer->transactionHistory.push(notification);
    }
};

const double Customer::MAX_DEPOSIT_LIMIT = 10000000.0;

class BankSystem {
public:
    CustomerList customers;
    Queue loanQueue;
    Customer customerOps;
    string adminPassword;

    BankSystem() {
        adminPassword = "admin123";
    }

    void customerLogin() {
        string id, password;
        cout << "Enter Customer ID: ";
        cin >> id;
        cout << "Enter Password: ";
        cin >> password;

        CustomerNode* customer = customers.findCustomer(id);
        if (customer != NULL && customer->password == password) {
            cout << "Login successful! Welcome " << customer->name << endl;
            customerMenu(customer);
        } else {
            cout << "Invalid credentials!" << endl;
        }
    }

    void customerSignup() {
        string id, name, email, phone, password;
        double balance;

        cout << "Enter Customer ID: ";
        cin >> id;

        if (customers.findCustomer(id) != NULL) {
            cout << "Customer ID already exists!" << endl;
            return;
        }

        cout << "Enter Name: ";
        cin >> name;
        cout << "Enter Email: ";
        cin >> email;
        cout << "Enter Phone: ";
        cin >> phone;
        cout << "Enter Password: ";
        cin >> password;

        do {
            cout << "Enter Initial Balance (Max: $" << fixed << setprecision(2) << Customer::MAX_DEPOSIT_LIMIT << "): ";
            cin >> balance;

            if (balance < 0) {
                cout << "Invalid amount! Initial balance cannot be negative. Please try again." << endl;
                continue;
            }

            if (balance > Customer::MAX_DEPOSIT_LIMIT) {
                cout << "Initial balance limit exceeded! Maximum allowed is $"
                     << fixed << setprecision(2) << Customer::MAX_DEPOSIT_LIMIT << ". Please try again." << endl;
                continue;
            }

            break;

        } while (true);

        customers.addCustomer(id, name, email, phone, password, balance);
    }

    void customerMenu(CustomerNode* customer) {
        int choice;
        do {
            cout << "\n=== Customer Menu ===" << endl;
            cout << "1. View Account Info" << endl;
            cout << "2. Quick Balance Check" << endl;
            cout << "3. Mini Statement" << endl;
            cout << "4. Deposit Money (Max: $" << fixed << setprecision(2) << Customer::MAX_DEPOSIT_LIMIT << ")" << endl;
            cout << "5. Withdraw Money" << endl;
            cout << "6. Transfer Money" << endl;
            cout << "7. View Transaction History" << endl;
            cout << "8. Apply for Loan" << endl;
            cout << "9. Check Loan Status" << endl;
            cout << "10. Change Password" << endl;
            cout << "11. Logout" << endl;
            cout << "Enter choice: ";
            cin >> choice;

            switch (choice) {
                case 1:
                    customerOps.showInfo(customer);
                    break;
                case 2:
                    cout << "\nCurrent Balance: $" << fixed << setprecision(2) << customer->balance << endl;
                    break;
                case 3:
                    customerOps.showMiniStatement(customer);
                    break;
                case 4: {
                    double amount;
                    do {
                        cout << "Enter deposit amount (Max: $" << fixed << setprecision(2) << Customer::MAX_DEPOSIT_LIMIT << "): ";
                        cin >> amount;

                        if (amount <= 0) {
                            cout << "Invalid amount! Please enter a positive amount." << endl;
                            continue;
                        }

                        if (amount > Customer::MAX_DEPOSIT_LIMIT) {
                            cout << "Deposit limit exceeded! Maximum deposit allowed is $"
                                 << fixed << setprecision(2) << Customer::MAX_DEPOSIT_LIMIT << ". Please try again." << endl;
                            continue;
                        }

                        break;

                    } while (true);

                    customerOps.deposit(customer, amount);
                    break;
                }
                case 5: {
                    double amount;
                    do {
                        cout << "Enter withdraw amount: ";
                        cin >> amount;

                        if (amount <= 0) {
                            cout << "Invalid amount! Please enter a positive amount." << endl;
                            continue;
                        }

                        if (amount > customer->balance) {
                            cout << "Insufficient funds! Current balance: $" << fixed << setprecision(2) << customer->balance << ". Please try again." << endl;
                            continue;
                        }

                        break;
                    } while (true);

                    customerOps.withdraw(customer, amount);
                    break;
                }
                case 6:
                    transferMoney(customer);
                    break;
                case 7:
                    customerOps.showHistory(customer);
                    break;
                case 8:
                    applyLoan(customer);
                    break;
                case 9:
                    checkLoanStatus(customer);
                    break;
                case 10: {
                    string newPassword;
                    cout << "Enter new password: ";
                    cin >> newPassword;
                    customerOps.changePassword(customer, newPassword);
                    break;
                }
                case 11:
                    cout << "Logged out!" << endl;
                    break;
                default:
                    cout << "Invalid choice!" << endl;
            }
        } while (choice != 11);
    }

    void transferMoney(CustomerNode* sender) {
        string receiverId;
        double amount;

        cout << "Enter receiver ID: ";
        cin >> receiverId;

        CustomerNode* receiver = customers.findCustomer(receiverId);
        if (receiver == NULL) {
            cout << "Receiver not found!" << endl;
            return;
        }

        do {
            cout << "Enter amount: ";
            cin >> amount;

            if (amount <= 0) {
                cout << "Invalid amount! Please enter a positive amount." << endl;
                continue;
            }

            if (amount > sender->balance) {
                cout << "Insufficient funds! Current balance: $" << fixed << setprecision(2) << sender->balance << ". Please try again." << endl;
                continue;
            }

            break;

        } while (true);

        if (customerOps.withdraw(sender, amount, true)) 
		{
            customerOps.deposit(receiver, amount, true);

            string senderTransaction = "Transferred $" + to_string(amount) + " to " + receiver->name;
            string receiverTransaction = "Received $" + to_string(amount) + " from " + sender->name;
            sender->transactionHistory.push(senderTransaction);
            receiver->transactionHistory.push(receiverTransaction);

            cout << "Transfer successful!" << endl;
            cout << "New balance: $" << fixed << setprecision(2) << sender->balance << endl;
        }
    }

    void applyLoan(CustomerNode* customer) {
        double amount;

        do {
            cout << "Enter loan amount: ";
            cin >> amount;

            if (amount <= 0) {
                cout << "Invalid amount! Please enter a positive loan amount." << endl;
                continue;
            }

            break;

        } while (true);

        LoanApplication loan(customer->customerId, customer->name, amount);
        loanQueue.push(loan);
        
        // Add loan application to transaction history
        string applicationRecord = "Loan application submitted for $" + to_string(amount) + " - Status: Pending";
        customer->transactionHistory.push(applicationRecord);
        
        cout << "Loan application submitted" << endl;
    }

    void checkLoanStatus(CustomerNode* customer) {
        cout << "\n=== Your Loan Status ===" << endl;
        bool foundPending = false;
        
        // Check transaction history for loan-related entries
        for (int i = customer->transactionHistory.topIndex; i >= 0; i--) {
            string trans = customer->transactionHistory.arr[i];
            if (trans.find("Loan") != string::npos || trans.find("LOAN") != string::npos) {
                cout << trans << endl;
                foundPending = true;
            }
        }
        
        if (!foundPending) {
            cout << "No loan applications or history found." << endl;
        }
    }

    void adminLogin() {
        string password;
        cout << "Enter admin password: ";
        cin >> password;

        if (password != adminPassword) {
            cout << "Wrong password!" << endl;
            return;
        }

        adminMenu();
    }

    void adminMenu() {
        int choice;
        do {
            cout << "\n=== Admin Menu ===" << endl;
            cout << "1. View All Customers" << endl;
            cout << "2. Search Customer by Name" << endl;
            cout << "3. Remove Customer" << endl;
            cout << "4. Sort Customers by Balance" << endl;
            cout << "5. View Account Summary" << endl;
            cout << "6. Process Loan Applications" << endl;
            cout << "7. Back to Main Menu" << endl;
            cout << "Enter choice: ";
            cin >> choice;

            switch (choice) {
                case 1:
                    customers.displayAll();
                    break;
                case 2: {
                    string name;
                    cout << "Enter customer name to search: ";
                    cin >> name;
                    searchCustomerByName(name);
                    break;
                }
                case 3: {
                    string id;
                    cout << "Enter Customer ID to remove: ";
                    cin >> id;
                    customers.removeCustomer(id);
                    break;
                }
                case 4:
                    customers.sortByBalance();
                    customers.displayAll();
                    break;
                case 5:
                    viewAccountSummary();
                    break;
                case 6:
                    processLoans();
                    break;
                case 7:
                    cout << "Back to main menu..." << endl;
                    break;
                default:
                    cout << "Invalid choice!" << endl;
            }
        } while (choice != 7);
    }
    
    void searchCustomerByName(string name) {
        cout << "\n=== Search Results ===" << endl;
        CustomerNode* temp = customers.head;
        bool found = false;
        int count = 1;
        
        while (temp != NULL) {
            if (temp->name == name) {
                cout << count << ". ID: " << temp->customerId << " | Name: " << temp->name
                     << " | Email: " << temp->email << " | Balance: $" << fixed << setprecision(2) << temp->balance << endl;
                found = true;
                count++;
            }
            temp = temp->next;
        }
        
        if (!found) {
            cout << "No customers found with name: " << name << endl;
        }
    }

    void viewAccountSummary() {
        cout << "\n=== Bank Account Summary ===" << endl;
        
        double totalBalance = 0;
        int totalCustomers = 0;
        int totalLoans = 0;
        
        CustomerNode* temp = customers.head;
        while (temp != NULL) {
            totalBalance += temp->balance;
            totalCustomers++;
            temp = temp->next;
        }
        
        totalLoans = loanQueue.count;
        
        cout << "Total Customers: " << totalCustomers << endl;
        cout << "Total Balance in Bank: $" << fixed << setprecision(2) << totalBalance << endl;
        cout << "Pending Loan Applications: " << totalLoans << endl;
        cout << "Average Balance per Customer: $" << fixed << setprecision(2) 
             << (totalCustomers > 0 ? totalBalance / totalCustomers : 0) << endl;
    }
    
    void processLoans() {
        loanQueue.display();
        if (!loanQueue.isEmpty()) {
            cout << "\n1. Approve loan" << endl;
            cout << "2. Reject loan" << endl;
            cout << "Enter choice: ";
            int choice;
            cin >> choice;

            if (choice == 1 || choice == 2) {
                LoanApplication currentLoan = loanQueue.front();
                CustomerNode* customer = customers.findCustomer(currentLoan.customerId);
                
                if (customer != NULL) {
                    if (choice == 1) {
                        // Approve loan - add money to customer's account and notify
                        customer->balance += currentLoan.amount;
                        customerOps.addLoanNotification(customer, "approved", currentLoan.amount);
                        cout << "Loan approved! $" << fixed << setprecision(2) << currentLoan.amount 
                             << " has been credited to " << customer->name << "'s account." << endl;
                        cout << customer->name << "'s new balance: $" << fixed << setprecision(2) << customer->balance << endl;
                    } else {
                        // Reject loan - just notify
                        customerOps.addLoanNotification(customer, "rejected", currentLoan.amount);
                        cout << "Loan rejected for " << customer->name << ". Customer has been notified." << endl;
                    }
                } else {
                    cout << "Error: Customer not found!" << endl;
                }
                
                loanQueue.pop();
            } else {
                cout << "Invalid choice!" << endl;
            }
        }
    }

    void run() {
        cout << "=== Welcome to Bank Management System ===" << endl;

        int choice;
        do {
            cout << "\n=== Main Menu ===" << endl;
            cout << "1. Customer Login" << endl;
            cout << "2. Customer Signup" << endl;
            cout << "3. Admin Login" << endl;
            cout << "4. Exit" << endl;
            cout << "Enter choice: ";
            cin >> choice;

            switch (choice) {
                case 1:
                    customerLogin();
                    break;
                case 2:
                    customerSignup();
                    break;
                case 3:
                    adminLogin();
                    break;
                case 4:
                    cout << "Thank you for using our system!" << endl;
                    break;
                default:
                    cout << "Invalid choice!" << endl;
            }
        } while (choice != 4);
    }
};

int main() {
    BankSystem bank;
    bank.run();
    return 0;
}