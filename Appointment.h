#pragma once
#include <string>
using namespace std;

class Appointment {
private:
    int id;
    int patientId;
    int doctorId;
    string date;
    string timeSlot;
    string status;

public:
    Appointment();

    void setData(int id, int pid, int did,
        string date, string time,
        string status);

    int getId();
    int getPatientId();
    int getDoctorId();
    string getDate();
    string getTimeSlot();
    string getStatus();

    void setStatus(string s);

    string toCSV();

    friend ostream& operator<<(ostream& out, Appointment& a);
    bool operator==(const Appointment&);
};
