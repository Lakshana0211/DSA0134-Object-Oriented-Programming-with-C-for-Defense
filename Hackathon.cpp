#include <iostream>
#include <string>
using namespace std;

// Abstract Class
class Account {
protected:
    string name;
    int accNo;
    double balance;

public:
    Account(string n, int a, double b)
        : name(n), accNo(a), balance(b) {}

    virtual void deposit(double amt) {
        balance += amt;
    }

    virtual void withdraw(double amt) = 0;

    virtual void display() {
        cout << "\nAccount No: " << accNo;
        cout << "\nName: " << name;
        cout << "\nBalance: Rs." << balance << endl;
    }

    virtual ~Account() {
        cout << "\nAccount Closed.\n";
    }
};

// Single Inheritance
class SavingsAccount : public Account {
public:
    SavingsAccount(string n, int a, double b)
        : Account(n, a, b) {}

    void withdraw(double amt) override {
        if (amt > balance)
            throw "Insufficient Balance!";
        balance -= amt;
    }

    // Operator Overloading
    SavingsAccount operator+(double amt) {
        balance += amt;
        return *this;
    }
};

// Multilevel Inheritance
class PremiumSavings : public SavingsAccount {
public:
    PremiumSavings(string n, int a, double b)
        : SavingsAccount(n, a, b) {}

    void bonus() {
        balance += 500;
    }
};

// Multiple Inheritance
class Loan {
protected:
    double loanAmount;

public:
    Loan(double l = 0) {
        loanAmount = l;
    }

    void showLoan() {
        cout << "Loan Amount: Rs." << loanAmount << endl;
    }
};

class Customer : public PremiumSavings, public Loan {
public:
    Customer(string n, int a, double b, double l)
        : PremiumSavings(n, a, b), Loan(l) {}
};

// Function Overloading
class Transaction {
public:
    void transfer(int amt) {
        cout << "Transferred Rs." << amt << endl;
    }

    void transfer(double amt) {
        cout << "Transferred Rs." << amt << endl;
    }
};

int main() {

    try {

        // Dynamic Memory Allocation
        Account *acc =
            new Customer("Hasini", 1001, 10000, 50000);

        acc->display();

        acc->deposit(2000);

        cout << "\nAfter Deposit:\n";
        acc->display();

        acc->withdraw(3000);

        cout << "\nAfter Withdrawal:\n";
        acc->display();

        Transaction t;
        t.transfer(500);
        t.transfer(2500.75);

        delete acc;
    }

    catch(const char *msg) {
        cout << "\nException: " << msg << endl;
    }

    return 0;
}
