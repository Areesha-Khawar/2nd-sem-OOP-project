#pragma once
#include <string>
using namespace std;

class Bill {
private:
    int id;
    int patientId;
    int appointmentId;
    float amount;
    string status;
    string date;

public:
    Bill();

    void setData(int id, int pid, int aid,
        float amount, string status,
        string date);

    int getId();
    int getPatientId();
    int getAppointmentId();
    float getAmount();
    string getStatus();
    string getDate();

    void setStatus(string s);

    string toCSV();

    friend ostream& operator<<(ostream& out, Bill& b);
};
