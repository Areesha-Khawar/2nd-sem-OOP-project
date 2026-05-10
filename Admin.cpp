#include "Admin.h"
#include <iostream>

Admin::Admin() {}

void Admin::setData(int id, string name, string password) {
    this->id = id;
    this->name = name;
    this->password = password;
}

bool Admin::login(int id, string password) {
    return (this->id == id && this->password == password);
}

void Admin::display()
{
	cout << "Admin Panel - Medi Core" << endl;
	cout << "=======================" << endl;
	cout << "1.  Add Doctor" << endl;
	cout << "2.  Remove Doctor" << endl;
	cout << "3.  View all Patients" << endl;
	cout << "4.  View all Doctors" << endl;
	cout << "5.  View all Appointments" << endl;
	cout << "6.  View unpaid Bills" << endl;
	cout << "7.  Discharge Patients" << endl;
	cout << "8.  View Security Log" << endl;
	cout << "9.  Generate Daily Report" << endl;
	cout << "10. Logout" << endl;
}