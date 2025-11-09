#include <bits/stdc++.h>
using namespace std;

class Account {
protected:
    string accountHolder;
    int accountNumber;
    double balance;
public:
    Account() {
        accountHolder = "Unknown";
        accountNumber = 0;
        balance = 0.0;
    }

    Account(string holder,int num,double b) {
        accountHolder = holder;
        accountNumber = num;
        balance = b;
    }

    void deposit(double amount) {
        if(amount > 0) {
            balance += amount;
            cout << "Deposited : " << amount << endl;
        } else {
            cout << "Invalid amount " << endl;
        }
    }

    void withdraw(double amount) {
        if(amount > 0 && amount <= balance) {
            balance -= amount;
            cout << "Withdrawn : " << amount << endl;
        } else {
            cout << "Invalid amount " << endl;
        }
    }

    virtual void displayInfo() {
        cout << "Account Holder : " << accountHolder << "\n"
             << "Account Number : " << accountNumber << "\n"
             << "Balance : " << balance << endl;
    }

    int getAccountnumber() {
        return accountNumber;
    }
};

class SavingAccount : public Account {
private:
    double interestRate;
public:
    SavingAccount(string holder,int num,double b,double rate)
        : Account(holder, num, b), interestRate(rate) {}

    void applyInterest() {
        balance += (balance * interestRate) / 100;

    }

    void displayInfo() override {
        Account::displayInfo();
        cout << "Interest rate : " << interestRate << "%" << endl;
    }
};

class Bank {
private:
    vector<Account*> accounts;
    int accountnum;
public:
    Bank() {
        accountnum = 1;
    }

    void addAccount(string holder,double b) {
        Account* temp = new Account(holder, accountnum, b);
        accounts.push_back(temp);
        accountnum++;
        cout << "Adding Account" << endl;
    }

    void addSavingAccount(string holder,double b,double rate) {
        Account* temp = new SavingAccount(holder, accountnum, b, rate);
        accounts.push_back(temp);
        accountnum++;
        cout << "Adding SavingAccount " << endl;
    }

    void displayAccounts() {
        for(auto& account:accounts) {
            account->displayInfo();
            cout << "=================================================" << endl;
        }
    }

    vector<Account*>& getAccounts() {
        return accounts;
    }

    ~Bank() {
        for(auto& account:accounts)
            delete account;
    }
};

int main() {
    Bank bank;
    bank.addAccount("Abdelaziz",1000);
    bank.addSavingAccount("Ahmed",10000,30);
    bank.displayAccounts();

    cout<<"Add Transaction"<<endl;
    bank.getAccounts().front()->deposit(600);
    bank.getAccounts().back()->withdraw(100);

    cout<<"================================================="<<endl;
    bank.displayAccounts();


    SavingAccount* acc1=dynamic_cast<SavingAccount*>(bank.getAccounts().back());
    acc1->applyInterest();
    acc1->displayInfo();

    return 0;
}
