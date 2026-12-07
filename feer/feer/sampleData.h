#pragma once

void loadInitialData(Admin& a1) {
    // 1. 15 EMPLOYEES (IDs 502 - 516 | Acc 1001 - 1015)

    string empNames[15] = {
        "Abdul Rehman", "Ayesha Khan", "Bilal Ahmed", "Sara Tariq", "Usman Ali",
        "Hina Raza", "Hamza Sheikh", "Zoya Siddiqui", "Kamran Javed", "Nida Farooq",
        "Tariq Mehmood", "Sanaullah Khan", "Marium Yousuf", "Faisal Qureshi", "Rabia Anwar"
    };
    string empCnics[15] = {
        "42101-1000001-1", "42101-1000002-2", "42101-1000003-3", "42101-1000004-4", "42101-1000005-5",
        "42201-1000006-6", "42201-1000007-7", "42201-1000008-8", "42201-1000009-9", "42201-1000010-0",
        "42301-1000011-1", "42301-1000012-2", "42301-1000013-3", "42301-1000014-4", "42301-1000015-5"
    };
    string empPhones[15] = {
        "0300-1110001", "0300-1110002", "0300-1110003", "0300-1110004", "0300-1110005",
        "0321-1110006", "0321-1110007", "0321-1110008", "0321-1110009", "0321-1110010",
        "0333-1110011", "0333-1110012", "0333-1110013", "0333-1110014", "0333-1110015"
    };
    string empUsers[15] = {
        "rehman", "ayesha", "bilal", "sara", "usman",
        "hina", "hamza", "zoya", "kamran", "nida",
        "tariq", "sanaullah", "marium", "faisal", "rabia"
    };
    string empDesigs[15] = {
        "Operations Manager", "Senior Teller", "Relationship Manager", "Cash Officer", "Credit Analyst",
        "Customer Support", "Assistant Manager", "Teller", "Compliance Officer", "Remittance Officer",
        "Loan Officer", "IT Support Officer", "Teller", "Audit Officer", "Branch Coordinator"
    };
    double empSalaries[15] = {
        95000.0, 55000.0, 85000.0, 50000.0, 75000.0,
        48000.0, 80000.0, 45000.0, 72000.0, 60000.0,
        68000.0, 65000.0, 45000.0, 78000.0, 58000.0
    };

    for (int i = 0; i < 15; i++) {
        // Password pattern: emp101, emp102, ..., emp115
        string pass = "emp" + to_string(101 + i);
        int empId = a1.registerEmployee(empNames[i], empCnics[i], empPhones[i], empUsers[i], pass, empDesigs[i], empSalaries[i]);
        if (empId != -1) {
            a1.openEmployeeAccount(empId);
        }
    }

    // 2. 35 CUSTOMERS (IDs 101 - 135 | Acc 1016 - 1050)

    string custNames[35] = {
        "Abdullah Faiyaz", "Zainab Malik", "Omar Farooq", "Fatima Noor", "Ali Raza",
        "Hassan Mahmood", "Mahnoor Shah", "Saad Qureshi", "Amina Javed", "Daniyal Khan",
        "Khadija Tariq", "Waleed Ahmed", "Sadia Siddiqui", "Junaid Iqbal", "Bushra Aslam",
        "Rizwan Haider", "Laiba Khalid", "Taimoor Baig", "Hafsa Nadeem", "Shehryar Gill",
        "Mehwish Hayat", "Arsalan Butt", "Nimra Shafiq", "Fahad Mustafa", "Iqra Aziz",
        "Salman Sheikh", "Areeba Habib", "Yasir Hussain", "Kinza Hashmi", "Asad Umar",
        "Sumbul Iqbal", "Haris Rauf", "Mahira Khan", "Babar Azam", "Sana Javed"
    };
    string custUsers[35] = {
        "abdullah", "zainab", "omar", "fatima", "ali",
        "hassan", "mahnoor", "saad", "amina", "daniyal",
        "khadija", "waleed", "sadia", "junaid", "bushra",
        "rizwan", "laiba", "taimoor", "hafsa", "shehryar",
        "mehwish", "arsalan", "nimra", "fahad", "iqra",
        "salman", "areeba", "yasir", "kinza", "asad",
        "sumbul", "haris", "mahira", "babar", "sanaj"
    };
    double custDeposits[35] = {
        50000.0, 32000.0, 15000.0, 75000.0, 12000.0,
        45000.0, 28000.0, 90000.0, 18500.0, 62000.0,
        21000.0, 39000.0, 14000.0, 84000.0, 27500.0,
        53000.0, 19000.0, 41000.0, 36500.0, 67000.0,
        22000.0, 48000.0, 16500.0, 95000.0, 29000.0,
        58000.0, 24000.0, 33000.0, 44500.0, 71000.0,
        19500.0, 82000.0, 64000.0, 110000.0, 37000.0
    };

    for (int i = 0; i < 35; i++) {
        string cnic = "42101-20000" + to_string(10 + i) + "-" + to_string((i % 9) + 1);
        string phone = "0345-22200" + to_string(10 + i);
        // Password pattern: cust101, cust102, ..., cust135
        string pass = "cust" + to_string(101 + i);

        int custId = a1.registerCustomer(custNames[i], cnic, phone, custUsers[i], pass);
        if (custId != -1) {
            a1.openAccount(custId, custDeposits[i]);
        }
    }
}