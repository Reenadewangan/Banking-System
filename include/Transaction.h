#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>

class Transaction {
private:
    std::string transactionId;
    std::string timestamp;
    std::string type; // "Deposit", "Withdrawal", "Transfer Out", "Transfer In"
    double amount;
    double postBalance;
    std::string referenceAccount; // relevant for transfers

public:
    Transaction(std::string txId, std::string timeStr, std::string txType, double amt, double postBal, std::string refAcc = "");

    std::string getTransactionId() const;
    std::string getTimestamp() const;
    std::string getType() const;
    double getAmount() const;
    double getPostBalance() const;
    std::string getReferenceAccount() const;

    void display() const;
};

#endif // TRANSACTION_H
