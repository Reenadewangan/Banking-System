#include "Customer.h"
#include <iostream>

using namespace std;

Customer::Customer() {}

Customer::Customer(string custId, string custName, string contact)
    : customerId(custId), name(custName), contactInfo(contact) {}

string Customer::getCustomerId() const { return customerId; }
string Customer::getName() const { return name; }
string Customer::getContactInfo() const { return contactInfo; }
const vector<string>& Customer::getAccountNumbers() const { return accountNumbers; }

void Customer::addAccount(const string& accNum) {
    accountNumbers.push_back(accNum);
}

void Customer::displayCustomerInfo() const {
    cout << "Customer ID:  " << customerId << "\n"
         << "Name:         " << name << "\n"
         << "Contact Info: " << contactInfo << "\n"
         << "Total Accounts: " << accountNumbers.size() << "\n";
}
