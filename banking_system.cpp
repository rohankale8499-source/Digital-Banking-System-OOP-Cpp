#include <iostream>

using namespace std;

// Base class
class BankAccount {
protected:
    string accountHolder;
    int accountNumber;
    double balance;

public:
    BankAccount(string name, int number, double initialBalance = 0.0)
        : accountHolder(name), accountNumber(number), balance(initialBalance) {}

    virtual void displayDetails() const {
        cout << "\nAccount Holder: " << accountHolder << endl;
        cout << "Account Number: " << accountNumber << endl;
        cout << "Balance: Rs." << balance << endl;
    }

    virtual void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            cout << "Rs." << amount << " deposited successfully.\n";
        } else {
            cout << "Invalid deposit amount!\n";
        }
    }

    virtual void withdraw(double amount) {
        if (amount > 0 && amount <= balance) {
            balance -= amount;
            cout << "Rs." << amount << " withdrawn successfully.\n";
        } else {
            cout << "Invalid or insufficient funds!\n";
        }
    }

    double checkBalance() const {
        return balance;
    }

    virtual ~BankAccount() {}
};

// Derived class with polymorphism
class SavingsAccount : public BankAccount {
public:
    SavingsAccount(string name, int number, double initialBalance = 0.0)
        : BankAccount(name, number, initialBalance) {}

    void displayDetails() const override {
        cout << "\n[Savings Account]\n";
        BankAccount::displayDetails();
    }
};

// Helper class for transaction logging
class Transaction {
public:
    static void log(const string& type, double amount) {
        cout << "Transaction: " << type << " of Rs." << amount << " completed.\n";
    }
};

int main() {
    string name;
    int accountNumber;
    double initialBalance;

    cout << "Enter account holder's name: ";
    cin >> name;
    cout << "Enter account number: ";
    cin >> accountNumber;
    cout << "Enter initial balance: ";
    cin >> initialBalance;

    SavingsAccount account(name, accountNumber, initialBalance);

    int choice;
    do {
        cout << "\n--- Banking System Menu ---\n";
        cout << "1. Display Account Details\n";
        cout << "2. Deposit Money\n";
        cout << "3. Withdraw Money\n";
        cout << "4. Check Balance\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                account.displayDetails();
                break;

            case 2: {
                double amount;
                cout << "Enter amount to deposit: ";
                cin >> amount;
                account.deposit(amount);
                Transaction::log("Deposit", amount);
                break;
            }

            case 3: {
                double amount;
                cout << "Enter amount to withdraw: ";
                cin >> amount;
                account.withdraw(amount);
                Transaction::log("Withdrawal", amount);
                break;
            }

            case 4:
                cout << "Current Balance: Rs." << account.checkBalance() << endl;
                break;

            case 5:
                cout << "Thank you for using the banking system!\n";
                break;

            default:
                cout << "Invalid choice! Please try again.\n";
        }

    } while (choice != 5);

    return 0;
}
