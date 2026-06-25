#ifndef BANK_H
#define BANK_H

#include <string>
#include <map>
#include "Customer.h"
#include "Account.h"

class Bank {
private:
    std::map<std::string, Customer> customers;
    std::map<std::string, Account> accounts;
    int nextCustomerId;
    int nextAccountNumber;
    int nextTransactionId;

    std::string generateCustomerId();
    std::string generateAccountNumber();
    std::string generateTransactionId();
    std::string getCurrentTimestamp() const;

public:
    Bank();

    std::string createCustomer(const std::string& name, const std::string& contactInfo);
    std::string createAccount(const std::string& customerId, const std::string& accountType, double initialDeposit = 0.0);

    bool performDeposit(const std::string& accountNumber, double amount);
    bool performWithdrawal(const std::string& accountNumber, double amount);
    bool performTransfer(const std::string& fromAccountNumber, const std::string& toAccountNumber, double amount);

    void displayCustomerPortfolio(const std::string& customerId) const;
    void displayAccountDetails(const std::string& accountNumber) const;
    void displayRecentTransactions(const std::string& accountNumber) const;

    bool customerExists(const std::string& customerId) const;
    bool accountExists(const std::string& accountNumber) const;
};

#endif // BANK_H
