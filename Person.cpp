#include "Person.h"

Person::Person() {
    id = 0;
    name = "";
    password = "";
}

Person::Person(int id, string name, string password) {
    this->id = id;
    this->name = name;
    this->password = password;
}

int Person::getId() const {
    return id;
}

string Person::getName() {
    return name;
}

string Person::getPassword()
{
    return password;
}
