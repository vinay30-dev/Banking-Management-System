#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
using namespace std;

// ================= BASE CLASS =================
class BankAccount {
protected:
    int accountNumber;
    string holderName;
    double balance;

public:
    BankAccount(int accNo, string name, double bal)
        : accountNumber(accNo), holderName(name), balance(bal) {}

    virtual void deposit(double amount) {
        balance += amount;
        addTransaction("Deposited: " + to_string(amount));
    }

    virtual void withdraw(double amount) = 0;

    virtual string getType() = 0;

    int getAccountNumber() { return accountNumber; }
    string getName() { return holderName; }
    double getBalance() { return balance; }

    virtual void display() {
        cout << "\n----------------------------------\n";
        cout << "Account No: " << accountNumber << endl;
        cout << "Name: " << holderName << endl;
        cout << "Type: " << getType() << endl;
        cout << "Balance: " << balance << endl;
    }

    void addTransaction(string msg) {
        ofstream file("transactions.txt", ios::app);
        file << accountNumber << "|" << msg << endl;
        file.close();
    }

    void showTransactions() {
        ifstream file("transactions.txt");
        string line;

        cout << "\n--- Transaction History ---\n";
        while (getline(file, line)) {
            stringstream ss(line);
            string acc, msg;

            getline(ss, acc, '|');
            getline(ss, msg);

            if (stoi(acc) == accountNumber) {
                cout << msg << endl;
            }
        }
        file.close();
    }

    virtual ~BankAccount() {}
};

// ================= SAVINGS =================
class SavingsAccount : public BankAccount {
    double minBalance = 0; // allow withdrawing down to zero balance

public:
    SavingsAccount(int accNo, string name, double bal)
        : BankAccount(accNo, name, bal) {}

    void withdraw(double amount) override {
        if (balance - amount >= minBalance) {
            balance -= amount;
            addTransaction("Withdrawn: " + to_string(amount));
        } else {
            cout << "Insufficient funds!\n";
        }
    }

    string getType() override { return "Savings"; }
};

// ================= CHECKING =================
class CheckingAccount : public BankAccount {
    double overdraft = 1000;

public:
    CheckingAccount(int accNo, string name, double bal)
        : BankAccount(accNo, name, bal) {}

    void withdraw(double amount) override {
        if (balance - amount >= -overdraft) {
            balance -= amount;
            addTransaction("Withdrawn: " + to_string(amount));
        } else {
            cout << "Overdraft limit exceeded!\n";
        }
    }

    string getType() override { return "Checking"; }
};

// ================= GLOBAL =================
vector<BankAccount*> accounts;

// ================= FILE LOAD =================
void loadAccounts() {
    ifstream file("accounts.txt");
    if (!file) return;

    int accNo;
    string name, type;
    double bal;

    while (file >> accNo >> name >> type >> bal) {
        if (type == "Savings")
            accounts.push_back(new SavingsAccount(accNo, name, bal));
        else
            accounts.push_back(new CheckingAccount(accNo, name, bal));
    }
    file.close();
}

// ================= FILE SAVE =================
void saveAccounts() {
    ofstream file("accounts.txt");
    for (auto acc : accounts) {
        file << acc->getAccountNumber() << " "
             << acc->getName() << " "
             << acc->getType() << " "
             << acc->getBalance() << endl;
    }
    file.close();
}

// ================= HELPERS =================
BankAccount* findAccount(int accNo) {
    for (auto acc : accounts)
        if (acc->getAccountNumber() == accNo)
            return acc;
    return nullptr;
}

void deleteAccount(int accNo) {
    for (int i = 0; i < accounts.size(); i++) {
        if (accounts[i]->getAccountNumber() == accNo) {
            delete accounts[i];
            accounts.erase(accounts.begin() + i);
            cout << "Account deleted successfully.\n";
            return;
        }
    }
    cout << "Account not found.\n";
}

// ================= UI =================
void showMenu() {
    cout << "\n========== BANK SYSTEM ==========\n";
    cout << "1. Create Account\n";
    cout << "2. Deposit\n";
    cout << "3. Withdraw\n";
    cout << "4. Display All Accounts\n";
    cout << "5. Delete Account\n";
    cout << "6. Transaction History\n";
    cout << "7. Exit\n";
    cout << "Choose option: ";
}

// ================= MAIN =================
int main() {
    loadAccounts();

    int choice;

    do {
        showMenu();
        cin >> choice;

        if (choice == 1) {
            int accNo, type;
            string name;
            double bal;

            cout << "Enter Account No: ";
            cin >> accNo;

            if (findAccount(accNo)) {
                cout << "Account already exists!\n";
                continue;
            }

            cout << "Enter Name: ";
            cin >> name;

            cout << "Enter Balance: ";
            cin >> bal;

            cout << "1. Savings  2. Checking: ";
            cin >> type;

            if (type == 1)
                accounts.push_back(new SavingsAccount(accNo, name, bal));
            else
                accounts.push_back(new CheckingAccount(accNo, name, bal));

            cout << "Account Created!\n";
        }

        else if (choice == 2) {
            int accNo;
            double amt;

            cout << "Enter Account No: ";
            cin >> accNo;

            BankAccount* acc = findAccount(accNo);
            if (acc) {
                cout << "Enter Amount: ";
                cin >> amt;
                acc->deposit(amt);
            } else {
                cout << "Not found!\n";
            }
        }

        else if (choice == 3) {
            int accNo;
            double amt;

            cout << "Enter Account No: ";
            cin >> accNo;

            BankAccount* acc = findAccount(accNo);
            if (acc) {
                cout << "Enter Amount: ";
                cin >> amt;
                acc->withdraw(amt);
            } else {
                cout << "Not found!\n";
            }
        }

        else if (choice == 4) {
            for (auto acc : accounts)
                acc->display();
        }

        else if (choice == 5) {
            int accNo;
            cout << "Enter Account No to delete: ";
            cin >> accNo;
            deleteAccount(accNo);
        }

        else if (choice == 6) {
            int accNo;
            cout << "Enter Account No: ";
            cin >> accNo;

            BankAccount* acc = findAccount(accNo);
            if (acc)
                acc->showTransactions();
            else
                cout << "Not found!\n";
        }

    } while (choice != 7);

    saveAccounts();

    cout << "\nData saved successfully. Goodbye!\n";
    return 0;
}