#include "Transaction.h"
#include <iostream>
#include <iomanip>

using namespace std;

Transaction::Transaction(string txId, string timeStr, string txType, double amt, double postBal, string refAcc)
    : transactionId(txId), timestamp(timeStr), type(txType), amount(amt), postBalance(postBal), referenceAccount(refAcc) {}

string Transaction::getTransactionId() const { return transactionId; }
string Transaction::getTimestamp() const { return timestamp; }
string Transaction::getType() const { return type; }
double Transaction::getAmount() const { return amount; }
double Transaction::getPostBalance() const { return postBalance; }
string Transaction::getReferenceAccount() const { return referenceAccount; }

void Transaction::display() const {
    cout << left << setw(12) << transactionId
         << setw(22) << timestamp
         << setw(15) << type
         << right << setw(12) << fixed << setprecision(2) << amount
         << setw(15) << postBalance;
    if (!referenceAccount.empty()) {
        cout << "  (Ref: " << referenceAccount << ")";
    }
    cout << endl;
}
