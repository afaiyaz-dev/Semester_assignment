#include <iostream>
#include <string>
#include <vector>

using namespace std;

class person {
protected:

	int personId;
	string fullName;
	string cnic;
	string phone;

public:

	person(int id, string name, string cnic, string phone) {
		personId = id;
		fullName = name;
		this->cnic = cnic;
		this->phone = phone;
	}

	virtual ~person() {}

	int getpersonId() const {
		return personId;
	}

	string getFullName() const {
		return fullName;
	}

	string getCnic() const {
		return cnic;
	}

	string getPhone() const {
		return phone;
	}

	void setPhone(string newPhone) {
		this->phone = newPhone;
	}

	virtual void displayProfile() const = 0;
	virtual string getRole() const = 0;
};

class customer : public person {
private:

	int customerId;
	int pin;
	vector <int> ownedAccountNumbers;

public:

	customer(int PId, string name, string cnic, string phone, int custId, int pin)
		:person(PId, name, cnic, phone) {
		customerId = custId;
		this->pin = pin;
	}

	~customer() override {};

	int getCustomerId() const {
		return customerId;
	}

	bool verifyPin(int inputPin) const {
		if (pin == inputPin) {
			return true;
		}
		else {
			return false;
		}
	}

	bool changePin(int oldPin, int newPin) {
		if (oldPin == pin) {
			pin = newPin;
			return true;
		}
		else {
			return false;
		}
	}

	void addAccountNumber(int accNum) {
		ownedAccountNumbers.push_back(accNum);
	}

	const vector <int>& getAccountNumber() const {
		return ownedAccountNumbers;
	}

	void displayProfile() const override {
		cout << "Person ID : " << personId << endl;
		cout << "Customer name : " << fullName << endl;
		cout << "Customer Cnic : " << cnic << endl;
		cout << "Customer phone: " << phone << endl;
		cout << "Customer ID : " << customerId << endl;
		cout << "Customer pin : " << pin << endl;
		for (int num : ownedAccountNumbers) {
			cout << "Customer Owned Account Numbers: " << num << "\n";
		}
	}

	string getRole() const override {
		return "Customer";
	}
};

class employee : public person {
protected:

	int employeeId;
	string designation;
	double salary;
	int staffPin;

public:

	employee(int PId, string name, string cnic, string phone, int empId, string desig, double sal, int pin)
		: person(PId, name, cnic, phone) {
		employeeId = empId;
		designation = desig;
		this->salary = sal;
		staffPin = pin;
	}

	~employee() override {};

	int getEmployeeId() const {
		return employeeId;
	}

	string getDesignation() {
		return designation;
	}

	double getSalary() {
		return salary;
	}

	bool verifyStaffPin(int inputPin) const {
		if (staffPin == inputPin) {
			return true;
		}
		else {
			return false;
		}
	}

	void displayProfile() const override {
		cout << "person Id : " << personId << endl;
		cout << "Employee full name : " << fullName << endl;
		cout << "Employee cnic : " << cnic << endl;
		cout << "Employee phone no : " << phone << endl;
		cout << "Employee Id : " << employeeId << endl;
		cout << "Employee Designation : " << designation << endl;
		cout << "Employee salary : " << salary << endl;
		cout << "Employee Pin : " << staffPin << endl;
	}

	string getRole() const override {
		return "Employee";
	}

};

class admin : public employee {
private:
	int adminLevel;
	string securityCode;

public:
	admin(int PId, string name, string cnic, string phone, int empId, string desig, double sal, int pin, int level, string code)
		:employee(PId, name, cnic, phone, empId, desig, sal, pin) {
		adminLevel = level;
		securityCode = code;
	}

	~admin() override {};

	int getAdminLevel() const {
		return adminLevel;
	}

	bool verifySecurityCode(string code) const {
		if (securityCode == code) {
			return true;
		}
		else {
			return false;
		}
	}

	void displayProfile() const {
		cout << "person Id : " << personId << endl;
		cout << "Admin full name : " << fullName << endl;
		cout << "Admin cnic : " << cnic << endl;
		cout << "Admin phone no : " << phone << endl;
		cout << "Admin Id : " << employeeId << endl;
		cout << "Admin Designation : " << designation << endl;
		cout << "Admin Salary : " << salary << endl;
		cout << "Admin Pin : " << staffPin << endl;
		cout << "Admin Level : " << adminLevel << endl;
		cout << "Admin Security Code : " << securityCode << endl;
	}

	string getRole() const override {
		return "Admin";
	}
};

class transaction {
private:

	int transactionId;
	string type;
	double amount;
	double postBalance;
	string note;
	int nextTransactionId;

public:

	transaction(string type, double amount, double postBalance, string note) {
		this->transactionId = nextTransactionId++;
		this->type = type;
		this->amount = amount;
		this->postBalance = postBalance;
		this->note = note;
	}

	~transaction() {}

	int getTransactionId() const {
		return transactionId;
	}

	string getType() const {
		return type;
	}

	double getAmount() const {
		return amount;
	}

	void displayTransaction() const {
		cout << "Transaction ID : " << transactionId << endl;
		cout << "Transaction Type : " << type << endl;
		cout << "Amount : " << amount << endl;
		cout << "New Balance : " << postBalance << endl;
		cout << "Note : " << note << endl;
	}
};

class bankAccount {
protected:

	int accountNumber;
	int customerId;
	double balance;
	bool isActive;
	vector <transaction> transactions;

	void addTransaction(string type, double amount, string note) {
		transactions.push_back(transaction(type, amount, balance, note));
	}

private:

	static int nextAccountNumber;
	static int totalActiveAccounts;

public:
	bankAccount(int custId, double initialDeposit) {
		accountNumber = nextAccountNumber++;
		customerId = custId;
		balance = initialDeposit;
		isActive = true;
		totalActiveAccounts++;

		if (balance > 0) {
			addTransaction("Deposit", balance, "Initial Operning Deposit");
		}
	}

	virtual ~bankAccount() {
		if (isActive) {
			totalActiveAccounts--;
		}
	}

	bool deposit(double amount) {
		return deposit(amount, "Cash Deposit");
	}

	bool deposit(double amount, string referenceNote) {
		if (!isActive || amount <= 0) {
			return false;
		}
		balance += amount;
		addTransaction("Deposit", amount, referenceNote);
		return true;
	}

	int getAccountNumber() const {
		return accountNumber;
	}

	int getCustomerId() const {
		return customerId;
	}

	double getBalance() const {
		return balance;
	}

	bool getIsActive() const {
		return isActive;
	}

	void setActiveStatus(bool status) {
		if (isActive != status) {
			isActive = status;
			if (isActive) {
				totalActiveAccounts++;
			}
			else {
				totalActiveAccounts--;
			}
		}
	}

	virtual bool withdraw(double amount) = 0;
	virtual void applyMontlyUpdate() = 0;
	virtual string getAccountType() = 0;

	virtual void displayAccountDetails() const {
		cout << "Account Number : " << accountNumber << endl;
		cout << "Account Type : " << getAccountType << endl;
		cout << "Owner Customer Id : " << customerId << endl;
		cout << "Status : " << isActive << endl;
		cout << "Balance : " << balance << endl;
	}

	static int getTotalActiveAccounts() {
		return totalActiveAccounts;
	}

};

int bankAccount::nextAccountNumber = 1001;
int bankAccount::totalActiveAccounts = 0;

int main() {
	customer c1(101, "abdullah", "42201", "0341", 1, 1234);
	c1.displayProfile();
	cout << c1.getPhone();
}