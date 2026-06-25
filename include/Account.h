#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <string>
#include <vector>
#include "Transaction.h"

class Account {
private:
    std::string accountNumber;
    std::string customerId;
    double balance;
    std::string accountType; // "Savings" or "Checking"
    std::vector<Transaction> transactions;

public:
    Account();
    Account(std::string accNum, std::string custId, std::string accType, double initialDeposit = 0.0);

    std::string getAccountNumber() const;
    std::string getCustomerId() const;
    double getBalance() const;
    std::string getAccountType() const;
    const std::vector<Transaction>& getTransactions() const;

    bool deposit(double amount);
    bool withdraw(double amount);
    void addTransaction(const Transaction& tx);
    void displayAccountDetails() const;
    void displayTransactionHistory() const;
};

#endif // ACCOUNT_H
