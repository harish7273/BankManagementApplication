#include <iostream>
#include <fstream>
using namespace std;

class Bank {
    int accNo;
    char name[50];
    float balance;

public:
    void createAccount() {
        cout << "Enter Account Number: ";
        cin >> accNo;

        cout << "Enter Name: ";
        cin.ignore();
        cin.getline(name, 50);

        cout << "Enter Initial Balance: ";
        cin >> balance;
    }

    void showAccount() {
        cout << "\nAccount Number : " << accNo;
        cout << "\nName           : " << name;
        cout << "\nBalance        : " << balance << endl;
    }

    int getAccNo() {
        return accNo;
    }

    void deposit(float amount) {
        balance += amount;
    }

    void withdraw(float amount) {
        if (amount <= balance)
            balance -= amount;
        else
            cout << "Insufficient Balance!" << endl;
    }
};

void addAccount() {
    Bank b;

    ofstream file("bank.dat", ios::binary | ios::app);

    b.createAccount();

    file.write((char*)&b, sizeof(b));

    file.close();

    cout << "\nAccount Created Successfully!\n";
}

void displayAll() {
    Bank b;

    ifstream file("bank.dat", ios::binary);

    while (file.read((char*)&b, sizeof(b))) {
        b.showAccount();
    }

    file.close();
}

void searchAccount(int num) {
    Bank b;

    ifstream file("bank.dat", ios::binary);

    bool found = false;

    while (file.read((char*)&b, sizeof(b))) {
        if (b.getAccNo() == num) {
            b.showAccount();
            found = true;
        }
    }

    file.close();

    if (!found)
        cout << "Account Not Found!" << endl;
}

void depositAmount(int num) {
    Bank b;

    fstream file("bank.dat", ios::binary | ios::in | ios::out);

    bool found = false;
    float amt;

    while (file.read((char*)&b, sizeof(b))) {
        if (b.getAccNo() == num) {

            cout << "Enter Deposit Amount: ";
            cin >> amt;

            b.deposit(amt);

            int pos = -1 * sizeof(b);

            file.seekp(pos, ios::cur);

            file.write((char*)&b, sizeof(b));

            cout << "Amount Deposited Successfully!" << endl;

            found = true;
            break;
        }
    }

    file.close();

    if (!found)
        cout << "Account Not Found!" << endl;
}

void withdrawAmount(int num) {
    Bank b;

    fstream file("bank.dat", ios::binary | ios::in | ios::out);

    bool found = false;
    float amt;

    while (file.read((char*)&b, sizeof(b))) {
        if (b.getAccNo() == num) {

            cout << "Enter Withdraw Amount: ";
            cin >> amt;

            b.withdraw(amt);

            int pos = -1 * sizeof(b);

            file.seekp(pos, ios::cur);

            file.write((char*)&b, sizeof(b));

            cout << "Withdrawal Completed!" << endl;

            found = true;
            break;
        }
    }

    file.close();

    if (!found)
        cout << "Account Not Found!" << endl;
}

int main() {

    int choice;
    int accNo;

    do {

        cout << "\n===== BANK MANAGEMENT SYSTEM =====\n";

        cout << "1. Create Account\n";
        cout << "2. Display All Accounts\n";
        cout << "3. Search Account\n";
        cout << "4. Deposit Amount\n";
        cout << "5. Withdraw Amount\n";
        cout << "6. Exit\n";

        cout << "Enter Your Choice : ";
        cin >> choice;

        switch (choice) {

        case 1:
            addAccount();
            break;

        case 2:
            displayAll();
            break;

        case 3:
            cout << "Enter Account Number: ";
            cin >> accNo;

            searchAccount(accNo);
            break;

        case 4:
            cout << "Enter Account Number: ";
            cin >> accNo;

            depositAmount(accNo);
            break;

        case 5:
            cout << "Enter Account Number: ";
            cin >> accNo;

            withdrawAmount(accNo);
            break;

        case 6:
            cout << "Thank You!" << endl;
            break;

        default:
            cout << "Invalid Choice!" << endl;
        }

    } while (choice != 6);

    return 0;
}