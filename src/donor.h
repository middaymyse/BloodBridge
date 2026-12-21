#ifndef DONOR_H
#define DONOR_H

#include <QString>

class Donor
{
private:
    int id;
    QString name;
    int age;
    QString bloodGroup;
    QString city;
    QString phone;
    bool available;

public:
    Donor();

    Donor(int id, QString name, int age,
          QString bloodGroup, QString city,
          QString phone, bool available);

    int getId() const;
    QString getName() const;
    QString getBloodGroup() const;
    QString getCity() const;
    QString getPhone() const;
    int getAge() const;
    bool isAvailable() const;
};

#endif