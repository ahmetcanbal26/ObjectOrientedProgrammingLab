#ifndef EMPLOYEE_H
#define EMPLOYEE_H

#include <string>
using namespace std;

class Employee {
private:
    string name;
    int hours;

public:
    Employee(string name, int hours);
    virtual ~Employee();

    string getName() const;
    int getHours() const;

    virtual double salary() const = 0;
    virtual int leaveDays() const;
};

class HourlyEmployee : public Employee {
public:
    HourlyEmployee(string name, int hours);

    double salary() const override;
};

class ShiftLeader : public HourlyEmployee {
public:
    ShiftLeader(string name, int hours);

    double salary() const override;
    int leaveDays() const override;
};

class Consultant : public Employee {
private:
    double travelCost;

public:
    Consultant(string name, int hours, double travelCost);

    double getTravelCost() const;
    double salary() const override;
    int leaveDays() const override;
};

double totalSalary(Employee* staff[], int count);
Employee* mostLeave(Employee* staff[], int count);

#endif