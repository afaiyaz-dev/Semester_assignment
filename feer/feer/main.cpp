#include <iostream>
#include <string>
#include <limits>
using namespace std;

class account {
protected:
	string accno;
	double balance = 0;
	string atm_pin;
	bool is_active = false;

public:
	account() {}

	account(string accno, double balance, string atm_pin) {
		this->accno = accno;
		this->balance = balance;
		this->atm_pin = atm_pin;
		this->is_active = true;
	}


};

class current : public account {
public:
	double overdraft_balance = 0;
	string type = "current";

	current() {}

	current(string accno, double balance, string atm_pin, double overdraft_balance)
		: account(accno, balance, atm_pin) {
		this->overdraft_balance = overdraft_balance;
	}

	void displayC() {
		cout << "Account no : " << accno << endl;
		cout << "Balance : " << balance << endl;
		cout << "ATM pin : " << atm_pin << endl;
		cout << "Overdraft balance limit : " << overdraft_balance << endl;
		cout << "Status : " << (is_active ? "Active" : "Inactive") << endl;
	}

	double display_CUbalance(){
		return balance;
	}


};

class saving : public account {
public:
	double min_balance = 1000;
	double interest_rate = 0.05;
	string type = "saving";

	saving() {}

	saving(string accno, double balance, string atm_pin, double min_balance, double interest_rate)
		: account(accno, balance, atm_pin) {
		this->min_balance = min_balance;
		this->interest_rate = interest_rate;
	}

	void displayS() {
		cout << "Account no : " << accno << endl;
		cout << "Initial Balance : " << balance << endl;
		cout << "ATM pin : " << atm_pin << endl;
		cout << "Minimum balance limit : " << min_balance << endl;
		cout << "Interest rate : " << interest_rate << endl;
	}

	double display_SAbalance() {
		return balance;
	}
};

class person {
protected:
	string name;
	string cnic;
	int age = 0;
	string DOB;
	string phone_no;

public:
	person() {}

	person(string name, string cnic, int age, string DOB, string phone_no) {
		this->name = name;
		this->cnic = cnic;
		this->age = age;
		this->DOB = DOB;
		this->phone_no = phone_no;
	}
};

class employee : public person {
private:
	string emp_id;
	double salary = 0;
	string position;
	string linked_accno;

public:
	employee() {}

	employee(string name, string cnic, int age, string DOB, string phone_no,
		string emp_id, double salary, string position, string linked_accno)
		: person(name, cnic, age, DOB, phone_no) {
		this->emp_id = emp_id;
		this->salary = salary;
		this->position = position;
		this->linked_accno = linked_accno;
	}

	void displayE() {
		cout << "Name : " << name << endl;
		cout << "CNIC : " << cnic << endl;
		cout << "Age : " << age << endl;
		cout << "DOB : " << DOB << endl;
		cout << "Phone no : " << phone_no << endl;
		cout << "Emp ID : " << emp_id << endl;
		cout << "Salary : " << salary << endl;
		cout << "Position : " << position << endl;
	}

	string display_Ename(){
		return name;
	}

	string display_Eaccno() {
		return linked_accno;
	}

	string display_Ecnic() {
		return cnic;
	}
};

class customer : public person {
private:
	string linked_accno;

public:
	customer() {}

	customer(string name, string cnic, int age, string DOB, string phone_no, string linked_accno)
		: person(name, cnic, age, DOB, phone_no) {
		this->linked_accno = linked_accno;
	}

	void displayC() {
		cout << "Name : " << name << endl;
		cout << "CNIC : " << cnic << endl;
		cout << "Age : " << age << endl;
		cout << "DOB : " << DOB << endl;
		cout << "Phone no : " << phone_no << endl;
	}

	string display_Cname() {
		return name;
	}

	string display_Caccno() {
		return linked_accno;
	}

	string display_Ccnic() {
		return cnic;
	}
};

int main() {
	customer C[10];
	employee E[10];
	current CU[10];
	saving SA[10];
	C[1] = customer("abdullah", "42201", 21, "21may", "0341", "001");
	C[2] = customer("rehman", "42202", 22, "22may", "0342", "002");
	//string name, string cnic, int age, string DOB, string phone_no,string emp_id, double salary, string position, string linked_accno
	E[1] = employee("emo", "52201", 31, "31may", "0351", "0031", 50000, "manager", "003");
	E[2] = employee("memo", "52202", 32, "41may", "0352", "0032", 70000, "manner", "004");
	//string accno, double balance, string atm_pin, double overdraft_balance
	CU[1] = current("001", 50001, "0911", 1000);
	CU[2] = current("003", 60001, "0913", 1000);
	//string accno, double balance, string atm_pin, double min_balance, double interest_rate
	SA[2] = saving("002", 50002, "0912", 2000, 0.15);
	SA[2] = saving("004", 60002, "0914", 1500, 0.10);

	int choice = 0;
	int age = 0;
	double salary = 0;
	double balance = 0;
	double overdraft_balance = 0;
	double min_balance = 0;
	double interest_rate = 0;
	string linked_accno;
	string accno;
	string name;
	string cnic;
	string DOB;
	string phone_no;
	string emp_id;
	string position;
	string atm_pin;

	while (true) {
		cout << "\n=== Welcome to HBL ===\n";
		cout << "1. Create Account\n";
		cout << "2. Deposit Money\n";
		cout << "3. Withdraw Money\n";
		cout << "4. ATM Simulation\n";
		cout << "5. Check Customer Details\n";
		cout << "6. Check Employee details\n";
		cout << "0. Exit\n";
		cout << "Enter choice: ";

		if (!(cin >> choice)) {
			cout << "Enter a valid number\n";
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			continue;
		}

		if (choice == 0) {
			cout << "Thank you for using HBL. Goodbye!\n";
			break;
		}

		switch (choice) {
		case 1: {
			int chin = 0;
			int acc_type = 0;

			cout << "Register an account\n";
			cout << "Press 1 for customer account\n";
			cout << "Press 2 for employee account\n";
			cin >> chin;

			cout << "Press 1 for current account\n";
			cout << "Press 2 for savings account\n";
			cin >> acc_type;

			if (chin == 1 && acc_type == 1) {
				cout << "Enter details to register Customer current account:\n";
				cout << "Enter name of person: ";
				cin >> name;
				cout << "Enter CNIC of person: ";
				cin >> cnic;
				cout << "Enter age of person: ";
				cin >> age;
				cout << "Enter DOB of person: ";
				cin >> DOB;
				cout << "Enter phone no of person: ";
				cin >> phone_no;
				cout << "Enter account no of person: ";
				cin >> linked_accno;
				cout << "Enter initial balance: ";
				cin >> balance;
				cout << "Set an ATM pin: ";
				cin >> atm_pin;

				overdraft_balance = 5000;
				C[0] = customer(name, cnic, age, DOB, phone_no, linked_accno);
				CU[0] = current(linked_accno, balance, atm_pin, overdraft_balance);

				C[0].displayC();
				CU[0].displayC();
			}
			else if (chin == 1 && acc_type == 2) {
				cout << "Enter details to register customer savings account:\n";
				cout << "Enter name of person: ";
				cin >> name;
				cout << "Enter CNIC of person: ";
				cin >> cnic;
				cout << "Enter age of person: ";
				cin >> age;
				cout << "Enter DOB of person: ";
				cin >> DOB;
				cout << "Enter phone no of person: ";
				cin >> phone_no;
				cout << "Enter account no of person: ";
				cin >> accno;
				cout << "Enter initial balance: ";
				cin >> balance;
				cout << "Set an ATM pin: ";
				cin >> atm_pin;

				min_balance = 1500;
				interest_rate = 0.15;
				C[0] = customer(name, cnic, age, DOB, phone_no, accno);
				SA[0] = saving(accno, balance, atm_pin, min_balance, interest_rate);

				C[0].displayC();
				SA[0].displayS();
			}
			else if (chin == 2 && acc_type == 1) {
				cout << "Enter details to register employee current account:\n";
				cout << "Enter name of person: ";
				cin >> name;
				cout << "Enter CNIC of person: ";
				cin >> cnic;
				cout << "Enter age of person: ";
				cin >> age;
				cout << "Enter DOB of person: ";
				cin >> DOB;
				cout << "Enter phone number of person: ";
				cin >> phone_no;
				cout << "Enter employee ID: ";
				cin >> emp_id;
				cout << "Enter salary: ";
				cin >> salary;
				cout << "Enter position: ";
				cin >> position;
				cout << "Enter linked account number: ";
				cin >> accno;
				cout << "Enter initial balance: ";
				cin >> balance;
				cout << "Set an ATM pin: ";
				cin >> atm_pin;

				overdraft_balance = 10000;
				E[0] = employee(name, cnic, age, DOB, phone_no, emp_id, salary, position, accno);
				CU[0] = current(accno, balance, atm_pin, overdraft_balance);

				E[0].displayE();
				CU[0].displayC();
			}
			else if (chin == 2 && acc_type == 2) {
				cout << "Enter details to register employee savings account:\n";
				cout << "Enter name of person: ";
				cin >> name;
				cout << "Enter CNIC of person: ";
				cin >> cnic;
				cout << "Enter age of person: ";
				cin >> age;
				cout << "Enter DOB of person: ";
				cin >> DOB;
				cout << "Enter phone number of person: ";
				cin >> phone_no;
				cout << "Enter employee ID: ";
				cin >> emp_id;
				cout << "Enter salary: ";
				cin >> salary;
				cout << "Enter position: ";
				cin >> position;
				cout << "Enter linked account number: ";
				cin >> accno;
				cout << "Enter initial balance: ";
				cin >> balance;
				cout << "Set an ATM pin: ";
				cin >> atm_pin;

				min_balance = 1000;
				interest_rate = 0.10;
				E[0] = employee(name, cnic, age, DOB, phone_no, emp_id, salary, position, accno);
				SA[0] = saving(accno, balance, atm_pin, min_balance, interest_rate);
				
				E[0].displayE();
				SA[0].displayS();
			}
			else {
				cout << "Enter a valid option.\n";
			}
			break;
		}

		case 2: {
			string details;
			double amount;
			string cnic;
			string acc_type;
			cout << "Deposit money into account.\n";
			cout << "Enter account no or name to deposit money.\n ";
			cin >> details;
			for (int i = 0; i < 10; i++) {
				if (details == C[i].display_Cname() || details == C[i].display_Caccno()) {
					cout << "Detils found. \n";
					cout << "Enter your cnic for verification without spaces \n";
					cin >> cnic;
					cout << "Enter your account type \n";
					cout << "Current or Saving \n";
					cin >> acc_type;
					if (cnic == C[i].display_Ccnic() && acc_type == CU[i].type || acc_type == SA[i].type) {
						cout << "Enter amount you want to enter \n";
						cin >> amount;
						cout << C[i].display_Ccnic();
						cout << CU[i].type;
						cout << SA[i].type;
					}
				}
			}
			break;
		}

		case 3: {
			cout << "Withdraw feature coming soon.\n";
			break;
		}

		case 4: {
			cout << "ATM Simulation feature coming soon.\n";
			break;
		}

		case 5: {
			string details;
			bool found = false;
			cout << "Enter customer name to check details: ";
			cin >> details;

			for (int i = 0; i < 10; i++) {
				if (details == C[i].display_Cname()) {
					cout << "\nDetails found! Customer is registered:\n";
					C[i].displayC();
					found = true;
					break;
				}
			}
			if (!found) {
				cout << "Customer details not found.\n";
			}
			break;
		}

		case 6: {
			string details;
			bool found = false;
			cout << "Enter Employee name to check details: ";
			cin >> details;

			for (int i = 0; i < 10; i++) {
				if (details == E[i].display_Ename()) {
					cout << "\nDetails found! Employee is registered:\n";
					E[i].displayE();
					found = true;
					break;
				}
			}
			if (!found) {
				cout << "Employee not found.\n";
			}
			break;
		}



		default: {
			cout << "Invalid choice. Please try again.\n";
			break;
		}
		}
	}
	return 0;
}