#include "Validator.h"
#include "Storage.h"
#include "Appointment.h"
#include "HospitalException.h"

bool Validator::isPositive(float x) 
{
    if (x < 0)
        cout << "Invalid Input" << endl;
    return (x > 0);
}

bool Validator::isValidID(int id) 
{
    if (id < 0)
        cout << "Invalid ID entered (it Should be > 0)" << endl;
    return (id > 0);
}

bool Validator::isValidPassword(const string pass)
{
    int len = 0;

    while (pass[len] != '\0') 
        len++;
    if (len < 6)
        cout << "Password should be atleast 6 digits long. Try Again!" << endl;

    return (len >= 6);
}

bool Validator::isValidContact(const string c) 
{
    int len = 0;
    
    while (c[len] != '\0') 
        len++;

    if (len != 11)
    {
        cout << "Contact should be 11 digits only" << endl;
        return false;
    }

    for (int i = 0; i < 11; i++) {
        if (c[i] < '0' || c[i] > '9')
        {
            cout << "Contact can only have numeric digits" << endl;
            return false;
        }
    }
    return true;
}

bool Validator::isValidTime(const string t, Storage<Appointment>& appointments) 
{
    const string* slots = new string[8]
    {
        "09:00","10:00","11:00","12:00",
        "13:00","14:00","15:00","16:00"
    };
    bool found = false;
    for (int i = 0; i < 8; i++)
    {
        if (t == slots[i])
        {
            found = true;
            break;
        }
    }
    delete[] slots;
    if (!found)
        return false;

    for (int i = 0; i < appointments.size(); i++)
    {
        if (appointments[i]->getTimeSlot() == t && appointments[i]->getStatus() == "pending")
        {
            return false;
        }
    }
    return true;
}

bool Validator::isValidDate(const string d) {
    
    if (d[2] != '-' || d[5] != '-') return false;

    int day = (d[0] - '0') * 10 + (d[1] - '0');
    int month = (d[3] - '0') * 10 + (d[4] - '0');


    if (d[6] != '2' && d[7] != '0' && d[8] != '2' && d[9] != '6')
        return false;
    if (month == 2 && day > 28)
        return false;
    if ((month == 4 || month == 6 || month == 9 || month == 11) && day > 30)
        return false;

    return (day >= 1 && day <= 31 && month >= 1 && month <= 12);
}
