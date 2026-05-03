#include <iostream>
#include <vector>
using namespace std;

class Account {
public:
    int accNo;
    string name;
    double balance;
    int transactionCount;

    Account(int a, string n, double b) {
        accNo = a;
        name = n;
        balance = b;
        transactionCount = 0;
    }

    void deposit(double amount) {
        if (amount <= 0) {
            cout << "Invalid deposit amount!" << endl;
        } else {
            balance += amount;
            transactionCount++;
            cout << "Amount deposited successfully!" << endl;
        }
    }

    void withdraw(double amount) {
        if (amount <= 0) {
            cout << "Invalid withdrawal amount!" << endl;
        } else if (balance - amount < 500) {
            cout << "Withdrawal failed! Minimum balance of Rs. 500 must be maintained." << endl;
        } else {
            balance -= amount;
            transactionCount++;
            cout << "Amount withdrawn successfully!" << endl;
        }
    }

    void display() {
        cout << "\nAccount Number: " << accNo << endl;
        cout << "Account Holder Name: " << name << endl;
        cout << "Balance: Rs. " << balance << endl;
        cout << "Transaction Count: " << transactionCount << endl;
    }
};

int findAccount(vector<Account> &accounts, int accNo) {
    for (int i = 0; i < accounts.size(); i++) {
        if (accounts[i].accNo == accNo) {
            return i;
        }
    }
    return -1;
}

int main() {
    vector<Account> accounts;
    int choice;

    do {
        cout << "\n===== Banking System Menu =====" << endl;
        cout << "1. Create Account" << endl;
        cout << "2. Deposit Money" << endl;
        cout << "3. Withdraw Money" << endl;
        cout << "4. View Account Details" << endl;
        cout << "5. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1) {
            int accNo;
            string name;
            double balance;

            cout << "Enter Account Number: ";
            cin >> accNo;

            if (findAccount(accounts, accNo) != -1) {
                cout << "Account number already exists!" << endl;
            } else {
                cout << "Enter Account Holder Name: ";
                cin.ignore();
                getline(cin, name);

                cout << "Enter Initial Balance: ";
                cin >> balance;

                if (balance < 500) {
                    cout << "Account cannot be created. Minimum balance should be Rs. 500." << endl;
                } else {
                    accounts.push_back(Account(accNo, name, balance));
                    cout << "Account created successfully!" << endl;
                }
            }
        }

        else if (choice == 2) {
            int accNo;
            double amount;

            cout << "Enter Account Number: ";
            cin >> accNo;

            int index = findAccount(accounts, accNo);

            if (index == -1) {
                cout << "Account not found!" << endl;
            } else {
                cout << "Enter Deposit Amount: ";
                cin >> amount;
                accounts[index].deposit(amount);
            }
        }

        else if (choice == 3) {
            int accNo;
            double amount;

            cout << "Enter Account Number: ";
            cin >> accNo;

            int index = findAccount(accounts, accNo);

            if (index == -1) {
                cout << "Account not found!" << endl;
            } else {
                cout << "Enter Withdrawal Amount: ";
                cin >> amount;
                accounts[index].withdraw(amount);
            }
        }

        else if (choice == 4) {
            int accNo;

            cout << "Enter Account Number: ";
            cin >> accNo;

            int index = findAccount(accounts, accNo);

            if (index == -1) {
                cout << "Account not found!" << endl;
            } else {
                accounts[index].display();
            }
        }

        else if (choice == 5) {
            cout << "Thank you for using Banking System!" << endl;
        }

        else {
            cout << "Invalid choice!" << endl;
        }

    } while (choice != 5);

    return 0;
}