#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;

//Create BankAccount Class
class BankAccount {
    int accountNumber;
    char name[50];
    double balance;

public:
    void createAccount();
    void showAccount() const;
    void deposit(double);
    void withdraw(double);
    int getAccountNumber() const;
    double getBalance() const;
};

//Define Class Functions
//Create Account

void BankAccount::createAccount() {
    cout << "\nEnter Account Number: ";
    cin >> accountNumber;
    cin.ignore();
    cout << "Enter Account Holder Name: ";
    cin.getline(name, 50);
    cout << "Enter Initial Balance: ";
    cin >> balance;
    cout << "\nAccount Created Successfully!\n";
}

//Show Account Details

void BankAccount::showAccount() const {
    cout << "\nAccount Number: " << accountNumber;
    cout << "\nAccount Holder Name: " << name;
    cout << "\nBalance: " << balance << endl;
}

//Deposit Money

void BankAccount::deposit(double amount) {
    balance += amount;
}

//Withdraw Money

void BankAccount::withdraw(double amount) {
    balance -= amount;
}

//Getter Functions

int BankAccount::getAccountNumber() const {
    return accountNumber;
}

double BankAccount::getBalance() const {
    return balance;
}

//File Handling Functions
//Write Account to File
void writeAccount() {
    BankAccount acc;
    ofstream outFile("bank.dat", ios::binary | ios::app);
    acc.createAccount();
    outFile.write(reinterpret_cast<char*>(&acc), sizeof(BankAccount));
    outFile.close();
}


//Display Account by Number

void displayAccount(int n) {
    BankAccount acc;
    ifstream inFile("bank.dat", ios::binary);
    bool found = false;

    while (inFile.read(reinterpret_cast<char*>(&acc), sizeof(BankAccount))) {
        if (acc.getAccountNumber() == n) {
            acc.showAccount();
            found = true;
        }
    }
    inFile.close();

    if (!found)
        cout << "\nAccount not found!\n";
}

//Deposit or Withdraw

void depositWithdraw(int n, int option) {
    BankAccount acc;
    fstream file("bank.dat", ios::binary | ios::in | ios::out);
    bool found = false;

    while (file.read(reinterpret_cast<char*>(&acc), sizeof(BankAccount))) {
        if (acc.getAccountNumber() == n) {
            acc.showAccount();
            double amount;

            if (option == 1) {
                cout << "\nEnter amount to deposit: ";
                cin >> amount;
                acc.deposit(amount);
            } else {
                cout << "\nEnter amount to withdraw: ";
                cin >> amount;
                if (amount > acc.getBalance()) {
                    cout << "Insufficient balance!";
                    return;
                }
                acc.withdraw(amount);
            }

            int pos = (-1) * static_cast<int>(sizeof(BankAccount));
            file.seekp(pos, ios::cur);
            file.write(reinterpret_cast<char*>(&acc), sizeof(BankAccount));
            cout << "\nTransaction Successful!\n";
            found = true;
            break;
        }
    }
    file.close();

    if (!found)
        cout << "\nAccount not found!\n";
}

//Menu Function

void menu() {
    cout << "\n====== MINI BANKING SYSTEM ======\n";
    cout << "1. Create New Account\n";
    cout << "2. Deposit Money\n";
    cout << "3. Withdraw Money\n";
    cout << "4. Check Balance\n";
    cout << "5. Exit\n";
    cout << "Enter your choice: ";
}

//Main Function

int main() {
    int choice;
    int accNo;

    do {
        menu();
        cin >> choice;

        switch (choice) {
        case 1:
            writeAccount();
            break;

        case 2:
            cout << "Enter Account Number: ";
            cin >> accNo;
            depositWithdraw(accNo, 1);
            break;

        case 3:
            cout << "Enter Account Number: ";
            cin >> accNo;
            depositWithdraw(accNo, 2);
            break;

        case 4:
            cout << "Enter Account Number: ";
            cin >> accNo;
            displayAccount(accNo);
            break;

        case 5:
            cout << "\nThank you for using the Banking System!\n";
            break;

        default:
            cout << "\nInvalid choice!\n";
        }

    } while (choice != 5);

    return 0;
}

