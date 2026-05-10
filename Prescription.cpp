#include "Prescription.h"
#include <iostream>

Prescription::Prescription() {}

void Prescription::setData(int id, int aid, int pid,
    int did, string date,
    string meds, string notes) 
{

    this->id = id;
    this->appointmentId = aid;
    this->patientId = pid;
    this->doctorId = did;
    this->date = date;
    this->medicines = meds;
    this->notes = notes;
}

int Prescription::getPatientId() 
{
    return patientId;
}
int Prescription::getDoctorId()
{
    return doctorId;
}
int Prescription::getId() { return id; }
int Prescription::getAppointmentId() { return appointmentId; }
string Prescription::getDate() { return date; }
string Prescription::getMedicine()
{
    return medicines;
}
string Prescription::getNotes()
{
    return notes;
}


string Prescription::toCSV() {
    return to_string(id) + "," +
        to_string(appointmentId) + "," +
        to_string(patientId) + "," +
        to_string(doctorId) + "," +
        date + "," +
        medicines + "," +
        notes;
}

ostream& operator<<(ostream& out, Prescription& p) {
    out << "Prescription id : " << p.id << endl;
    out << "Medicines      : " << p.medicines << endl;
    out << "Notes : " << p.notes;
    return out;
}
