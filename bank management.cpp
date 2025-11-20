#include <iostream>
#include <fstream>
#include <vector>
#include <string>
using namespace std;

// ================= BASE CLASS =================
class BankAccount {
protected:
    string accountHolder;
    int accountNumber;
    double balance;

public:
    BankAccount() {}
    BankAccount(string name, int accNum, double initialBalance)
        : accountHolder(name), accountNumber(accNum), balance(initialBalance) {
        if (initialBalance < 0)
            throw "Initial balance cannot be negative.";
    }

    virtual void showDetails() {
        cout << "\nAccount Holder: " << accountHolder;
        cout << "\nAccount Number: " << accountNumber;
        cout << "\nBalance: $" << balance << "\n";
    }

    virtual void deposit(double amount) {
        if (amount <= 0)
            throw "Deposit amount must be positive.";
        balance += amount;
        cout << "\nDeposited $" << amount << ". New balance: $" << balance << "\n";
    }

    virtual void withdraw(double amount) {
        if (amount <= 0)
            throw "Withdrawal amount must be positive.";
        if (amount > balance)
            throw "Insufficient funds.";
        balance -= amount;
        cout << "\nWithdrew $" << amount << ". New balance: $" << balance << "\n";
    }

    virtual void saveToFile(ofstream& out) {
        out << "Base\n"; // should never happen
    }

    int getAccountNumber() const {
        return accountNumber;
    }

    virtual ~BankAccount() {}
};

// ================= SAVINGS ACCOUNT =================
class SavingsAccount : public BankAccount {
private:
    int withdrawalCount;

public:
    SavingsAccount() : withdrawalCount(0) {}
    SavingsAccount(string name, int accNum, double initialBalance)
        : BankAccount(name, accNum, initialBalance), withdrawalCount(0) {}

    void withdraw(double amount) override {
        if (withdrawalCount >= 3)
            throw "Savings account withdrawal limit reached.";
        BankAccount::withdraw(amount);
        withdrawalCount++;
        cout << " | Withdrawals left: " << (3 - withdrawalCount) << "\n";
    }

    void showDetails() override {
        BankAccount::showDetails();
        cout << "Account Type: Savings\n";
        cout << "Withdrawals used: " << withdrawalCount << "/3\n";
    }

    void saveToFile(ofstream& out) override {
        out << "Savings\n";
        out << accountHolder << "\n" << accountNumber << "\n"
            << balance << "\n" << withdrawalCount << "\n";
    }

    void loadData(string name, int accNum, double bal, int count) {
        accountHolder = name;
        accountNumber = accNum;
        balance = bal;
        withdrawalCount = count;
    }
};

// ================= CURRENT ACCOUNT =================
class CurrentAccount : public BankAccount {
public:
    CurrentAccount() {}
    CurrentAccount(string name, int accNum, double initialBalance)
        : BankAccount(name, accNum, initialBalance) {}

    void withdraw(double amount) override {
        if (amount > balance + 500)
            throw "Overdraft limit exceeded.";
        BankAccount::withdraw(amount);
    }

    void showDetails() override {
        BankAccount::showDetails();
        cout << "Account Type: Current (Overdraft limit: $500)\n";
    }

    void saveToFile(ofstream& out) override {
        out << "Current\n";
        out << accountHolder << "\n" << accountNumber << "\n" << balance << "\n";
    }

    void loadData(string name, int accNum, double bal) {
        accountHolder = name;
        accountNumber = accNum;
        balance = bal;
    }
};

// ================= ACCOUNT STORAGE =================
vector<BankAccount*> accounts;

// ================= FIND ACCOUNT =================
BankAccount* findAccount(int accNum) {
    for (auto acc : accounts) {
        if (acc->getAccountNumber() == accNum)
            return acc;
    }
    return nullptr;
}

// ================= LOAD ALL ACCOUNTS =================
void loadAllAccounts() {
    ifstream in("accounts.txt");
    if (!in) return;

    string type;
    while (getline(in, type)) {
        string name;
        int accNum;
        double bal;
        getline(in, name);
        in >> accNum >> bal;
        in.ignore(); // clear newline

        if (type == "Savings") {
            int count;
            in >> count;
            in.ignore();
            auto* acc = new SavingsAccount();
            acc->loadData(name, accNum, bal, count);
            accounts.push_back(acc);
        } else if (type == "Current") {
            auto* acc = new CurrentAccount();
            acc->loadData(name, accNum, bal);
            accounts.push_back(acc);
        }
    }
}

// ================= SAVE ALL ACCOUNTS =================
void saveAllAccounts() {
    ofstream out("accounts.txt");
    for (auto acc : accounts)
        acc->saveToFile(out);
}

// ================= MAIN =================
int main() {
    loadAllAccounts();
    cout << "Bank System Ready. " << accounts.size() << " account(s) loaded.\n";

    int choice;
    do {
        cout << "\n=== MAIN MENU ===\n";
        cout << "1. Create New Account\n";
        cout << "2. View All Accounts\n";
        cout << "3. Access Account\n";
        cout << "4. Save & Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        try {
            if (cin.fail()) throw "Invalid input.";

            if (choice == 1) {
                string name;
                int accNum, type;
                double bal;
                cout << "Enter name: ";
                cin.ignore();
                getline(cin, name);
                cout << "Enter account number: ";
                cin >> accNum;
                if (findAccount(accNum))
                    throw "Account number already exists.";
                cout << "Enter initial deposit: ";
                cin >> bal;
                cout << "Type (1 = Savings, 2 = Current): ";
                cin >> type;

                if (type == 1)
                    accounts.push_back(new SavingsAccount(name, accNum, bal));
                else if (type == 2)
                    accounts.push_back(new CurrentAccount(name, accNum, bal));
                else
                    throw "Invalid account type.";

                cout << "Account created.\n";

            } else if (choice == 2) {
                for (auto acc : accounts)
                    acc->showDetails();

            } else if (choice == 3) {
                int accNum;
                cout << "Enter account number: ";
                cin >> accNum;
                auto* acc = findAccount(accNum);
                if (!acc) throw "Account not found.";

                int subChoice;
                do {
                    cout << "\n--- Account Menu ---\n";
                    cout << "1. Show Details\n2. Deposit\n3. Withdraw\n4. Back\nChoice: ";
                    cin >> subChoice;

                    if (subChoice == 1) acc->showDetails();
                    else if (subChoice == 2) {
                        double amt;
                        cout << "Amount: "; cin >> amt;
                        acc->deposit(amt);
                    }
                    else if (subChoice == 3) {
                        double amt;
                        cout << "Amount: "; cin >> amt;
                        acc->withdraw(amt);
                    }
                } while (subChoice != 4);

            } else if (choice == 4) {
                saveAllAccounts();
                cout << "Data saved. Goodbye.\n";
            } else {
                cout << "Invalid choice.\n";
            }
        } catch (const char* msg) {
            cout << "Error: " << msg << "\n";
            cin.clear();
            cin.ignore(1000, '\n');
        }

    } while (choice != 4);

    for (auto acc : accounts)
        delete acc;

    return 0;
}
