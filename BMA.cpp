#include <iostream>
#include <fstream>
#include <cstring>

using namespace std;

class BankAccount
{
private:
    int accountNumber;
    char name[50];
    float balance;

public:
    void createAccount()
    {
        cout << "\nEnter Account Number: ";
        cin >> accountNumber;
        cin.ignore();

        cout << "Enter Customer Name: ";
        cin.getline(name, 50);

        cout << "Enter Initial Deposit: ";
        cin >> balance;
    }

    void displayAccount() const
    {
        cout << "\n--------------------------------";
        cout << "\nAccount Number : " << accountNumber;
        cout << "\nCustomer Name  : " << name;
        cout << "\nBalance        : Rs. " << balance;
        cout << "\n--------------------------------";
    }

    int getAccountNumber() const
    {
        return accountNumber;
    }

    void deposit(float amount)
    {
        balance += amount;
    }

    bool withdraw(float amount)
    {
        if (amount > balance)
            return false;

        balance -= amount;
        return true;
    }

    float getBalance() const
    {
        return balance;
    }
};

// Create New Account
void createNewAccount()
{
    BankAccount account;

    ofstream file("bank.dat", ios::binary | ios::app);

    account.createAccount();
    file.write((char*)&account, sizeof(account));

    file.close();

    cout << "\nAccount Created Successfully!\n";
}

// Display All Accounts
void displayAllAccounts()
{
    BankAccount account;

    ifstream file("bank.dat", ios::binary);

    if (!file)
    {
        cout << "\nNo Records Found!\n";
        return;
    }

    while (file.read((char*)&account, sizeof(account)))
    {
        account.displayAccount();
    }

    file.close();
}

// Search Account
void searchAccount()
{
    int accNo;
    bool found = false;
    BankAccount account;

    cout << "\nEnter Account Number: ";
    cin >> accNo;

    ifstream file("bank.dat", ios::binary);

    while (file.read((char*)&account, sizeof(account)))
    {
        if (account.getAccountNumber() == accNo)
        {
            account.displayAccount();
            found = true;
            break;
        }
    }

    file.close();

    if (!found)
        cout << "\nAccount Not Found!\n";
}

// Deposit Money
void depositMoney()
{
    int accNo;
    float amount;
    bool found = false;

    cout << "\nEnter Account Number: ";
    cin >> accNo;

    cout << "Enter Deposit Amount: ";
    cin >> amount;

    fstream file("bank.dat", ios::binary | ios::in | ios::out);
    BankAccount account;

    while (file.read((char*)&account, sizeof(account)))
    {
        if (account.getAccountNumber() == accNo)
        {
            account.deposit(amount);

            file.seekp(file.tellg() - streampos(sizeof(account)));
            file.write((char*)&account, sizeof(account));

            found = true;

            cout << "\nDeposit Successful!";
            cout << "\nUpdated Balance: Rs. "
                 << account.getBalance() << endl;

            break;
        }
    }

    file.close();

    if (!found)
        cout << "\nAccount Not Found!\n";
}

// Withdraw Money
void withdrawMoney()
{
    int accNo;
    float amount;
    bool found = false;

    cout << "\nEnter Account Number: ";
    cin >> accNo;

    cout << "Enter Withdrawal Amount: ";
    cin >> amount;

    fstream file("bank.dat", ios::binary | ios::in | ios::out);
    BankAccount account;

    while (file.read((char*)&account, sizeof(account)))
    {
        if (account.getAccountNumber() == accNo)
        {
            if (!account.withdraw(amount))
            {
                cout << "\nInsufficient Balance!\n";
                file.close();
                return;
            }

            file.seekp(file.tellg() - streampos(sizeof(account)));
            file.write((char*)&account, sizeof(account));

            found = true;

            cout << "\nWithdrawal Successful!";
            cout << "\nRemaining Balance: Rs. "
                 << account.getBalance() << endl;

            break;
        }
    }

    file.close();

    if (!found)
        cout << "\nAccount Not Found!\n";
}

// Balance Inquiry
void checkBalance()
{
    int accNo;
    bool found = false;

    cout << "\nEnter Account Number: ";
    cin >> accNo;

    ifstream file("bank.dat", ios::binary);
    BankAccount account;

    while (file.read((char*)&account, sizeof(account)))
    {
        if (account.getAccountNumber() == accNo)
        {
            cout << "\nCurrent Balance: Rs. "
                 << account.getBalance() << endl;

            found = true;
            break;
        }
    }

    file.close();

    if (!found)
        cout << "\nAccount Not Found!\n";
}

// Main Function
int main()
{
    int choice;

    do
    {
        cout << "\n\n========== BANK MANAGEMENT SYSTEM ==========";
        cout << "\n1. Create New Account";
        cout << "\n2. Deposit Money";
        cout << "\n3. Withdraw Money";
        cout << "\n4. Check Balance";
        cout << "\n5. Search Account";
        cout << "\n6. Display All Accounts";
        cout << "\n7. Exit";
        cout << "\nEnter Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            createNewAccount();
            break;

        case 2:
            depositMoney();
            break;

        case 3:
            withdrawMoney();
            break;

        case 4:
            checkBalance();
            break;

        case 5:
            searchAccount();
            break;

        case 6:
            displayAllAccounts();
            break;

        case 7:
            cout << "\nThank You for Using the Bank Management System!\n";
            break;

        default:
            cout << "\nInvalid Choice!\n";
        }

    } while (choice != 7);

    return 0;
}
