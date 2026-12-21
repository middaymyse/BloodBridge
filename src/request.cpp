#include "request.h"

Request::Request()
{
    requestId = 0;
    units = 0;
    urgency = 1;
}

Request::Request(int requestId, QString patientName,
                 QString bloodGroup, QString hospital,
                 int units, int urgency)
{
    this->requestId = requestId;
    this->patientName = patientName;
    this->bloodGroup = bloodGroup;
    this->hospital = hospital;
    this->units = units;
    this->urgency = urgency;
}

int Request::getRequestId() const
{
    return requestId;
}

QString Request::getPatientName() const
{
    return patientName;
}

QString Request::getBloodGroup() const
{
    return bloodGroup;
}

QString Request::getHospital() const
{
    return hospital;
}

int Request::getUnits() const
{
    return units;
}

int Request::getUrgency() const
{
    return urgency;
}
