#pragma once
#include "Person.h"
#include <iostream>
using namespace std;

class Patient : public Person {
private:
    int age;
    char gender;
    string contact;
    float balance;

public:
    Patient();

    void setData(int id, string name, int age,
        char gender, string contact,
        string password, float balance);

    float getBalance();
    void setBalance(float b);

    int getAge();
    char getGender();
    string getContact();
    

    bool login(int id, string password);

    void operator+=(float amount);
    void operator-=(float amount);
    bool operator==(const Patient& p);
    string toCSV();

    friend ostream& operator<<(ostream& out, Patient& p);
    void display();
};
