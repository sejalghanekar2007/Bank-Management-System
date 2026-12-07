
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <limits>
using namespace std;

class BankAccount
{
private:
    int accountNumber;
    string customerName;
    double balance;

public:
    BankAccount(int accNo, string name, double amount)
    {
        accountNumber = accNo;
        customerName = name;
        balance = amount;
    }

    int getAccountNumber()
    {
        return accountNumber;
    }

    string getCustomerName()
    {
        return customerName;
    }

    double getBalance()
    {
        return balance;
    }

    void deposit(double amount)
    {
        balance = balance + amount;
    }

    bool withdraw(double amount)
    {
        if (amount > 0 && amount <= balance)
        {
            balance = balance - amount;
            return true;
        }
        return false;
    }

    void display()
    {
        cout << "\nAccount Number: " << accountNumber;
        cout << "\nCustomer Name: " << customerName;
        cout << "\nBalance: Rs. " << balance << endl;
    }
};

vector<BankAccount> loadAccounts()
{
    vector<BankAccount> accounts;
    ifstream file("accounts.txt");

    string line;

    while (getline(file, line))
    {
        stringstream ss(line);
        string accNo, name, balance;

        getline(ss, accNo, '|');
        getline(ss, name, '|');
        getline(ss, balance);

        if (!accNo.empty() && !name.empty() && !balance.empty())
        {
            accounts.push_back(
                BankAccount(stoi(accNo), name, stod(balance))
            );
        }
    }

    file.close();
    return accounts;
}

void saveAccounts(vector<BankAccount> accounts)
{
    ofstream file("accounts.txt");

    for (int i = 0; i < accounts.size(); i++)
    {
        file << accounts[i].getAccountNumber() << "|"
             << accounts[i].getCustomerName() << "|"
             << accounts[i].getBalance() << endl;
    }

    file.close();
}

int findAccount(vector<BankAccount> accounts, int accNo)
{
    for (int i = 0; i < accounts.size(); i++)
    {
        if (accounts[i].getAccountNumber() == accNo)
        {
            return i;
        }
    }

    return -1;
}

int main()
{
    vector<BankAccount> accounts = loadAccounts();
    int choice;

    do
    {
        cout << "\n===== BANK MANAGEMENT SYSTEM =====";
        cout << "\n1. Create Account";
        cout << "\n2. Deposit Money";
        cout << "\n3. Withdraw Money";
        cout << "\n4. Check Balance";
        cout << "\n5. Display All Accounts";
        cout << "\n6. Exit";

        cout << "\n\nEnter Your Choice: ";
        cin >> choice;

        if (choice == 1)
        {
            int accNo = 1001;

            for (int i = 0; i < accounts.size(); i++)
            {
                if (accounts[i].getAccountNumber() >= accNo)
                {
                    accNo = accounts[i].getAccountNumber() + 1;
                }
            }

            string name;
            double amount;

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Enter Customer Name: ";
            getline(cin, name);

            cout << "Enter Initial Balance: ";
            cin >> amount;

            if (name.empty() || amount < 0)
            {
                cout << "\nInvalid Details!";
            }
            else
            {
                accounts.push_back(BankAccount(accNo, name, amount));
                saveAccounts(accounts);

                cout << "\nAccount Created Successfully!";
                cout << "\nYour Account Number is: " << accNo;
            }
        }

        else if (choice == 2)
        {
            int accNo;
            double amount;

            cout << "Enter Account Number: ";
            cin >> accNo;

            int index = findAccount(accounts, accNo);

            if (index != -1)
            {
                cout << "Enter Amount to Deposit: ";
                cin >> amount;

                if (amount > 0)
                {
                    accounts[index].deposit(amount);
                    saveAccounts(accounts);
                    cout << "\nMoney Deposited Successfully!";
                }
                else
                {
                    cout << "\nInvalid Amount!";
                }
            }
            else
            {
                cout << "\nAccount Not Found!";
            }
        }

        else if (choice == 3)
        {
            int accNo;
            double amount;

            cout << "Enter Account Number: ";
            cin >> accNo;

            int index = findAccount(accounts, accNo);

            if (index != -1)
            {
                cout << "Enter Amount to Withdraw: ";
                cin >> amount;

                if (accounts[index].withdraw(amount))
                {
                    saveAccounts(accounts);
                    cout << "\nWithdrawal Successful!";
                }
                else
                {
                    cout << "\nInsufficient Balance or Invalid Amount!";
                }
            }
            else
            {
                cout << "\nAccount Not Found!";
            }
        }

        else if (choice == 4)
        {
            int accNo;

            cout << "Enter Account Number: ";
            cin >> accNo;

            int index = findAccount(accounts, accNo);

            if (index != -1)
            {
                accounts[index].display();
            }
            else
            {
                cout << "\nAccount Not Found!";
            }
        }

        else if (choice == 5)
        {
            if (accounts.empty())
            {
                cout << "\nNo Accounts Available!";
            }
            else
            {
                for (int i = 0; i < accounts.size(); i++)
                {
                    accounts[i].display();
                }
            }
        }

        else if (choice == 6)
        {
            cout << "\nThank You for Using Bank Management System!";
        }

        else
        {
            cout << "\nInvalid Choice! Try Again.";
        }

    } while (choice != 6);

    return 0;
}
