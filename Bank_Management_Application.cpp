#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>
#include <limits>
#include <string>
using namespace std;

// Represents one bank customer's account.
class BankAccount {
private:
    int accountNumber;
    string customerName;
    double balance;

public:
    BankAccount(int number, string name, double amount = 0.0) {
        accountNumber = number;
        customerName = name;
        balance = amount;
    }

    int getAccountNumber() const { return accountNumber; }
    string getCustomerName() const { return customerName; }
    double getBalance() const { return balance; }

    void deposit(double amount) {
        balance += amount;
    }

    bool withdraw(double amount) {
        if (amount <= 0 || amount > balance) {
            return false;
        }
        balance -= amount;
        return true;
    }

    void display() const {
        cout << "\nAccount Number : " << accountNumber
             << "\nCustomer Name : " << customerName
             << "\nBalance       : Rs. " << fixed << setprecision(2)
             << balance << "\n";
    }
};

// Manages accounts and stores them in a file.
class Bank {
private:
    vector<BankAccount> accounts;
    const string fileName = "bank_data.txt";

    void saveToFile() const {
        ofstream file(fileName);
        if (!file) {
            cout << "Error: Could not save account data.\n";
            return;
        }

        for (const BankAccount& account : accounts) {
            // Format: account number|customer name|balance
            file << account.getAccountNumber() << "|"
                 << account.getCustomerName() << "|"
                 << fixed << setprecision(2) << account.getBalance()
                 << "\n";
        }
    }

    void loadFromFile() {
        ifstream file(fileName);
        if (!file) return; // First run: the file will be created when saving.

        string line;
        while (getline(file, line)) {
            size_t first = line.find('|');
            size_t second = line.find('|', first == string::npos ? first : first + 1);

            if (first == string::npos || second == string::npos) continue;

            try {
                int number = stoi(line.substr(0, first));
                string name = line.substr(first + 1, second - first - 1);
                double amount = stod(line.substr(second + 1));
                accounts.emplace_back(number, name, amount);
            } catch (...) {
                // Ignore a damaged or invalid record.
            }
        }
    }

    int findAccount(int number) const {
        for (size_t i = 0; i < accounts.size(); ++i) {
            if (accounts[i].getAccountNumber() == number) {
                return static_cast<int>(i);
            }
        }
        return -1;
    }

public:
    Bank() {
        loadFromFile();
    }

    void createAccount() {
        string name;
        cout << "Enter customer name: ";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(cin, name);

        if (name.empty() || name.find('|') != string::npos) {
            cout << "Invalid name. Please do not leave it empty or use '|'.\n";
            return;
        }

        int nextNumber = 1001;
        for (const BankAccount& account : accounts) {
            if (account.getAccountNumber() >= nextNumber) {
                nextNumber = account.getAccountNumber() + 1;
            }
        }

        accounts.emplace_back(nextNumber, name, 0.0);
        saveToFile();
        cout << "\nAccount created successfully!\n";
        cout << "Your account number is: " << nextNumber << "\n";
    }

    void depositMoney() {
        int number;
        double amount;
        cout << "Enter account number: ";
        cin >> number;

        int index = findAccount(number);
        if (index == -1) {
            cout << "Account not found.\n";
            return;
        }

        cout << "Enter amount to deposit: Rs. ";
        cin >> amount;
        if (!cin || amount <= 0) {
            cout << "Please enter a valid positive amount.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        accounts[index].deposit(amount);
        saveToFile();
        cout << "Deposit successful. Updated balance: Rs. "
             << fixed << setprecision(2)
             << accounts[index].getBalance() << "\n";
    }

    void withdrawMoney() {
        int number;
        double amount;
        cout << "Enter account number: ";
        cin >> number;

        int index = findAccount(number);
        if (index == -1) {
            cout << "Account not found.\n";
            return;
        }

        cout << "Enter amount to withdraw: Rs. ";
        cin >> amount;
        if (!cin || amount <= 0) {
            cout << "Please enter a valid positive amount.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        if (accounts[index].withdraw(amount)) {
            saveToFile();
            cout << "Withdrawal successful. Remaining balance: Rs. "
                 << fixed << setprecision(2)
                 << accounts[index].getBalance() << "\n";
        } else {
            cout << "Insufficient balance or invalid amount.\n";
        }
    }

    void checkBalance() const {
        int number;
        cout << "Enter account number: ";
        cin >> number;

        int index = findAccount(number);
        if (index == -1) {
            cout << "Account not found.\n";
        } else {
            accounts[index].display();
        }
    }

    void displayAllAccounts() const {
        if (accounts.empty()) {
            cout << "No accounts available.\n";
            return;
        }

        cout << "\n--- CUSTOMER ACCOUNTS ---\n";
        for (const BankAccount& account : accounts) {
            account.display();
        }
    }
};

int main() {
    Bank bank;
    int choice;

    do {
        cout << "\n========== BANK MANAGEMENT APPLICATION ==========\n";
        cout << "1. Create Account\n";
        cout << "2. Deposit Money\n";
        cout << "3. Withdraw Money\n";
        cout << "4. Check Balance\n";
        cout << "5. Display All Accounts\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (!cin) {
            cout << "Invalid input. Please enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {
            case 1: bank.createAccount(); break;
            case 2: bank.depositMoney(); break;
            case 3: bank.withdrawMoney(); break;
            case 4: bank.checkBalance(); break;
            case 5: bank.displayAllAccounts(); break;
            case 6: cout << "Thank you for using the Bank Management Application.\n"; break;
            default: cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 6);

    return 0;
}
