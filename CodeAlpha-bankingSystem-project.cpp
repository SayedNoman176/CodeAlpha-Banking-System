
#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <limits>

using namespace std;

// ================= TRANSACTION CLASS =================

class Transaction {
public:
    int transactionID;
    string type;
    double amount;
    string description;

    Transaction(int id, string t, double a, string d) {
        transactionID = id;
        type = t;
        amount = a;
        description = d;
    }

    void display() const {
        cout << left
             << setw(8) << transactionID
             << setw(15) << type
             << setw(15) << amount
             << description << endl;
    }
};

// ================= CUSTOMER CLASS =================

class Customer {
public:
    int customerID;
    string name;
    string phone;
    string country;

    Customer(int id, string n, string p, string c) {
        customerID = id;
        name = n;
        phone = p;
        country = c;
    }

    void display() const {
        cout << "\nCustomer ID: " << customerID;
        cout << "\nName: " << name;
        cout << "\nPhone: " << phone;
        cout << "\nCountry: " << country << endl;
    }
};

// ================= ACCOUNT CLASS =================

class Account {
public:
    int accountNumber;
    int customerID;
    string accountType;
    double balance;

    vector<Transaction> history;

    Account(int acc, int cust, string type, double bal) {
        accountNumber = acc;
        customerID = cust;
        accountType = type;
        balance = bal;
    }

    void addTransaction(string type, double amount,
                        string description) {
        static int transactionID = 1;

        history.emplace_back(
            transactionID++, type, amount, description
        );
    }

    void deposit(double amount) {
        if (amount <= 0) {
            cout << "Invalid deposit amount!\n";
            return;
        }

        balance += amount;

        addTransaction(
            "Deposit", amount, "Money deposited"
        );

        cout << "Deposit successful!\n";
    }

    void withdraw(double amount) {
        if (amount <= 0) {
            cout << "Invalid withdrawal amount!\n";
        }
        else if (amount > balance) {
            cout << "Insufficient balance!\n";
        }
        else {
            balance -= amount;

            addTransaction(
                "Withdrawal", amount, "Money withdrawn"
            );

            cout << "Withdrawal successful!\n";
        }
    }

    void transfer(Account &receiver, double amount) {
        if (&receiver == this) {
            cout << "Cannot transfer to the same account!\n";
            return;
        }

        if (amount <= 0) {
            cout << "Invalid transfer amount!\n";
        }
        else if (amount > balance) {
            cout << "Insufficient balance!\n";
        }
        else {
            balance -= amount;
            receiver.balance += amount;

            addTransaction(
                "Transfer", amount, "Money sent"
            );

            receiver.addTransaction(
                "Received", amount, "Money received"
            );

            cout << "Transfer successful!\n";
        }
    }

    void showBalance() const {
        cout << "\nAccount Number: " << accountNumber;
        cout << "\nAccount Type: " << accountType;
        cout << "\nBalance: Rs. "
             << fixed << setprecision(2)
             << balance << endl;
    }

    void showTransactions() const {
        cout << "\n========== TRANSACTION HISTORY ==========\n";

        cout << left
             << setw(8) << "ID"
             << setw(15) << "Type"
             << setw(15) << "Amount"
             << "Description\n";

        int start = history.size() > 5
                  ? history.size() - 5 : 0;

        if (history.empty()) {
            cout << "No transactions available.\n";
            return;
        }

        for (int i = start; i < history.size(); i++) {
            history[i].display();
        }
    }
};

// ================= BANKING SYSTEM =================

class BankingSystem {
private:
    vector<Customer> customers;
    vector<Account> accounts;

    int nextCustomerID = 10;
    int nextAccountNumber = 1001;

    Customer* findCustomer(int id) {
        for (auto &c : customers) {
            if (c.customerID == id) {
                return &c;
            }
        }
        return nullptr;
    }

    Account* findAccount(int number) {
        for (auto &a : accounts) {
            if (a.accountNumber == number) {
                return &a;
            }
        }
        return nullptr;
    }

public:

    // Create Customer
    void createCustomer() {
        string name, phone, country;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "\nEnter Customer Name: ";
        getline(cin, name);

        cout << "Enter Phone Number: ";
        getline(cin, phone);

        cout << "Enter Country: ";
        getline(cin, country);

        if (name.empty() || phone.empty() || country.empty()) {
            cout << "Customer information cannot be empty!\n";
            return;
        }

        customers.emplace_back(
            nextCustomerID, name, phone, country
        );

        cout << "\nCustomer created successfully!\n";
        cout << "Your Customer ID is: "
             << nextCustomerID << endl;

        nextCustomerID++;
    }

    // Create Account
    void createAccount() {
        int id;
        double balance;
        string type;

        cout << "\nEnter Customer ID: ";
        cin >> id;

        if (findCustomer(id) == nullptr) {
            cout << "Customer not found!\n";
            return;
        }

        cout << "Enter Initial Deposit: ";
        cin >> balance;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid deposit amount!\n";
            return;
        }

        if (balance < 0) {
            cout << "Initial deposit cannot be negative!\n";
            return;
        }

        cout << "Enter Account Type: ";
        cin >> type;

        accounts.emplace_back(
            nextAccountNumber, id, type, balance
        );

        cout << "\nAccount created successfully!\n";
        cout << "Account Number: "
             << nextAccountNumber << endl;

        nextAccountNumber++;
    }

    // Deposit Money
    void depositMoney() {
        int number;
        double amount;

        cout << "\nEnter Account Number: ";
        cin >> number;

        Account* acc = findAccount(number);

        if (acc == nullptr) {
            cout << "Account not found!\n";
            return;
        }

        cout << "Enter Deposit Amount: ";
        cin >> amount;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid amount!\n";
            return;
        }

        acc->deposit(amount);
    }

    // Withdraw Money
    void withdrawMoney() {
        int number;
        double amount;

        cout << "\nEnter Account Number: ";
        cin >> number;

        Account* acc = findAccount(number);

        if (acc == nullptr) {
            cout << "Account not found!\n";
            return;
        }

        cout << "Enter Withdrawal Amount: ";
        cin >> amount;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid amount!\n";
            return;
        }

        acc->withdraw(amount);
    }

    // Transfer Funds
    void transferFunds() {
        int senderNumber, receiverNumber;
        double amount;

        cout << "\nEnter Sender Account Number: ";
        cin >> senderNumber;

        Account* sender = findAccount(senderNumber);

        if (sender == nullptr) {
            cout << "Sender account not found!\n";
            return;
        }

        cout << "Enter Receiver Account Number: ";
        cin >> receiverNumber;

        Account* receiver = findAccount(receiverNumber);

        if (receiver == nullptr) {
            cout << "Receiver account not found!\n";
            return;
        }

        cout << "Enter Transfer Amount: ";
        cin >> amount;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid amount!\n";
            return;
        }

        sender->transfer(*receiver, amount);
    }

    // View Account Information
    void viewAccount() {
        int number;

        cout << "\nEnter Account Number: ";
        cin >> number;

        Account* acc = findAccount(number);

        if (acc == nullptr) {
            cout << "Account not found!\n";
            return;
        }

        Customer* cust = findCustomer(acc->customerID);

        if (cust != nullptr) {
            cust->display();
        }

        acc->showBalance();
    }

    // View Transaction History
    void viewHistory() {
        int number;

        cout << "\nEnter Account Number: ";
        cin >> number;

        Account* acc = findAccount(number);

        if (acc == nullptr) {
            cout << "Account not found!\n";
            return;
        }

        acc->showTransactions();
    }

    // View Customer Information
    void viewCustomer() {
        int id;

        cout << "\nEnter Customer ID: ";
        cin >> id;

        Customer* cust = findCustomer(id);

        if (cust == nullptr) {
            cout << "Customer not found!\n";
            return;
        }

        cust->display();

        cout << "\nCustomer Accounts:\n";

        bool found = false;

        for (auto &a : accounts) {
            if (a.customerID == id) {
                a.showBalance();
                found = true;
            }
        }

        if (!found) {
            cout << "No accounts registered.\n";
        }
    }

    // Main Menu
    void menu() {
        int choice;

        do {
            cout << "\n================================\n";
            cout << "        BANKING SYSTEM\n";
            cout << "================================\n";

            cout << "1. Create Customer\n";
            cout << "2. Create Account\n";
            cout << "3. Deposit Money\n";
            cout << "4. Withdraw Money\n";
            cout << "5. Transfer Funds\n";
            cout << "6. View Account Information\n";
            cout << "7. View Transaction History\n";
            cout << "8. View Customer Information\n";
            cout << "0. Exit\n";

            cout << "\nEnter Your Choice: ";
            cin >> choice;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Please enter a valid menu number!\n";
                continue;
            }

            switch (choice) {
                case 1:
                    createCustomer();
                    break;

                case 2:
                    createAccount();
                    break;

                case 3:
                    depositMoney();
                    break;

                case 4:
                    withdrawMoney();
                    break;

                case 5:
                    transferFunds();
                    break;

                case 6:
                    viewAccount();
                    break;

                case 7:
                    viewHistory();
                    break;

                case 8:
                    viewCustomer();
                    break;

                case 0:
                    cout << "\nThank you for using our bank!\n";
                    break;

                default:
                    cout << "Invalid choice!\n";
            }

        } while (choice != 0);
    }
};

// ================= MAIN FUNCTION =================

int main() {
    BankingSystem bank;

    bank.menu();

    return 0;
}
