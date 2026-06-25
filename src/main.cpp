#include <iostream>
#include <string>
#include <limits>
#include "Bank.h"

using namespace std;

void clearInputStream() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void printHeader(const string& title) {
    cout << "\n==================================================\n";
    cout << "  " << title << "\n";
    cout << "==================================================\n";
}

int main() {
    Bank bank;
    
    // Seed some mock data for ease of demonstration
    string mockCust1 = bank.createCustomer("Alice Smith", "alice@example.com");
    string mockCust2 = bank.createCustomer("Bob Jones", "bob@example.com");
    
    bank.createAccount(mockCust1, "Savings", 1000.0);
    bank.createAccount(mockCust1, "Checking", 500.0);
    bank.createAccount(mockCust2, "Savings", 2500.0);
    
    int choice = 0;
    while (true) {
        cout << "\n";
        cout << "==================================================\n";
        cout << "           PREMIUM BANKING CONSOLE APP            \n";
        cout << "==================================================\n";
        cout << " 1. Create New Customer\n";
        cout << " 2. Open New Account\n";
        cout << " 3. Perform Deposit\n";
        cout << " 4. Perform Withdrawal\n";
        cout << " 5. Perform Fund Transfer\n";
        cout << " 6. View Customer Portfolio\n";
        cout << " 7. View Account Balance & Details\n";
        cout << " 8. View Account Transaction History\n";
        cout << " 9. Exit\n";
        cout << "==================================================\n";
        cout << "Enter your choice (1-9): ";
        
        if (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number.\n";
            clearInputStream();
            continue;
        }
        
        if (choice == 9) {
            cout << "\nThank you for using Premium Banking Console App. Goodbye!\n";
            break;
        }
        
        switch (choice) {
            case 1: {
                printHeader("CREATE NEW CUSTOMER");
                string name, contact;
                cin.ignore(); // clear newline
                cout << "Enter Customer Full Name: ";
                getline(cin, name);
                cout << "Enter Contact Information (Email/Phone): ";
                getline(cin, contact);
                
                if (name.empty() || contact.empty()) {
                    cout << "Error: Name and Contact info cannot be empty.\n";
                } else {
                    string cid = bank.createCustomer(name, contact);
                    cout << "Success! Customer created with ID: " << cid << "\n";
                }
                break;
            }
            case 2: {
                printHeader("OPEN NEW ACCOUNT");
                string cid, type;
                double initialDeposit = 0.0;
                
                cout << "Enter Customer ID (e.g., CUST1001): ";
                cin >> cid;
                
                if (!bank.customerExists(cid)) {
                    cout << "Error: Customer ID does not exist.\n";
                    break;
                }
                
                cout << "Enter Account Type (Savings/Checking): ";
                cin >> type;
                if (type != "Savings" && type != "Checking") {
                    cout << "Error: Invalid account type. Must be 'Savings' or 'Checking'.\n";
                    break;
                }
                
                cout << "Enter Initial Deposit Amount ($): ";
                if (!(cin >> initialDeposit) || initialDeposit < 0) {
                    cout << "Error: Invalid deposit amount.\n";
                    clearInputStream();
                    break;
                }
                
                string accNum = bank.createAccount(cid, type, initialDeposit);
                if (!accNum.empty()) {
                    cout << "Success! Account opened with Number: " << accNum << "\n";
                } else {
                    cout << "Error: Could not open account.\n";
                }
                break;
            }
            case 3: {
                printHeader("DEPOSIT FUNDS");
                string accNum;
                double amount = 0.0;
                
                cout << "Enter Account Number (e.g., ACC50001): ";
                cin >> accNum;
                
                if (!bank.accountExists(accNum)) {
                    cout << "Error: Account number does not exist.\n";
                    break;
                }
                
                cout << "Enter Deposit Amount ($): ";
                if (!(cin >> amount) || amount <= 0) {
                    cout << "Error: Amount must be greater than 0.\n";
                    clearInputStream();
                    break;
                }
                
                if (bank.performDeposit(accNum, amount)) {
                    cout << "Success! Deposit processed successfully.\n";
                } else {
                    cout << "Error: Deposit failed.\n";
                }
                break;
            }
            case 4: {
                printHeader("WITHDRAW FUNDS");
                string accNum;
                double amount = 0.0;
                
                cout << "Enter Account Number (e.g., ACC50001): ";
                cin >> accNum;
                
                if (!bank.accountExists(accNum)) {
                    cout << "Error: Account number does not exist.\n";
                    break;
                }
                
                cout << "Enter Withdrawal Amount ($): ";
                if (!(cin >> amount) || amount <= 0) {
                    cout << "Error: Amount must be greater than 0.\n";
                    clearInputStream();
                    break;
                }
                
                if (bank.performWithdrawal(accNum, amount)) {
                    cout << "Success! Withdrawal processed successfully.\n";
                } else {
                    cout << "Error: Withdrawal failed. Insufficient funds or invalid amount.\n";
                }
                break;
            }
            case 5: {
                printHeader("TRANSFER FUNDS");
                string fromAccNum, toAccNum;
                double amount = 0.0;
                
                cout << "Enter Source Account Number: ";
                cin >> fromAccNum;
                cout << "Enter Destination Account Number: ";
                cin >> toAccNum;
                
                if (!bank.accountExists(fromAccNum)) {
                    cout << "Error: Source account number does not exist.\n";
                    break;
                }
                if (!bank.accountExists(toAccNum)) {
                    cout << "Error: Destination account number does not exist.\n";
                    break;
                }
                
                cout << "Enter Transfer Amount ($): ";
                if (!(cin >> amount) || amount <= 0) {
                    cout << "Error: Amount must be greater than 0.\n";
                    clearInputStream();
                    break;
                }
                
                if (bank.performTransfer(fromAccNum, toAccNum, amount)) {
                    cout << "Success! Transfer of $" << amount << " processed from " 
                              << fromAccNum << " to " << toAccNum << ".\n";
                } else {
                    cout << "Error: Transfer failed. Verify balance and account details.\n";
                }
                break;
            }
            case 6: {
                printHeader("VIEW CUSTOMER PORTFOLIO");
                string cid;
                cout << "Enter Customer ID (e.g., CUST1001): ";
                cin >> cid;
                bank.displayCustomerPortfolio(cid);
                break;
            }
            case 7: {
                printHeader("VIEW ACCOUNT DETAILS");
                string accNum;
                cout << "Enter Account Number (e.g., ACC50001): ";
                cin >> accNum;
                bank.displayAccountDetails(accNum);
                break;
            }
            case 8: {
                printHeader("VIEW TRANSACTION HISTORY");
                string accNum;
                cout << "Enter Account Number (e.g., ACC50001): ";
                cin >> accNum;
                bank.displayRecentTransactions(accNum);
                break;
            }
            default:
                cout << "Invalid choice. Please pick an option between 1 and 9.\n";
                break;
        }
    }
    
    return 0;
}
