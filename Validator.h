#pragma once
#include <iostream>

using namespace std;

class Appointment;
template <class T> class Storage;

class Validator {
public:
    static bool isPositive(float x);
    static bool isValidID(int id);
    static bool isValidContact(const string contact);
    static bool isValidPassword(const string pass);
    static bool isValidTime(const string time, Storage<Appointment>& appointments);
    static bool isValidDate(const string date);
};
