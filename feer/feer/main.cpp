#include <iostream>
#include <string>
#include <limits>
#include <windows.h>
using namespace std;

class account {
protected:
	string accno;
	double balance;
	string atm_pin;
	bool is_active;

public:
	account(string accno, double balance, string atm_pin) {
		this->accno = accno;
		this->balance = balance;
		this->atm_pin = atm_pin;
	}
};

class current : public account {
public:
	double overdraft_balance = 0;

	current(string accno, double balance, string atm_pin, double overdraft_balance)
		: account(accno, balance, atm_pin) {
		this->overdraft_balance = overdraft_balance;
		this->is_active = true;
	}

	void displayC(){
		cout<< "Accoutn no : " << accno << endl;
		cout<< "Balance : " << balance << endl;
		cout<< "Atm pin : " << atm_pin << endl;
		cout<< "Overdraft balance limit : " << overdraft_balance << endl;
		cout<< "Status : " << is_active << endl;
	}
};

class saving : public account {
public:
	double min_balance = 1000;
	double interest_rate = 0.05;

	saving(string accno, double balance, string atm_pin, bool is_active, double min_balance, double interest_rate)
		: account(accno, balance, atm_pin) {
		this->min_balance = min_balance;
		this->interest_rate = interest_rate;
	}
};

class person {
protected:
	string name;
	string cnic;
	int age;
	string DOB;
	string phone_no;

public:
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
	double salary;
	string position;
	string linked_accno;

public:
	employee(string name, string cnic, int age, string DOB, string phone_no,
			 string emp_id, double salary, string position, string linked_accno)
		: person(name, cnic, age, DOB, phone_no) {
		this->emp_id = emp_id;
		this->salary = salary;
		this->position = position;
		this->linked_accno = linked_accno;
	}

	void displayE(){
		cout<< "name : " << name << endl;
		cout<< "cnic : " << cnic << endl;
		cout<< "age : " << age << endl;
		cout<< "DOB : " << DOB << endl;
		cout<< "phone no : " << phone_no << endl;
		cout<< "emp id : " << emp_id << endl;
		cout<< "salary : " << salary << endl;
		cout<< "position : " << position << endl;
	}
};

class customer : public person {
private:
	string linked_accno;

public:
	customer(string name, string cnic, int age, string DOB, string phone_no, string linked_accno)
		: person(name, cnic, age, DOB, phone_no) {
		this->linked_accno = linked_accno;
	}

	void displayC(){
		cout<< "name : " << name << endl;
		cout<< "cnic : " << cnic << endl;
		cout<< "age : " << age << endl;
		cout<< "DOB : " << DOB << endl;
		cout<< "phone no : " << phone_no << endl;

	}
};

int main() {
	int choice = 0; 
	
	while (true) {
		cout << "\n=== Welcome to HBL ===\n";
		cout << "1. Create Account\n";
		cout << "2. Deposit Money\n";
		cout << "3. Withdraw Money\n";
		cout << "4. ATM Simulation\n";
		cout << "0. Exit\n";
		cout << "Enter choice: ";

		if (! (cin >> choice) ) {
			cout << "Enter a valid number";
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			continue;
		}
		else {

			switch (choice)
			{
			case 1:{
				//(int accno, double balance, string atm_pin, bool is_active, double min_balance, double interest_rate)
				int chin = 0; 
				int age = 0;
				int acc_type = 0;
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
				bool is_active;

				cout<<"Register an account" << endl;
				cout<< "Press 1 for customer account" << endl;
				cout<< "Press 2 for employee account" << endl;
				cin>> chin;
				cout<< "Press 1 for current account" << endl;
				cout<< "Press 2 for savings account" << endl;
				cin>>acc_type; 
				if (chin == 1 && acc_type == 1){
					cout<< "Emter details to register Customer account "<< endl;
					cout<< "Enter name of person" << endl;
					cin>> name;
					cout<< "Enter cnic of person" << endl;
					cin >> cnic;
					cout<< "Enter age of person" << endl;
					cin >> age;
					cout<< "Enter DOB of person" << endl;
					cin >> DOB;
					cout<< "Enter phone no of person" << endl;
					cin >> phone_no;
					cout<< "Enter account no of person" << endl;
					cin >> linked_accno;
					cout<< "Enter Initial balance" << endl;
					cin >> balance;
					cout<< "Set an ATM pin " << endl;
					cin >> atm_pin;
					cout<< "Enter overdraft balance limit" << endl;
					cin >> overdraft_balance;
					customer C1(name, cnic, age, DOB, phone_no, linked_accno);
					current E1(linked_accno, balance, atm_pin , overdraft_balance);
					C1.displayC();
					E1.displayC();
				}

				else if (chin == 2 && acc_type == 2){
					cout<< "Emter details to register employee account "<< endl;
					cout<< "Enter name of person" << endl;
					cin>> name;
					cout<< "Enter cnic of person" << endl;
					cin>> cnic;
					cout<< "Enter age of person" << endl;
					cin>> age;
					cout<< "Enter DOB of person" << endl;
					cin>> DOB;
					cout<< "Enter phone nnumber of person" << endl;
					cin>> phone_no;
					cout<< "Enter employee id of person" << endl;
					cin>> emp_id;
					cout<< "Enter salary of person" << endl;
					cin>> salary;
					cout<< "Enter position of person" << endl;
					cin>> position;
					cout<< "Enter linked account number of person" << endl;
					cin>> linked_accno;
					employee E1( name, cnic, age, DOB, phone_no,
			 			emp_id, salary, position, linked_accno);
					E1.displayE();
				}
				else {
					cout << "Enter a valid number ";
				}

				cout<<"Next step Account registration..." << endl;
				cout<<"Choose Between " << endl;
				cout<<"Current and Savings account" << endl;
				cout<<"1. Current " << endl;
				cout<<"2. Savings " << endl;
				cin>>acc_type;
				if(acc_type == 1){
					cout<<"Enter account number" << endl;
					cin>> linked_accno;
					cout<<"Enter initial balance" << endl;
					cin>> balance;
					cout<<"Enter atm pin" << endl;
					cin>> atm_pin;
					cout<<"Enter overdraft balance limit " << endl;
					cin>> overdraft_balance;
					cout<<"Enter account number" << endl;
					cin>> linked_accno;
				}
				else if(acc_type == 2 ){
					cout<<"Enter account number" << endl;
				}
				break;
			}

			case 2: {

			}

			default:
				break;
			}
		}
	}

	return 0;
}