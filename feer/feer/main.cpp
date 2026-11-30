#include <iostream>
#include <string>
#include "bankaccount.h"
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

	account () {}

	account(string accno, double balance, string atm_pin) {
		this->accno = accno;
		this->balance = balance;
		this->atm_pin = atm_pin;
	}
};

class current : public account {
public:

	current () {}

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

	saving () {}

	double min_balance = 1000;
	double interest_rate = 0.05;

	saving(string accno, double balance, string atm_pin, double min_balance, double interest_rate)
		: account(accno, balance, atm_pin) {
		this->min_balance = min_balance;
		this->interest_rate = interest_rate;
		this->is_active = true;
	}

	void displayS(){
		cout<< "Accoutn no : " << accno << endl;
		cout<< "Initial Balance : " << balance << endl;
		cout<< "Atm pin : " << atm_pin << endl;
		cout<< "minimum balance balance limit : " << min_balance << endl;
		cout<< "interest rate : " << interest_rate << endl;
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

	person (){}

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
	employee (){}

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

	customer (){}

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
	customer arr[10];
	current CU[10];
	arr[0] = customer("abdullah", "42201", 22, "21-may", "0341", "001");
	arr[0].displayC();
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
	bool is_active;

	
	while (true) {
		cout << "\n=== Welcome to HBL ===\n";
		cout << "1. Create Account\n";
		cout << "2. Deposit Money\n";
		cout << "3. Withdraw Money\n";
		cout << "4. ATM Simulation\n";
		cout<<"5. check customer detials";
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
				int chin = 0; 
				int acc_type = 0;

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
					overdraft_balance = 5000;
					arr[9] = customer(name, cnic, age, DOB, phone_no, linked_accno);
					CU[9] = current(linked_accno, balance, atm_pin , overdraft_balance);
					arr[9].displayC();
					CU[9].displayC();
				}

				else if(chin == 1 && acc_type == 2){
					cout<< "Emter details to register customer savings account "<< endl;
					cout<< "Enter name of person" << endl;
					cin >> name;
					cout<< "Enter cnic of person" << endl;
					cin >> cnic;
					cout<< "Enter age of person" << endl;
					cin >> age;
					cout<< "Enter DOB of person" << endl;
					cin >> DOB;
					cout<< "Enter phone no of person" << endl;
					cin >> phone_no;
					cout<< "Enter account no of person" << endl;
					cin >> accno;
					cout<< "Enter Initial balance of person" << endl;
					cin >> balance;
					cout<< "Set an atm pin of person" << endl;
					cin >> atm_pin;
					min_balance = 1500;
					interest_rate = 0.15;
					customer C2(name, cnic, age, DOB, phone_no, accno);
					saving SA1(accno, balance, atm_pin , min_balance, interest_rate);
					C2.displayC();
					SA1.displayS();
				}

				else if (chin == 2 && acc_type == 1){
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
					cin>> accno;
					cout<< "Enter Initial balance" << endl;
					cin >> balance;
					cout<< "set an ATM pin balance" << endl;
					cin >> atm_pin;
					overdraft_balance = 10000;

					employee E1( name, cnic, age, DOB, phone_no,
			 			emp_id, salary, position, accno);
					current CU2(accno, balance, atm_pin , overdraft_balance);
					E1.displayE();
					CU2.displayC();
				}

				else if(chin == 2 && acc_type == 2){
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
					cin>> accno;
					cout<< "Enter Initial balance" << endl;
					cin >> balance;
					cout<< "set an ATM pin balance" << endl;
					cin >> atm_pin;
					min_balance = 1000;
					interest_rate = 0.10;

					employee E2( name, cnic, age, DOB, phone_no,
			 			emp_id, salary, position, accno);
					saving SA2(accno, balance, atm_pin, min_balance, interest_rate);
					E2.displayE();
					SA2.displayS();
				}
				else {
					cout << "Enter a valid number ";
				}
				break;
			}

			// case 2: {
			// 	string details;
			// 	cout<<"Enter customer name to check its details ";
			// 	cin>>details;
			// 	for(int i = 0; i <= 10; i++){
			// 		if(arr[i].name = details){
			// 			cout<<"Result found";
			// 		}
			// 		else if (arr[i].name != details ){
			// 			cout<<"Result not found"
			// 		}
			// 		else {
			// 			cout<<"invalid details";
			// 		}
			// 	}
			//}

			default:
				break;
			}
		}
	}

	return 0;
}