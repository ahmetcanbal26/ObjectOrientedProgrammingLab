#include "Employee.h"

Employee::Employee(string name, int hours) {
    this->name = name;
    this->hours = hours;
}
Employee::~Employee() {
}
string Employee::getName() const {
    return name;
}
int Employee::getHours() const {
    return hours;
}
int Employee::leaveDays() const {
    return 14;
}
HourlyEmployee::HourlyEmployee(string name, int hours)
    : Employee(name, hours) {
}
double HourlyEmployee::salary() const {
    return 200.0 * getHours();
}
ShiftLeader::ShiftLeader(string name, int hours)
    : HourlyEmployee(name, hours) {
}
double ShiftLeader::salary() const {
    return HourlyEmployee::salary() + 5000.0;
}
int ShiftLeader::leaveDays() const {
    return 20;
}
Consultant::Consultant(string name, int hours, double travelCost)
    : Employee(name, hours) {
    this->travelCost = travelCost;
}
double Consultant::getTravelCost() const {
    return travelCost;
}

double Consultant::salary() const {
    return 500.0 * getHours() + travelCost;
}

int Consultant::leaveDays() const {
    return 0;
}
double totalSalary(Employee* staff[], int count) {
    double total = 0;

    for (int i = 0; i < count; i++) {
        total += staff[i]->salary();
    }
    return total;
}
Employee* mostLeave(Employee* staff[], int count) {
    if (count <= 0) {
        return nullptr;
    }
    Employee* best = staff[0];

    for (int i = 1; i < count; i++) {
        if (staff[i]->leaveDays() > best->leaveDays()) {
            best = staff[i];
        }
    }

    return best;
}