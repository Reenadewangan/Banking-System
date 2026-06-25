#include "Account.h"
#include <iostream>
#include <iomanip>

using namespace std;

Account::Account() : balance(0.0) {}

Account::Account(string accNum, string custId, string accType, double initialDeposit)
    : accountNumber(accNum), customerId(custId), balance(initialDeposit), accountType(accType) {}

string Account::getAccountNumber() const { return accountNumber; }
string Account::getCustomerId() const { return customerId; }
double Account::getBalance() const { return balance; }
string Account::getAccountType() const { return accountType; }
const vector<Transaction>& Account::getTransactions() const { return transactions; }

bool Account::deposit(double amount) {
    if (amount <= 0) return false;
    balance += amount;
    return true;
}

bool Account::withdraw(double amount) {
    if (amount <= 0 || amount > balance) return false;
    balance -= amount;
    return true;
}

void Account::addTransaction(const Transaction& tx) {
    transactions.push_back(tx);
}

void Account::displayAccountDetails() const {
    cout << "Account Number: " << accountNumber << "\n"
         << "Customer ID:    " << customerId << "\n"
         << "Account Type:   " << accountType << "\n"
         << "Current Balance: $" << fixed << setprecision(2) << balance << "\n";
}

void Account::displayTransactionHistory() const {
    cout << "===============================================================================\n";
    cout << "                         TRANSACTION HISTORY FOR " << accountNumber << "\n";
    cout << "===============================================================================\n";
    if (transactions.empty()) {
        cout << "No transactions recorded yet for this account.\n";
        cout << "===============================================================================\n";
        return;
    }
    cout << left << setw(12) << "Tx ID"
         << setw(22) << "Timestamp"
         << setw(15) << "Type"
         << right << setw(12) << "Amount ($)"
         << setw(15) << "Balance ($)" << "\n";
    cout << "-------------------------------------------------------------------------------\n";
    for (const auto& tx : transactions) {
        tx.display();
    }
    cout << "===============================================================================\n";
}
