#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

// Fixed arrays for standard HBL options
const string STATUS_TYPES[2] = {"Active", "Inactive"};
const string CURRENT_FEATURES[3] = {
    "Zero Minimum Balance Requirement",
    "Free First Checkbook (25 Leaves)",
    "Overdraft Facility up to PKR 5,000"
};

// ==========================================
//     CLASS 1: PERSON (ABSTRACT BASE)
// ==========================================
class Person {
protected:
    int personId;
    string fullName;
    string cnic;
    string phone;
    string username;
    string password;

public:
    Person(int id, string name, string cnic, string phone, string user, string pass) {
        this->personId = id;
        this->fullName = name;
        this->cnic = cnic;
        this->phone = phone;
        this->username = user;
        this->password = pass;
    }

    virtual ~Person() {}

    // Standard Getters & Setters
    int getPersonId() const { return personId; }
    string getFullName() const { return fullName; }
    string getCnic() const { return cnic; }
    string getPhone() const { return phone; }
    string getUsername() const { return username; }
    void setPhone(string newPhone) { phone = newPhone; }

    // Portal Login & Password Management
    bool verifyLogin(string inputUser, string inputPass) const {
        return (username == inputUser && password == inputPass);
    }

    bool changePassword(string oldPass, string newPass) {
        if (password == oldPass) {
            password = newPass;
            return true;
        }
        return false;
    }

    // Pure Virtual Methods
    virtual void displayProfile() const = 0;
    virtual string getRole() const = 0;
    virtual void summary() const = 0;
};

// ==========================================
//     CLASS 2: CUSTOMER (INHERITS PERSON)
// ==========================================
class Customer : public Person {
private:
    int customerId;
    int accountNumber; // -1 means no account opened yet

public:
    Customer(int pid, string name, string cnic, string phone, string user, string pass, int custId)
        : Person(pid, name, cnic, phone, user, pass) {
        this->customerId = custId;
        this->accountNumber = -1;
    }

    ~Customer() override {}

    int getCustomerId() const { return customerId; }

    void setAccountNumber(int accNum) {
        accountNumber = accNum;
    }

    int getAccountNumber() const {
        return accountNumber;
    }

    bool hasAccount() const {
        return accountNumber != -1;
    }

    void summary() const override{
        cout << "Full Name      : " << fullName << "\n";
        cout << "Username       : " << username << "\n";
    }

    void displayProfile() const override {
        cout << "\n--- HBL Customer Profile ---\n";
        cout << "Role           : " << getRole() << "\n";
        cout << "Person ID      : " << personId << "\n";
        cout << "Customer ID    : " << customerId << "\n";
        cout << "Full Name      : " << fullName << "\n";
        cout << "Username       : " << username << "\n";
        cout << "CNIC           : " << cnic << "\n";
        cout << "Phone          : " << phone << "\n";
        cout << "Account Number : " << (hasAccount() ? to_string(accountNumber) : "None") << "\n";
    }

    string getRole() const override {
        return "Customer";
    }
};

// ==========================================
//     CLASS 3: EMPLOYEE (INHERITS PERSON)
// ==========================================
class Employee : public Person {
protected:
    int employeeId;
    string designation;
    double salary;

public:
    Employee(int pid, string name, string cnic, string phone, string user, string pass,
             int empId, string desig, double sal)
        : Person(pid, name, cnic, phone, user, pass) {
        this->employeeId = empId;
        this->designation = desig;
        this->salary = sal;
    }

    ~Employee() override {}

    int getEmployeeId() const { return employeeId; }
    string getDesignation() const { return designation; }
    double getSalary() const { return salary; }

    void summary() const override {
        cout << "Full Name   : " << fullName << "\n";
        cout << "Username    : " << username << "\n";
        cout << "Designation : " << designation << "\n";
    }

    void displayProfile() const override {
        cout << "\n--- HBL Employee Profile ---\n";
        cout << "Role        : " << getRole() << "\n";
        cout << "Person ID   : " << personId << "\n";
        cout << "Employee ID : " << employeeId << "\n";
        cout << "Full Name   : " << fullName << "\n";
        cout << "Username    : " << username << "\n";
        cout << "Designation : " << designation << "\n";
        cout << "CNIC        : " << cnic << "\n";
        cout << "Phone       : " << phone << "\n";
        cout << "Salary      : PKR " << fixed << setprecision(2) << salary << "\n";
    }

    string getRole() const override {
        return "Employee";
    }
};

// ==========================================
//     CLASS 4: BANK ACCOUNT (BASE CLASS)
// ==========================================
class BankAccount {
protected:
    int accountNumber;
    int ownerCustomerId;
    string holderName;
    string accountType;
    double balance;
    bool isActive;

public:
    BankAccount(int accNum, int custId, string name, string type, double initialBalance) {
        accountNumber = accNum;
        ownerCustomerId = custId;
        holderName = name;
        accountType = type;
        balance = initialBalance;
        isActive = true;
    }

    virtual ~BankAccount() {}

    int getAccountNumber() const { return accountNumber; }
    int getOwnerCustomerId() const { return ownerCustomerId; }
    string getHolderName() const { return holderName; }
    string getAccountType() const { return accountType; }
    double getBalance() const { return balance; }
    bool getStatus() const { return isActive; }

    void setStatus(bool status) {
        isActive = status;
    }

    bool deposit(double amount) {
        if (!isActive) {
            cout << "Transaction Blocked: Account is INACTIVE.\n";
            return false;
        }
        if (amount <= 0) {
            cout << "Invalid deposit amount.\n";
            return false;
        }
        balance += amount;
        return true;
    }

    virtual bool withdraw(double amount) = 0;

    void displaySummary() const {
        cout << "\n--- HBL Account Details ---\n";
        cout << "Account Number : " << accountNumber << "\n";
        cout << "Customer ID    : " << ownerCustomerId << "\n";
        cout << "Holder Name    : " << holderName << "\n";
        cout << "Account Type   : " << accountType << "\n";
        cout << "Status         : " << (isActive ? STATUS_TYPES[0] : STATUS_TYPES[1]) << "\n";
        cout << "Balance        : PKR " << fixed << setprecision(2) << balance << "\n";
    }
};

// ==========================================
//  CLASS 5: CURRENT ACCOUNT (INHERITS ACCOUNT)
// ==========================================
class CurrentAccount : public BankAccount {
private:
    const double OVERDRAFT_LIMIT = -5000.0;

public:
    CurrentAccount(int accNum, int custId, string name, double initialBalance)
        : BankAccount(accNum, custId, name, "Current", initialBalance) {}

    bool withdraw(double amount) override {
        if (!isActive) {
            cout << "Transaction Blocked: Account is INACTIVE.\n";
            return false;
        }
        if (amount <= 0) {
            cout << "Invalid withdrawal amount.\n";
            return false;
        }
        if (balance - amount < OVERDRAFT_LIMIT) {
            cout << "Failed: Exceeds HBL Current PKR 5,000 overdraft limit.\n";
            return false;
        }
        balance -= amount;
        return true;
    }

    static void showFeatures() {
        cout << "Included HBL Current Account Features:\n";
        for (int i = 0; i < 3; i++) {
            cout << " - " << CURRENT_FEATURES[i] << "\n";
        }
    }
};

// ==========================================
//   CLASS 6: ADMIN / BANK MANAGER (INHERITS EMPLOYEE)
// ==========================================
class Admin : public Employee {
private:
    int adminLevel;
    vector<Customer> customers;
    vector<Employee> employees;
    vector<CurrentAccount> currentAccounts;

    int nextPersonId = 2; // 1 is reserved for Admin
    int nextCustomerId = 101;
    int nextEmployeeId = 502;
    int nextAccountNumber = 1001;

    int findCustomerIndex(int custId) const {
        for (int i = 0; i < customers.size(); i++) {
            if (customers[i].getCustomerId() == custId) return i;
        }
        return -1;
    }

    int findCurrentIndex(int accNum) const {
        for (int i = 0; i < currentAccounts.size(); i++) {
            if (currentAccounts[i].getAccountNumber() == accNum) return i;
        }
        return -1;
    }

    bool isUsernameTaken(string user) const {
        if (username == user) return true; // Check Admin's own username
        for (int i = 0; i < customers.size(); i++) {
            if (customers[i].getUsername() == user) return true;
        }
        for (int i = 0; i < employees.size(); i++) {
            if (employees[i].getUsername() == user) return true;
        }
        return false;
    }

public:
    Admin(int pid = 1, string name = "System Admin", string cnic = "42101-0000000-0",
          string phone = "0300-0000000", string user = "admin", string pass = "admin123",
          int empId = 501, string desig = "Branch Manager", double sal = 150000.0, int level = 1)
        : Employee(pid, name, cnic, phone, user, pass, empId, desig, sal) {
        this->adminLevel = level;
    }

    void summary() const override {
        cout << " admin : " << fullName << endl;
        cout << " admin username: " << username << endl;
        cout << " admin employeeId: " << employeeId << endl;
        cout << " admin designation: " << designation << endl;
    }

    void getinfo(){
        cout << " admin : " << fullName << endl;
        cout << " admin cnic : " << cnic << endl;
        cout << " admin phone: " << phone << endl;
        cout << " admin username: " << username << endl;
        cout << " admin password: " << password << endl;
        cout << " admin employeeId: " << employeeId << endl;
        cout << " admin designation: " << designation << endl;
        cout << " admin salary: " << salary << endl;
    }

    ~Admin() override {}

    int getAdminLevel() const { return adminLevel; }

    string getRole() const override {
        return "Admin";
    }

    // Authenticate customer 
    int loginCustomer(string inputUser, string inputPass) const {
        for (int i = 0; i < customers.size(); i++) {
            if (customers[i].verifyLogin(inputUser, inputPass)) {
                return i;
            }
        }
        return -1;
    }

    //authenticate employee
    int loginEmployee(string username, string password) const {
        for (int i = 0; i < employees.size(); i++) {
            if (employees[i].verifyLogin(username, password)) {
                return i;
            }
        }
        return -1;
    }

    Employee& getEmployee(int index) {
        return employees[index];
    }

    Customer& getCustomer(int index) {
        return customers[index];
    }

    // Register a new Customer with username and password
    int registerCustomer(string name, string cnic, string phone, string user, string pass) {
        if (isUsernameTaken(user)) {
            cout << "Username '" << user << "' is already taken! Choose another.\n";
            return -1;
        }
        int custId = nextCustomerId++;
        Customer newCust(nextPersonId++, name, cnic, phone, user, pass, custId);
        customers.push_back(newCust);
        return custId;
    }

    // Open a Current Account for an existing Customer (1 account per customer)
    int openAccount(int custId, double initialDeposit) {
        int cIdx = findCustomerIndex(custId);
        if (cIdx == -1) {
            cout << "Customer ID not found!\n";
            return -1;
        }

        if (customers[cIdx].hasAccount()) {
            cout << "Customer already owns an account (Acc No: " << customers[cIdx].getAccountNumber() << ").\n";
            return -1;
        }

        if (initialDeposit < 0.0) {
            cout << "Initial deposit cannot be negative.\n";
            return -1;
        }

        int accNum = nextAccountNumber++;
        string holder = customers[cIdx].getFullName();

        currentAccounts.push_back(CurrentAccount(accNum, custId, holder, initialDeposit));
        customers[cIdx].setAccountNumber(accNum);
        return accNum;
    }

    // Get Customer's Account Number after login
    int getCustomerAccountNumber(int custId) const {
        int cIdx = findCustomerIndex(custId);
        if (cIdx != -1) {
            return customers[cIdx].getAccountNumber();
        }
        return -1;
    }

    // Deposit into a Current Account
    void deposit(int accNum, double amount) {
        int cIdx = findCurrentIndex(accNum);
        if (cIdx != -1) {
            if (currentAccounts[cIdx].deposit(amount)) {
                cout << "Deposit successful! New Balance: PKR " << currentAccounts[cIdx].getBalance() << "\n";
            }
            return;
        }
        cout << "Account not found!\n";
    }

    // Withdraw from a Current Account
    void withdraw(int accNum, double amount) {
        int cIdx = findCurrentIndex(accNum);
        if (cIdx != -1) {
            if (currentAccounts[cIdx].withdraw(amount)) {
                cout << "Withdrawal successful! Remaining Balance: PKR " << currentAccounts[cIdx].getBalance() << "\n";
            }
            return;
        }
        cout << "Account not found!\n";
    }

    // Check balance & details
    void checkBalance(int accNum) const {
        int cIdx = findCurrentIndex(accNum);
        if (cIdx != -1) {
            currentAccounts[cIdx].displaySummary();
            return;
        }
        cout << "Account not found!\n";
    }

    // Check active/inactive status
    void checkAccountStatus(int accNum) const {
        int cIdx = findCurrentIndex(accNum);
        if (cIdx != -1) {
            cout << "Account " << accNum << " is " << (currentAccounts[cIdx].getStatus() ? "ACTIVE" : "INACTIVE") << "\n";
            return;
        }
        cout << "Account not found!\n";
    }

    // Update account status (Active / Inactive)
    void updateAccountStatus(int accNum, bool activeStatus) {
        int cIdx = findCurrentIndex(accNum);
        if (cIdx != -1) {
            currentAccounts[cIdx].setStatus(activeStatus);
            cout << "Current Account " << accNum << " updated to " << (activeStatus ? "ACTIVE" : "INACTIVE") << ".\n";
            return;
        }
        cout << "Account not found!\n";
    }
};

int main (){

	//int pid, string name, string cnic, string phone, string user, string pass,
             //int empId, string desig, double sal
	Employee E1(2, "rehman", "5201", "0370", "final", "test012", 101, "employee", 50000);
	Customer c1(1, "abdullah", "42021", "0341", "testing", "test123", 101);
    Admin a1;
	string username;
    string password;

    while (true) {
        cout << "Welcome to HBL" << endl;
        cout << "Enter your username: ";
        cin >> username;
        cout << "Enter your password: ";
        cin >> password;

        int empIndex = a1.loginEmployee(username, password);
        int custIndex = a1.loginCustomer(username, password);
        
        if (a1.verifyLogin(username, password)) {
            int aChoice;
            while (true) {
                cout << "Welcome to admin portal" << endl;
                cout << "1. check your info" << endl;
                cout << "0. main menu " << endl;
                cin >> aChoice;

                if (aChoice == 0) {
                    break;
                }
            }
        }

        else if(empIndex != -1) {
            int eChoice;
            while (true) {
                cout << "Welcome to Employee portal" << endl;
                cout << "1. check your info" << endl;
                cout << "0. main menu " << endl;
                cin >> eChoice;

                if (eChoice == 0) {
                    break;
                }
            }
        }

        else if (custIndex != -1) {
            int cChoice;
            while (true) {
                cout << "Welcome to Employee portal" << endl;
                cout << "1. check your info" << endl;
                cout << "0. main menu " << endl;
                cin >> cChoice;

                if (cChoice == 0) {
                    break;
                }
            }
        }

    }

    return 0;
}