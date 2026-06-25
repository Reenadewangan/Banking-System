#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <string>
#include <vector>

class Customer {
private:
    std::string customerId;
    std::string name;
    std::string contactInfo;
    std::vector<std::string> accountNumbers;

public:
    Customer();
    Customer(std::string custId, std::string custName, std::string contact);

    std::string getCustomerId() const;
    std::string getName() const;
    std::string getContactInfo() const;
    const std::vector<std::string>& getAccountNumbers() const;

    void addAccount(const std::string& accNum);
    void displayCustomerInfo() const;
};

#endif // CUSTOMER_H
