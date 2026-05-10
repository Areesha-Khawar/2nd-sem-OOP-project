#include "Appointment.h"
#include <iostream>
using namespace std;

Appointment::Appointment() 
{
    status = "pending";
    id = 0;
    patientId = 0;
    doctorId = 0;
    date = "\0";
    timeSlot = "\0";
    status = "\0";
}

void Appointment::setData(int id, int pid, int did,
    string date, string time,
    string status) {

    this->id = id;
    this->patientId = pid;
    this->doctorId = did;
    this->date = date;
    this->timeSlot = time;
    this->status = status;
}

int Appointment::getId() { return id; }
int Appointment::getPatientId() { return patientId; }
int Appointment::getDoctorId() { return doctorId; }
string Appointment::getDate() { return date; }
string Appointment::getTimeSlot() { return timeSlot; }
string Appointment::getStatus() { return status; }

void Appointment::setStatus(string s) {
    status = s;
}

string Appointment::toCSV() {
    return to_string(id) + "," +
        to_string(patientId) + "," +
        to_string(doctorId) + "," +
        date + "," +
        timeSlot + "," +
        status;
}

ostream& operator<<(ostream& out, Appointment& a) {
    out << a.id << " | " << a.date << " | " << a.timeSlot
        << " | " << a.status;
    return out;
}

bool Appointment::operator==(const Appointment& a) {
    return (doctorId == a.doctorId &&
        date == a.date &&
        timeSlot == a.timeSlot &&
        status != "cancelled" &&
        a.status != "cancelled");
}

