#ifndef REQUEST_H
#define REQUEST_H

#include <QString>

class Request
{
private:
    int requestId;
    QString patientName;
    QString bloodGroup;
    QString hospital;
    int units;
    int urgency;

public:
    Request();

    Request(int requestId, QString patientName,
            QString bloodGroup, QString hospital,
            int units, int urgency);

    int getRequestId() const;
    QString getPatientName() const;
    QString getBloodGroup() const;
    QString getHospital() const;
    int getUnits() const;
    int getUrgency() const;
};

#endif
