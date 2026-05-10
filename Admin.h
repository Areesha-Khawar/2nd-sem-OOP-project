#pragma once
#include "Person.h"

class Admin : public Person {
public:
    Admin();

    void setData(int id, string name, string password);

    bool login(int id, string password);
    void display();
};
