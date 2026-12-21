#include "donor.h"

Donor::Donor()
{
    id = 0;
    age = 0;
    available = true;
}

Donor::Donor(int id, QString name, int age,
             QString bloodGroup, QString city,
             QString phone, bool available)
{
    this->id = id;
    this->name = name;
    this->age = age;
    this->bloodGroup = bloodGroup;
    this->city = city;
    this->phone = phone;
    this->available = available;
}

int Donor::getId() const
{
    return id;
}

QString Donor::getName() const
{
    return name;
}

QString Donor::getBloodGroup() const
{
    return bloodGroup;
}

QString Donor::getCity() const
{
    return city;
}

QString Donor::getPhone() const
{
    return phone;
}

int Donor::getAge() const
{
    return age;
}

bool Donor::isAvailable() const
{
    return available;
}