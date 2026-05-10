#pragma once
#include <string>
using namespace std;

class Person {
protected:
    int id;
    string name;
    string password;

public:
    Person();
    Person(int id, string name, string password);

    int getId() const;
    string getName();
    string getPassword();

    virtual void display() = 0;
    virtual bool login(int id, string password) = 0;
    virtual ~Person() {}
};
