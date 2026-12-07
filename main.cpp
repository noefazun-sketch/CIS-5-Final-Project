
// CIS 5 Final Project
// Student name: Noe Zuniga
// Mini Bank System

#include <iostream>
#include <string>
#include <iomanip>
#include <fstream>

using namespace std;

struct Account {
    string name;
    double balance;
};

// Display all bank accounts
void displayAccounts(const Account accounts[], int size) {
    cout << "\n===== BANK ACCOUNTS =====\n";

    cout << left << setw(8) << "ID"
         << setw(15) << "Name"
         << "Balance\n";

    cout << "-------------------------------\n";

    for (int i = 0; i < size; i++) {
        cout << left << setw(8) << i + 1
             << setw(15) << accounts[i].name
             << "$" << fixed << setprecision(2)
             << accounts[i].balance << endl;
    }
}

// Deposit money using a reference
void deposit(Account& account, double amount) {
    if (amount > 0) {
        account.balance += amount;

        cout << "Deposit successful!\n";
        cout << "New balance: $"
             << fixed << setprecision(2)
             << account.balance << endl;
    } else {
        cout << "Invalid deposit amount.\n";
    }
}

// Withdraw money using a reference
void withdraw(Account& account, double amount) {
    if (amount <= 0) {
        cout << "Invalid withdrawal amount.\n";
    }
    else if (amount > account.balance) {
        cout << "Insufficient funds.\n";
    }
    else {
        account.balance -= amount;

        cout << "Withdrawal successful!\n";
        cout << "New balance: $"
             << fixed << setprecision(2)
             << account.balance << endl;
    }
}

// Save account information to a text file
void saveAccounts(const Account accounts[], int size) {
    ofstream file("accounts.txt");

    if (file.is_open()) {
        file << left << setw(15) << "Name"
             << "Balance\n";

        for (int i = 0; i < size; i++) {
            file << left << setw(15)
                 << accounts[i].name
                 << "$" << fixed << setprecision(2)
                 << accounts[i].balance << endl;
        }

        file.close();
        cout << "Account information saved.\n";
    } else {
        cout << "Unable to save file.\n";
    }
}

int main() {
    const int SIZE = 2;

    Account accounts[SIZE] = {
        {"Noe", 500.25},
        {"Sam", 250.50}
    };

    int choice = 0;
    int id;
    double amount;

    while (choice != 4) {
        cout << "\n===== MINI BANK SYSTEM =====\n";
        cout << "1. Display all accounts\n";
        cout << "2. Deposit money\n";
        cout << "3. Withdraw money\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cout << "Invalid input.\n";
            return 0;
        }

        if (choice == 1) {
            displayAccounts(accounts, SIZE);
        }
        else if (choice == 2 || choice == 3) {
            displayAccounts(accounts, SIZE);

            cout << "Enter account ID: ";

            if (!(cin >> id)) {
                cout << "Invalid input.\n";
                return 0;
            }

            if (id >= 1 && id <= SIZE) {

                // Pointer to the selected account
                Account* selected = &accounts[id - 1];

                cout << "Enter amount: $";

                if (!(cin >> amount)) {
                    cout << "Invalid input.\n";
                    return 0;
                }

                if (choice == 2) {
                    deposit(*selected, amount);
                } else {
                    withdraw(*selected, amount);
                }
            } else {
                cout << "Invalid account ID.\n";
            }
        }
        else if (choice == 4) {
            saveAccounts(accounts, SIZE);
            cout << "Thank you for using Mini Bank!\n";
        }
        else {
            cout << "Invalid choice. Try again.\n";
        }
    }

    return 0;
}
