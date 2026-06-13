#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>

using namespace std;

// ==========================================
// 1. ACCOUNT CLASS (Object-Oriented Design)
// ==========================================
class Account {
private:
    int accountNum;
    char name[50];
    char type;
    double balance;

public:
    // Create new account records
    void createAccount() {
        cout << "\nEnter Account Number: ";
        cin >> accountNum;
        cout << "Enter Account Holder Name: ";
        cin.ignore();
        cin.getline(name, 50);
        cout << "Enter Account Type (S for Savings / C for Current): ";
        cin >> type;
        type = toupper(type);
        cout << "Enter Initial Deposit Amount: ";
        cin >> balance;
        cout << "\n? Account Created Successfully!";
    }

    // Display account details
    void showAccount() const {
        cout << "\n-----------------------------------";
        cout << "\nAccount Number : " << accountNum;
        cout << "\nHolder Name    : " << name;
        cout << "\nAccount Type   : " << type;
        cout << "\nCurrent Balance: $" << fixed << setprecision(2) << balance;
        cout << "\n-----------------------------------";
    }

    // Modify existing record values
    void modify() {
        cout << "\nModify Account Holder Name: ";
        cin.ignore();
        cin.getline(name, 50);
        cout << "Modify Account Type (S/C): ";
        cin >> type;
        type = toupper(type);
    }

    // Core Banking Operations
    void deposit(double amount) {
        balance += amount;
    }

    void withdraw(double amount) {
        balance -= amount;
    }

    // Getters for File Handling Searches
    int getAccountNum() const { return accountNum; }
    double getBalance() const { return balance; }
};

// ==========================================
// 2. FILE HANDLING FUNCTIONS (Persistence)
// ==========================================

// Write a new record to the file
void writeAccount() {
    Account ac;
    ofstream outFile;
    outFile.open("bank_database.dat", ios::binary | ios::app);
    
    ac.createAccount();
    outFile.write(reinterpret_cast<char*>(&ac), sizeof(Account));
    outFile.close();
}

// Read and display a specific record
void displayDetails(int num) {
    Account ac;
    ifstream inFile;
    bool isFound = false;
    
    inFile.open("bank_database.dat", ios::binary);
    if (!inFile) {
        cout << "\n[Error] File could not be opened! Ensure database exists.\n";
        return;
    }
    
    while (inFile.read(reinterpret_cast<char*>(&ac), sizeof(Account))) {
        if (ac.getAccountNum() == num) {
            ac.showAccount();
            isFound = true;
            break;
        }
    }
    inFile.close();
    
    if (!isFound) {
        cout << "\n? Account number " << num << " does not exist.";
    }
}

// Update balance for Deposits and Withdrawals
void updateBalance(int num, int actionType) {
    Account ac;
    fstream file;
    bool isFound = false;
    double amount;
    
    file.open("bank_database.dat", ios::binary | ios::in | ios::out);
    if (!file) {
        cout << "\n[Error] File could not be opened!\n";
        return;
    }
    
    while (file.read(reinterpret_cast<char*>(&ac), sizeof(Account)) && !isFound) {
        if (ac.getAccountNum() == num) {
            ac.showAccount();
            
            if (actionType == 1) { // Deposit
                cout << "\n?? Enter the amount you want to Deposit: ";
                cin >> amount;
                ac.deposit(amount);
                cout << "\n? Deposit successful!";
            } 
            else if (actionType == 2) { // Withdrawal
                cout << "\n?? Enter the amount you want to Withdraw: ";
                cin >> amount;
                
                // Strict validation check to ensure persistent account health
                if (amount > ac.getBalance()) {
                    cout << "\n? Transaction Declined: Insufficient balance!";
                } else {
                    ac.withdraw(amount);
                    cout << "\n? Withdrawal successful!";
                }
            }
            
            // Move file pointer backwards to overwrite the updated record
            int pos = (-1) * static_cast<int>(sizeof(ac));
            file.seekp(pos, ios::cur);
            file.write(reinterpret_cast<char*>(&ac), sizeof(Account));
            isFound = true;
        }
    }
    file.close();
    
    if (!isFound) {
        cout << "\n? Record Not Found.";
    }
}

// Delete an account record securely
void deleteAccount(int num) {
    Account ac;
    ifstream inFile;
    ofstream outFile;
    bool isFound = false;
    
    inFile.open("bank_database.dat", ios::binary);
    if (!inFile) {
        cout << "\n[Error] File could not be opened!\n";
        return;
    }
    
    outFile.open("temp_database.dat", ios::binary);
    
    while (inFile.read(reinterpret_cast<char*>(&ac), sizeof(Account))) {
        if (ac.getAccountNum() != num) {
            outFile.write(reinterpret_cast<char*>(&ac), sizeof(Account));
        } else {
            isFound = true;
        }
    }
    
    inFile.close();
    outFile.close();
    
    // Replace old file database with the clean temporary one
    remove("bank_database.dat");
    rename("temp_database.dat", "bank_database.dat");
    
    if (isFound) {
        cout << "\n??? Account closed and erased securely.";
    } else {
        cout << "\n? Record Not Found.";
    }
}

// ==========================================
// 3. USER INTERFACE & MAIN SYSTEM MENU
// ==========================================
int main() {
    int choice;
    int num;
    
    do {
        cout << "\n\n===================================";
        cout << "\n    BANK MANAGEMENT APPLICATION    ";
        cout << "\n===================================";
        cout << "\n[1] Create New Account";
        cout << "\n[2] Deposit Funds";
        cout << "\n[3] Withdraw Funds";
        cout << "\n[4] Balance Inquiry";
        cout << "\n[5] Close / Delete Account";
        cout << "\n[6] Exit Application";
        cout << "\n===================================";
        cout << "\nSelect Option (1-6): ";
        cin >> choice;
        
        switch(choice) {
            case 1:
                writeAccount();
                break;
            case 2:
                cout << "\nEnter Account Number: ";
                cin >> num;
                updateBalance(num, 1);
                break;
            case 3:
                cout << "\nEnter Account Number: ";
                cin >> num;
                updateBalance(num, 2);
                break;
            case 4:
                cout << "\nEnter Account Number: ";
                cin >> num;
                displayDetails(num);
                break;
            case 5:
                cout << "\nEnter Account Number: ";
                cin >> num;
                deleteAccount(num);
                break;
            case 6:
                cout << "\nThank you for using the Banking Application. Goodbye!\n";
                break;
            default:
                cout << "\n?? Invalid Choice! Please enter numbers from 1 to 6.";
        }
    } while (choice != 6);
    
    return 0;
}

