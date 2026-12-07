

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

void displayAccounts(const Account accounts[], int size) {
    cout << "\n===== BANK ACCOUNTS =====\n";
    cout << "ID\tName\tBalance\n";

    for (int i = 0; i < size; i++)
        cout << i + 1 << "\t" << accounts[i].name
             << "\t$" << accounts[i].balance << endl;
}

void transaction(Account& account, double amount, int choice) {
    if (amount <= 0)
        cout << "Invalid amount.\n";
    else if (choice == 3 && amount > account.balance)
        cout << "Insufficient funds.\n";
    else {
        account.balance += (choice == 2 ? amount : -amount);
        cout << (choice == 2 ? "Deposit" : "Withdrawal")
             << " successful!\n";
        cout << "New balance: $" << account.balance << endl;
    }
}

void saveAccounts(const Account accounts[], int size) {
    ofstream file("accounts.txt");

    if (!file) {
        cout << "Unable to save file.\n";
        return;
    }

    file << fixed << setprecision(2);

    for (int i = 0; i < size; i++)
        file << accounts[i].name << " $"
             << accounts[i].balance << endl;

    cout << "Account information saved.\n";
}

int main() {
    Account accounts[] = {{"Noe", 500.25}, {"Sam", 250.50}};
    const int SIZE = 2;
    int choice, id;
    double amount;

    cout << fixed << setprecision(2);

    do {
        cout << "\n===== MINI BANK SYSTEM =====\n"
             << "1. Display all accounts\n"
             << "2. Deposit money\n"
             << "3. Withdraw money\n"
             << "4. Exit\n"
             << "Enter your choice: ";

        if (!(cin >> choice)) return 0;

        if (choice == 1)
            displayAccounts(accounts, SIZE);

        else if (choice == 2 || choice == 3) {
            displayAccounts(accounts, SIZE);
            cout << "Enter account ID: ";

            if (!(cin >> id)) return 0;

            if (id >= 1 && id <= SIZE) {
                Account* selected = &accounts[id - 1];

                cout << "Enter amount: $";
                if (!(cin >> amount)) return 0;

                transaction(*selected, amount, choice);
            } else
                cout << "Invalid account ID.\n";
        }
        else if (choice != 4)
            cout << "Invalid choice. Try again.\n";

    } while (choice != 4);

    saveAccounts(accounts, SIZE);
    cout << "Thank you for using Mini Bank!\n";

    return 0;
}

