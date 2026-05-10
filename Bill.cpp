#include "Bill.h"
#include <iostream>
Bill::Bill() {}

void Bill::setData(int id, int pid, int aid,
    float amount, string status,
    string date) {

    this->id = id;
    this->patientId = pid;
    this->appointmentId = aid;
    this->amount = amount;
    this->status = status;
    this->date = date;
}

int Bill::getId() { return id; }
int Bill::getPatientId() { return patientId; }
int Bill::getAppointmentId() { return appointmentId; }
float Bill::getAmount() { return amount; }
string Bill::getStatus() { return status; }
string Bill::getDate() { return date; }

void Bill::setStatus(string s) {
    status = s;
}

string Bill::toCSV() {
    return to_string(id) + "," +
        to_string(patientId) + "," +
        to_string(appointmentId) + "," +
        to_string(amount) + "," +
        status + "," +
        date;
}

ostream & operator<<(ostream & out, Bill& b) {
    out << "Bill ID : " << b.getId() << endl;
    out << "Amount : PKR " << b.amount << endl;
    out << "Status : " << b.status << endl;
    out << "Date : " << b.date << endl;
    return out;
}
