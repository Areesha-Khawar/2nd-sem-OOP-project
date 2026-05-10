#include "Patient.h"

Patient::Patient() {
    age = 0;
    gender = 'M';
    balance = 0;
}

void Patient::display()
{
    cout << "Welcome, " << name << endl;
    cout << "Balance : PKR " << balance << endl;
    cout << "==============================" << endl;
    cout << "1. Book Appointment" << endl;
    cout << "2. Cancel Appointment" << endl;
    cout << "3. View my Appointments" << endl;
    cout << "4. View my medical records" << endl;
    cout << "5. View my Bills" << endl;
    cout << "6. Pay Bill" << endl;
    cout << "7, Top up Balance" << endl;
    cout << "8. Logout" << endl;
}
void Patient::setData(int id, string name, int age,
    char gender, string contact,
    string password, float balance) {

    this->id = id;
    this->name = name;
    this->age = age;
    this->gender = gender;
    this->contact = contact;
    this->password = password;
    this->balance = balance;
}


float Patient::getBalance() {
    return balance;
}

void Patient::setBalance(float b) {
    balance = b;
}

int Patient::getAge() {
    return age;
}

char Patient::getGender() {
    return gender;
}

string Patient::getContact() {
    return contact;
}

bool Patient::login(int id, string password) {
    return (this->id == id && this->password == password);
}

void Patient::operator+=(float amount) {
    balance += amount;
}

void Patient::operator-=(float amount) {
    balance -= amount;
}

bool Patient::operator==(const Patient& p)
{
    return (id == p.getId());
}

string Patient::toCSV() {
    return to_string(id) + "," + name + "," +
        to_string(age) + "," + gender + "," +
        contact + "," + password + "," +
        to_string(balance);
}

ostream& operator<<(ostream& out, Patient& p) {
    out << p.id << " | " << p.name << " | " << p.balance;
    return out;
}
