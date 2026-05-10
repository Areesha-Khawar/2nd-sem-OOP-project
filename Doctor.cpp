#include "Doctor.h"

Doctor::Doctor() {
    fee = 0;
}

void Doctor::display()
{
    cout << "Welcome, " << name << "   |   Specialization : " << specialization << endl;
    cout << "==============================" << endl;
    cout << "1. View Today's Appointments" << endl;
    cout << "2. Mark Appointment Complete" << endl;
    cout << "3. Write Prescription" << endl;
    cout << "4. Make appointment no-show" << endl;
    cout << "5. View Patient Medical History" << endl;
    cout << "6. Logout" << endl;
}

void Doctor::setData(int id, string name, string specialization,
    string contact, string password, float fee) {

    this->id = id;
    this->name = name;
    this->specialization = specialization;
    this->contact = contact;
    this->password = password;
    this->fee = fee;
}

string Doctor::getSpecialization() {
    return specialization;
}

float Doctor::getFee() {
    return fee;
}

string Doctor::getContact()
{
    return contact;
}

bool Doctor::login(int id, string password) {
    return (this->id == id && this->password == password);
}

string Doctor::toCSV() {
    return to_string(id) + "," + name + "," +
        specialization + "," + contact + "," +
        password + "," + to_string(fee);
}

bool Doctor::operator==(const Doctor& doc)
{
    return (id == doc.getId());
}

ostream& operator<<(ostream& out, Doctor& d) {
    out << d.id << " | " << d.name << " | " << d.specialization << " | " << d.fee;
    return out;
}
