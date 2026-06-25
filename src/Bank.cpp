#include "Bank.h"
#include <iostream>
#include <iomanip>
#include <chrono>
#include <ctime>

using namespace std;

Bank::Bank() : nextCustomerId(1001), nextAccountNumber(50001), nextTransactionId(90001) {}

string Bank::generateCustomerId() {
    return "CUST" + to_string(nextCustomerId++);
}

string Bank::generateAccountNumber() {
    return "ACC" + to_string(nextAccountNumber++);
}

string Bank::generateTransactionId() {
    return "TX" + to_string(nextTransactionId++);
}

string Bank::getCurrentTimestamp() const {
    auto now = chrono::system_clock::now();
    time_t now_time = chrono::system_clock::to_time_t(now);
    tm* timeinfo = localtime(&now_time);
    char buffer[24];
    if (timeinfo) {
        strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", timeinfo);
        return string(buffer);
    }
    return "N/A";
}

string Bank::createCustomer(const string& name, const string& contactInfo) {
    string cid = generateCustomerId();
    Customer customer(cid, name, contactInfo);
    customers[cid] = customer;
    return cid;
}

string Bank::createAccount(const string& customerId, const string& accountType, double initialDeposit) {
    if (!customerExists(customerId)) {
        return "";
    }
    
    string accNum = generateAccountNumber();
    Account account(accNum, customerId, accountType, initialDeposit);
    
    if (initialDeposit > 0) {
        string txId = generateTransactionId();
        string timeStr = getCurrentTimestamp();
        Transaction tx(txId, timeStr, "Deposit", initialDeposit, initialDeposit, "Initial Deposit");
        account.addTransaction(tx);
    }
    
    accounts[accNum] = account;
    customers[customerId].addAccount(accNum);
    return accNum;
}

bool Bank::performDeposit(const string& accountNumber, double amount) {
    if (!accountExists(accountNumber) || amount <= 0) {
        return false;
    }
    
    Account& acc = accounts[accountNumber];
    if (acc.deposit(amount)) {
        string txId = generateTransactionId();
        string timeStr = getCurrentTimestamp();
        Transaction tx(txId, timeStr, "Deposit", amount, acc.getBalance());
        acc.addTransaction(tx);
        return true;
    }
    return false;
}

bool Bank::performWithdrawal(const string& accountNumber, double amount) {
    if (!accountExists(accountNumber) || amount <= 0) {
        return false;
    }
    
    Account& acc = accounts[accountNumber];
    if (acc.withdraw(amount)) {
        string txId = generateTransactionId();
        string timeStr = getCurrentTimestamp();
        Transaction tx(txId, timeStr, "Withdrawal", amount, acc.getBalance());
        acc.addTransaction(tx);
        return true;
    }
    return false;
}

bool Bank::performTransfer(const string& fromAccountNumber, const string& toAccountNumber, double amount) {
    if (fromAccountNumber == toAccountNumber) {
        return false;
    }
    if (!accountExists(fromAccountNumber) || !accountExists(toAccountNumber) || amount <= 0) {
        return false;
    }
    
    Account& fromAcc = accounts[fromAccountNumber];
    Account& toAcc = accounts[toAccountNumber];
    
    if (fromAcc.getBalance() < amount) {
        return false;
    }
    
    if (fromAcc.withdraw(amount)) {
        toAcc.deposit(amount);
        
        string timeStr = getCurrentTimestamp();
        
        // Record outbound transfer
        string txIdOut = generateTransactionId();
        Transaction txOut(txIdOut, timeStr, "Transfer Out", amount, fromAcc.getBalance(), toAccountNumber);
        fromAcc.addTransaction(txOut);
        
        // Record inbound transfer
        string txIdIn = generateTransactionId();
        Transaction txIn(txIdIn, timeStr, "Transfer In", amount, toAcc.getBalance(), fromAccountNumber);
        toAcc.addTransaction(txIn);
        
        return true;
    }
    return false;
}

void Bank::displayCustomerPortfolio(const string& customerId) const {
    auto custIt = customers.find(customerId);
    if (custIt == customers.end()) {
        cout << "Error: Customer ID " << customerId << " not found.\n";
        return;
    }
    
    const Customer& cust = custIt->second;
    cout << "\n==================================================\n";
    cout << "                CUSTOMER PORTFOLIO                \n";
    cout << "==================================================\n";
    cust.displayCustomerInfo();
    cout << "--------------------------------------------------\n";
    cout << "List of Accounts:\n";
    const auto& accNums = cust.getAccountNumbers();
    if (accNums.empty()) {
        cout << "  No accounts linked to this customer.\n";
    } else {
        cout << left << setw(15) << "Account No."
             << setw(15) << "Type"
             << right << setw(15) << "Balance ($)" << "\n";
        cout << "  ------------------------------------------------\n";
        for (const auto& accNum : accNums) {
            auto accIt = accounts.find(accNum);
            if (accIt != accounts.end()) {
                const Account& acc = accIt->second;
                cout << "  " << left << setw(15) << acc.getAccountNumber()
                     << setw(15) << acc.getAccountType()
                     << right << setw(13) << fixed << setprecision(2) << acc.getBalance() << "\n";
            }
        }
    }
    cout << "==================================================\n\n";
}

void Bank::displayAccountDetails(const string& accountNumber) const {
    auto accIt = accounts.find(accountNumber);
    if (accIt == accounts.end()) {
        cout << "Error: Account number " << accountNumber << " not found.\n";
        return;
    }
    cout << "\n--------------------------------------------------\n";
    cout << "                 ACCOUNT DETAILS                  \n";
    cout << "--------------------------------------------------\n";
    accIt->second.displayAccountDetails();
    cout << "--------------------------------------------------\n\n";
}

void Bank::displayRecentTransactions(const string& accountNumber) const {
    auto accIt = accounts.find(accountNumber);
    if (accIt == accounts.end()) {
        cout << "Error: Account number " << accountNumber << " not found.\n";
        return;
    }
    accIt->second.displayTransactionHistory();
}

bool Bank::customerExists(const string& customerId) const {
    return customers.find(customerId) != customers.end();
}

bool Bank::accountExists(const string& accountNumber) const {
    return accounts.find(accountNumber) != accounts.end();
}
