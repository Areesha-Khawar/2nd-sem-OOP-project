#pragma once
#include <string>
using namespace std;

class Prescription {
private:
    int id;
    int appointmentId;
    int patientId;
    int doctorId;
    string date;
    string medicines;
    string notes;

public:
    Prescription();

    void setData(int id, int aid, int pid,
        int did, string date,
        string meds, string notes);

    int getId();
    int getAppointmentId();
    int getPatientId();
    int getDoctorId();
    string getDate();
    string getMedicine();
    string getNotes();

    string toCSV();

    friend ostream& operator<<(ostream& out, Prescription& p);
};
