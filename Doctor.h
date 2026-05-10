#pragma once
#include "Person.h"
#include <iostream>
using namespace std;

class Doctor : public Person {
private:
    string specialization;
    string contact;
    float fee;

public:
    Doctor();

    void setData(int id, string name, string specialization,
        string contact, string password, float fee);

    string getSpecialization();
    float getFee();
    string getContact();

    bool login(int id, string password);

    string toCSV();

    bool operator==(const Doctor& doc);
    friend ostream& operator<<(ostream& out, Doctor& d);
    void display();
};
