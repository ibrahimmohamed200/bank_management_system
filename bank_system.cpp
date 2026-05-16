#include <iostream> 
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>
#include <limits>
#include <memory>
#include <algorithm>

using namespace std;

// ==========================================
// Constants & Configurations
// ==========================================
const string ADMIN_USER = "admin";
const string ADMIN_PASS = "admin123";
const string DATA_FILE = "accounts.txt";

// ==========================================
// Utility Functions
// ==========================================

// Clears the input buffer to handle erroneous input
void clearBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Safely reads an integer from the user
int readInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;

        if (!cin.fail()) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }

        cout << "Invalid input. Please enter a valid integer.\n";
        clearBuffer();
    }
}

// Safely reads a double from the user
double readDouble(const string& prompt) {
    double value;
    while (true) {
        cout << prompt;
        cin >> value;

        if (!cin.fail()) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }

        cout << "Invalid input. Please enter a valid amount.\n";
        clearBuffer();
    }
}

// Safely reads a string (including spaces) from the user
string readString(const string& prompt) {
    string value;
    cout << prompt;
    getline(cin, value);
    return value;
}
// Provides a clear visual separation instead of relying on system("cls")
void printSeparator() {
    cout << "\n========================================================\n";
}

// ==========================================
// Enums and Structs
// ==========================================
enum class AccountType { Savings = 0, Current = 1 };

struct Transaction {
    string type;
    double amount;
    double balanceAfter;

    void save(ostream& out) const {
        out << type << "\n" << amount << " " << balanceAfter << "\n";
    }

    void load(istream& in) {
        getline(in >> ws, type);
        in >> amount >> balanceAfter;
    }
};

// ==========================================
// BankAccount Class Hierarchy
// ==========================================
class BankAccount {
protected:
    string name;
    int accountNum;
    double balance;
    vector<Transaction> transactions;

    void addTransaction(const string& tType, double amount, double balAfter) {
        transactions.push_back({tType, amount, balAfter});
    }

public:
    BankAccount(string n, int ac, double bal) : name(n), accountNum(ac), balance(bal) {}
    virtual ~BankAccount() = default;

    int getAccountNum() const { return accountNum; }
    string getName() const { return name; }
    double getBalance() const { return balance; }
    void setName(const string& n) { name = n; }

    virtual AccountType getType() const = 0;
    virtual string getTypeString() const = 0;

    virtual void deposit(double amount) {
        if (amount <= 0) {
            cout << "Deposit amount must be positive!\n";
            return;
        }
        balance += amount;
        addTransaction("Deposit", amount, balance);
        cout << "Successfully deposited $" << fixed << setprecision(2) << amount << ". New balance: $" << balance << "\n";
    }

    virtual bool withdraw(double amount) {
        if (amount <= 0) {
            cout << "Withdrawal amount must be positive!\n";
            return false;
        }
        if (balance >= amount) {
            balance -= amount;
            addTransaction("Withdrawal", amount, balance);
            cout << "Successfully withdrew $" << fixed << setprecision(2) << amount << ". New balance: $" << balance << "\n";
            return true;
        }
        cout << "Insufficient balance! Available: $" << fixed << setprecision(2) << balance << "\n";
        return false;
    }

    void restoreTransaction(const Transaction& t) {
        transactions.push_back(t);
    }

    void displayRow() const {
        cout << left << setw(15) << accountNum 
             << setw(20) << name 
             << setw(15) << getTypeString() 
             << "$" << fixed << setprecision(2) << balance << "\n";
    }

    virtual void displayDetails() const {
        cout << "\n--- Account Details ---\n";
        cout << "Account Num : " << accountNum << "\n";
        cout << "Holder Name : " << name << "\n";
        cout << "Account Type: " << getTypeString() << "\n";
        cout << "Balance     : $" << fixed << setprecision(2) << balance << "\n";
    }

    void displayTransactions() const {
        cout << "\n--- Transaction History (Account " << accountNum << ") ---\n";
        if (transactions.empty()) {
            cout << "No transactions found.\n";
            return;
        }
        cout << left << setw(20) << "Type" << right << setw(15) << "Amount" << setw(20) << "Resulting Balance\n";
        cout << string(55, '-') << "\n";
        for (const auto& t : transactions) {
            cout << left << setw(20) << t.type 
                 << right << "$" << setw(14) << fixed << setprecision(2) << t.amount 
                 << "$" << setw(19) << t.balanceAfter << "\n";
        }
    }

    virtual void save(ostream& out) const {
        out << static_cast<int>(getType()) << "\n";
        out << accountNum << "\n" << name << "\n" << balance << "\n";
        saveDerivedParams(out);
        out << transactions.size() << "\n";
        for (const auto& t : transactions) {
            t.save(out);
        }
    }

    virtual void loadDerivedParams(istream& in) = 0;
    virtual void saveDerivedParams(ostream& out) const = 0;
};

class SavingsAccount : public BankAccount {
private:
    double interestRate;
public:
    SavingsAccount(string n, int ac, double bal, double rate = 0.03) 
        : BankAccount(n, ac, bal), interestRate(rate) {}

    AccountType getType() const override { return AccountType::Savings; }
    string getTypeString() const override { return "Savings"; }

    void applyInterest() {
        double interest = balance * interestRate;
        if (interest > 0) {
            balance += interest;
            addTransaction("Interest Applied", interest, balance);
        }
    }

    void displayDetails() const override {
        BankAccount::displayDetails();
        cout << "Int. Rate   : " << fixed << setprecision(1) << (interestRate * 100) << "%\n";
    }

    void saveDerivedParams(ostream& out) const override {
        out << interestRate << "\n";
    }

    void loadDerivedParams(istream& in) override {
        in >> interestRate;
    }
};

class CurrentAccount : public BankAccount {
private:
    double overdraftLimit;
public:
    CurrentAccount(string n, int ac, double bal, double limit = 500.0) 
        : BankAccount(n, ac, bal), overdraftLimit(limit) {}

    AccountType getType() const override { return AccountType::Current; }
    string getTypeString() const override { return "Current"; }

    bool withdraw(double amount) override {
        if (amount <= 0) {
            cout << "Withdrawal amount must be positive!\n";
            return false;
        }
        if (balance + overdraftLimit >= amount) {
            balance -= amount;
            addTransaction("Withdrawal", amount, balance);
            cout << "Successfully withdrew $" << fixed << setprecision(2) << amount << ". New balance: $" << balance << "\n";
            return true;
        }
        cout << "Amount exceeds overdraft limit! Max available: $" 
             << fixed << setprecision(2) << (balance + overdraftLimit) << "\n";
        return false;
    }

    void displayDetails() const override {
        BankAccount::displayDetails();
        cout << "Overdraft   : $" << fixed << setprecision(2) << overdraftLimit << "\n";
    }

    void saveDerivedParams(ostream& out) const override {
        out << overdraftLimit << "\n";
    }

    void loadDerivedParams(istream& in) override {
        in >> overdraftLimit;
    }
};

// ==========================================
// BankManagement Class
// ==========================================
class BankManagement {
private:
    vector<unique_ptr<BankAccount>> accounts;

    BankAccount* findAccount(int accNum) const {
        for (const auto& acc : accounts) {
            if (acc->getAccountNum() == accNum) {
                return acc.get();
            }
        }
        return nullptr;
    }

    bool authenticateAdmin() const {
        printSeparator();
        cout << "ADMIN AUTHENTICATION REQUIRED\n";
        string user = readString("Username: ");
        string pass = readString("Password: ");
        if (user == ADMIN_USER && pass == ADMIN_PASS) {
            cout << "Access Granted.\n";
            return true;
        }
        cout << "Access Denied!\n";
        return false;
    }

    void printAccountsHeader() const {
        cout << left << setw(15) << "Account Num" 
             << setw(20) << "Name" 
             << setw(15) << "Type" 
             << "Balance\n";
        cout << string(65, '-') << "\n";
    }

public:
    BankManagement() {
        loadData();
    }

    ~BankManagement() {
        saveData();
    }

    void loadData() {
        ifstream file(DATA_FILE);
        if (!file) return; // No file yet, fresh start

        accounts.clear();
        int typeInt;
        while (file >> typeInt) {
            int accNum;
            string name;
            double bal;
            
            file >> accNum;
            getline(file >> ws, name);
            file >> bal;

            unique_ptr<BankAccount> acc;
            if (typeInt == static_cast<int>(AccountType::Savings)) {
                acc = unique_ptr<BankAccount>(new SavingsAccount(name, accNum, bal));
            } else {
                acc = unique_ptr<BankAccount>(new CurrentAccount(name, accNum, bal));
            }
            acc->loadDerivedParams(file);

            size_t numTx;
            file >> numTx;
            for (size_t i = 0; i < numTx; ++i) {
                Transaction t;
                t.load(file);
                acc->restoreTransaction(t);
            }
            accounts.push_back(move(acc));
        }
    }

    void saveData() const {
        ofstream file(DATA_FILE);
        for (const auto& acc : accounts) {
            acc->save(file);
        }
    }

    // --- Admin Operations ---
    
    void createAccount() {
        if (!authenticateAdmin()) return;
        
        int accNum = readInt("Enter New Account Number: ");
        if (findAccount(accNum) != nullptr) {
            cout << "Error: Account number " << accNum << " already exists!\n";
            return;
        }

        string name = readString("Enter Account Holder Name: ");
        double bal = readDouble("Enter Initial Balance: ");
        if (bal < 0) {
            cout << "Error: Initial balance cannot be negative!\n";
            return;
        }

        int typeChoice = readInt("Select Account Type (1: Savings, 2: Current): ");
        if (typeChoice == 1) {
            double rate = readDouble("Enter Interest Rate (e.g., 0.05 for 5%): ");
            accounts.push_back(unique_ptr<BankAccount>(new SavingsAccount(name, accNum, bal, rate)));
        } else if (typeChoice == 2) {
            double limit = readDouble("Enter Overdraft Limit: ");
            accounts.push_back(unique_ptr<BankAccount>(new CurrentAccount(name, accNum, bal, limit)));
        } else {
            cout << "Invalid selection! Account creation cancelled.\n";
            return;
        }
        
        // Initial transaction record
        accounts.back()->restoreTransaction({"Initial Deposit", bal, bal});
        
        cout << "Account created successfully.\n";
        saveData();
    }

    void deleteAccount() {
        if (!authenticateAdmin()) return;

        int accNum = readInt("Enter Account Number to Delete: ");
        for (auto it = accounts.begin(); it != accounts.end(); ++it) {
            if ((*it)->getAccountNum() == accNum) {
                string confirm = readString("Are you sure you want to delete account " + to_string(accNum) + "? (y/n): ");
                if (confirm == "y" || confirm == "Y") {
                    accounts.erase(it);
                    cout << "Account deleted successfully.\n";
                    saveData();
                } else {
                    cout << "Deletion cancelled.\n";
                }
                return;
            }
        }
        cout << "Account not found!\n";
    }

    void showAllAccounts() const {
        if (!authenticateAdmin()) return;

        if (accounts.empty()) {
            cout << "No accounts exist.\n";
            return;
        }
        printAccountsHeader();
        for (const auto& acc : accounts) {
            acc->displayRow();
        }
    }

    void generateReports() const {
        if (!authenticateAdmin()) return;

        if (accounts.empty()) {
            cout << "No accounts exist for generating reports.\n";
            return;
        }

        double totalMoney = 0;
        double highestBal = numeric_limits<double>::lowest();
        double lowestBal = numeric_limits<double>::max();
        BankAccount* highestAcc = nullptr;
        BankAccount* lowestAcc = nullptr;

        for (const auto& acc : accounts) {
            double bal = acc->getBalance();
            totalMoney += bal;
            if (bal > highestBal) {
                highestBal = bal;
                highestAcc = acc.get();
            }
            if (bal < lowestBal) {
                lowestBal = bal;
                lowestAcc = acc.get();
            }
        }

        printSeparator();
        cout << "BANK REPORTS & STATISTICS\n";
        cout << "Total Number of Accounts : " << accounts.size() << "\n";
        cout << "Total Money in Bank      : $" << fixed << setprecision(2) << totalMoney << "\n";
        cout << "Average Account Balance  : $" << (totalMoney / accounts.size()) << "\n";
        if (highestAcc) cout << "Highest Balance Account  : " << highestAcc->getName() << " ($" << highestAcc->getBalance() << ")\n";
        if (lowestAcc) cout << "Lowest Balance Account   : " << lowestAcc->getName() << " ($" << lowestAcc->getBalance() << ")\n";
        printSeparator();
    }

    void applySystemInterest() {
        if (!authenticateAdmin()) return;
        int count = 0;
        for (const auto& acc : accounts) {
            if (acc->getType() == AccountType::Savings) {
                static_cast<SavingsAccount*>(acc.get())->applyInterest();
                count++;
            }
        }
        cout << "Applied interest to " << count << " Savings Accounts.\n";
        saveData();
    }

    // --- User Operations ---

    void performDeposit() {
        int accNum = readInt("Enter Account Number: ");
        BankAccount* acc = findAccount(accNum);
        if (acc) {
            double amount = readDouble("Enter Amount to Deposit: ");
            acc->deposit(amount);
            saveData();
        } else {
            cout << "Account not found!\n";
        }
    }

    void performWithdrawal() {
        int accNum = readInt("Enter Account Number: ");
        BankAccount* acc = findAccount(accNum);
        if (acc) {
            double amount = readDouble("Enter Amount to Withdraw: ");
            if (acc->withdraw(amount)) {
                saveData();
            }
        } else {
            cout << "Account not found!\n";
        }
    }

    void performTransfer() {
        int fromAccNum = readInt("Enter Your Account Number: ");
        BankAccount* fromAcc = findAccount(fromAccNum);
        if (!fromAcc) {
            cout << "Sender account not found!\n";
            return;
        }

        int toAccNum = readInt("Enter Recipient Account Number: ");
        BankAccount* toAcc = findAccount(toAccNum);
        if (!toAcc) {
            cout << "Recipient account not found!\n";
            return;
        }

        if (fromAccNum == toAccNum) {
            cout << "Cannot transfer to the same account!\n";
            return;
        }

        double amount = readDouble("Enter Amount to Transfer: ");
        if (amount <= 0) {
            cout << "Transfer amount must be positive.\n";
            return;
        }

        if (fromAcc->withdraw(amount)) {
            toAcc->deposit(amount);
            
            // Overwrite the generic deposit/withdraw transactions with a descriptive transfer transaction
            fromAcc->restoreTransaction({"Transfer to " + to_string(toAccNum), amount, fromAcc->getBalance()});
            toAcc->restoreTransaction({"Transfer from " + to_string(fromAccNum), amount, toAcc->getBalance()});
            
            cout << "Transfer complete.\n";
            saveData();
        }
    }

    void searchAccount() const {
        cout << "\n1. Search by Account Number\n";
        cout << "2. Search by Name (Partial match)\n";
        int choice = readInt("Enter choice: ");

        if (choice == 1) {
            int accNum = readInt("Enter Account Number: ");
            BankAccount* acc = findAccount(accNum);
            if (acc) {
                acc->displayDetails();
            } else {
                cout << "Account not found.\n";
            }
        } else if (choice == 2) {
            string q = readString("Enter Name (or part of it): ");
            // transform to lower for case-insensitive search
            string qLower = q;
            transform(qLower.begin(), qLower.end(), qLower.begin(), ::tolower);

            bool found = false;
            for (const auto& acc : accounts) {
                string nLower = acc->getName();
                transform(nLower.begin(), nLower.end(), nLower.begin(), ::tolower);
                if (nLower.find(qLower) != string::npos) {
                    if (!found) printAccountsHeader();
                    acc->displayRow();
                    found = true;
                }
            }
            if (!found) cout << "No accounts match that name.\n";
        } else {
            cout << "Invalid choice.\n";
        }
    }

    void printAccountTransactions() const {
        int accNum = readInt("Enter Account Number: ");
        BankAccount* acc = findAccount(accNum);
        if (acc) {
            acc->displayTransactions();
        } else {
            cout << "Account not found!\n";
        }
    }

    void updateAccountName() {
        int accNum = readInt("Enter Account Number: ");
        BankAccount* acc = findAccount(accNum);
        if (acc) {
            string newName = readString("Enter New Account Holder Name: ");
            acc->setName(newName);
            cout << "Account name updated successfully.\n";
            saveData();
        } else {
            cout << "Account not found!\n";
        }
    }

    void sortAccounts() {
        if (accounts.empty()) {
            cout << "No accounts to sort.\n";
            return;
        }

        cout << "\n1. Sort by Balance (Descending)\n";
        cout << "2. Sort by Name (Alphabetical)\n";
        cout << "3. Sort by Account Number\n";
        int choice = readInt("Select sorting method: ");

        if (choice == 1) {
            sort(accounts.begin(), accounts.end(), [](const unique_ptr<BankAccount>& a, const unique_ptr<BankAccount>& b) {
                return a->getBalance() > b->getBalance();
            });
            cout << "Sorted by Balance.\n";
        } else if (choice == 2) {
            sort(accounts.begin(), accounts.end(), [](const unique_ptr<BankAccount>& a, const unique_ptr<BankAccount>& b) {
                return a->getName() < b->getName();
            });
            cout << "Sorted by Name.\n";
        } else if (choice == 3) {
            sort(accounts.begin(), accounts.end(), [](const unique_ptr<BankAccount>& a, const unique_ptr<BankAccount>& b) {
                return a->getAccountNum() < b->getAccountNum();
            });
            cout << "Sorted by Account Number.\n";
        } else {
            cout << "Invalid choice.\n";
            return;
        }
        
        // Print results
        printAccountsHeader();
        for (const auto& acc : accounts) {
            acc->displayRow();
        }
    }
};

// ==========================================
// Main Application Loop
// ==========================================
int main() {
    BankManagement bank;
    int choice;

    do {
        printSeparator();
        cout << "      PREMIUM BANK MANAGEMENT SYSTEM      \n";
        printSeparator();
        cout << "-- Admin Tools --\n";
        cout << "1. Create New Account (Admin)\n";
        cout << "2. Delete Account (Admin)\n";
        cout << "3. Show All Accounts (Admin)\n";
        cout << "4. Generate Reports (Admin)\n";
        cout << "5. Apply Interest to Savings (Admin)\n";
        cout << "\n-- General Tools --\n";
        cout << "6. Deposit Money\n";
        cout << "7. Withdraw Money\n";
        cout << "8. Transfer Money\n";
        cout << "9. Search Account Details\n";
        cout << "10. View Transaction History\n";
        cout << "11. Update Account Name\n";
        cout << "12. Sort Accounts\n";
        cout << "0. Exit\n";
        printSeparator();

        choice = readInt("Enter Your Choice: ");

        switch (choice) {
            case 1: bank.createAccount(); break;
            case 2: bank.deleteAccount(); break;
            case 3: bank.showAllAccounts(); break;
            case 4: bank.generateReports(); break;
            case 5: bank.applySystemInterest(); break;
            case 6: bank.performDeposit(); break;
            case 7: bank.performWithdrawal(); break;
            case 8: bank.performTransfer(); break;
            case 9: bank.searchAccount(); break;
            case 10: bank.printAccountTransactions(); break;
            case 11: bank.updateAccountName(); break;
            case 12: bank.sortAccounts(); break;
            case 0: cout << "Exiting system. Have a great day!\n"; break;
            default: cout << "Invalid Selection! Try again.\n"; break;
        }

    } while (choice != 0);

    return 0;
}