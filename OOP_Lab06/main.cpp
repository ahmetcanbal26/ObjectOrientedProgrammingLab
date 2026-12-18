#include <iostream>
#include <iomanip>
#include <string>

#include "Employee.h"

bool assertEqualInt(int actual, int expected, const char* name, int testNo) {
    if (actual == expected) {
        std::cout << "Passed Test " << testNo << " (" << name << ")\n";
        return true;
    }
    std::cout << "Failed Test " << testNo << " (" << name << ") "
        << "Expected " << expected << " but got " << actual << "\n";
    return false;
}

bool assertEqualString(const std::string& actual, const std::string& expected, const char* name, int testNo) {
    if (actual == expected) {
        std::cout << "Passed Test " << testNo << " (" << name << ")\n";
        return true;
    }
    std::cout << "Failed Test " << testNo << " (" << name << ") "
        << "Expected \"" << expected << "\" but got \"" << actual << "\"\n";
    return false;
}

bool assertNear(double actual, double expected, double eps, const char* name, int testNo) {
    double diff = actual - expected;
    if (diff < 0) {
        diff = -diff;
    }
    if (diff <= eps) {
        std::cout << "Passed Test " << testNo << " (" << name << ")\n";
        return true;
    }
    std::cout << "Failed Test " << testNo << " (" << name << ") "
        << "Expected " << expected << " but got " << actual << "\n";
    return false;
}

double salaryOf(Employee& employee) {
    return employee.salary();
}

int leaveOf(Employee& employee) {
    return employee.leaveDays();
}

int main() {
    std::cout << std::fixed << std::setprecision(2);
    int t = 1;
    int passed = 0;
    const double EPS = 1e-6;

    std::string name1 = "Ayse";
    std::string name2 = "Mehmet";
    std::string name3 = "Zeynep";
    std::string name4 = "Can";
    HourlyEmployee hourly(name1, 160);
    ShiftLeader leader(name2, 150);
    Consultant consultant(name3, 40, 1500.0);
    HourlyEmployee hourly2(name4, 80);

    std::cout << "--- Kurucular ve get fonksiyonlari ---\n";
    passed += assertEqualString(hourly.getName(), "Ayse", "hourly.getName()", t++);
    passed += assertEqualInt(hourly.getHours(), 160, "hourly.getHours()", t++);
    passed += assertEqualString(leader.getName(), "Mehmet", "leader.getName()", t++);
    passed += assertEqualInt(leader.getHours(), 150, "leader.getHours()", t++);
    passed += assertEqualString(consultant.getName(), "Zeynep", "consultant.getName()", t++);
    passed += assertEqualInt(consultant.getHours(), 40, "consultant.getHours()", t++);
    passed += assertNear(consultant.getTravelCost(), 1500.0, EPS, "consultant.getTravelCost()", t++);

    std::cout << "\n--- salary() ---\n";
    passed += assertNear(hourly.salary(), 32000.0, EPS, "hourly.salary()", t++);
    passed += assertNear(hourly2.salary(), 16000.0, EPS, "hourly2.salary()", t++);
    passed += assertNear(leader.salary(), 35000.0, EPS, "leader.salary()", t++);
    passed += assertNear(consultant.salary(), 21500.0, EPS, "consultant.salary()", t++);

    std::cout << "\n--- leaveDays() ---\n";
    passed += assertEqualInt(hourly.leaveDays(), 14, "hourly.leaveDays()", t++);
    passed += assertEqualInt(leader.leaveDays(), 20, "leader.leaveDays()", t++);
    passed += assertEqualInt(consultant.leaveDays(), 0, "consultant.leaveDays()", t++);

    std::cout << "\n--- Taban sinif isaretcisi (Employee*) ile ---\n";
    Employee* pHourly = &hourly;
    Employee* pLeader = &leader;
    Employee* pConsultant = &consultant;
    passed += assertEqualString(pLeader->getName(), "Mehmet", "pLeader->getName()", t++);
    passed += assertNear(pHourly->salary(), 32000.0, EPS, "pHourly->salary()", t++);
    passed += assertNear(pLeader->salary(), 35000.0, EPS, "pLeader->salary()", t++);
    passed += assertNear(pConsultant->salary(), 21500.0, EPS, "pConsultant->salary()", t++);
    passed += assertEqualInt(pHourly->leaveDays(), 14, "pHourly->leaveDays()", t++);
    passed += assertEqualInt(pLeader->leaveDays(), 20, "pLeader->leaveDays()", t++);
    passed += assertEqualInt(pConsultant->leaveDays(), 0, "pConsultant->leaveDays()", t++);

    std::cout << "\n--- Ara sinif isaretcisi (HourlyEmployee*) ile ---\n";
    HourlyEmployee* pMiddle = &leader;
    passed += assertNear(pMiddle->salary(), 35000.0, EPS, "pMiddle->salary()", t++);
    passed += assertEqualInt(pMiddle->leaveDays(), 20, "pMiddle->leaveDays()", t++);

    std::cout << "\n--- Taban sinif referansi (Employee&) ile ---\n";
    passed += assertNear(salaryOf(consultant), 21500.0, EPS, "salaryOf(consultant)", t++);
    passed += assertEqualInt(leaveOf(leader), 20, "leaveOf(leader)", t++);

    std::cout << "\n--- totalSalary ve mostLeave ---\n";
    Employee* staff1[] = { &hourly, &leader, &consultant };
    Employee* staff2[] = { &consultant, &hourly, &hourly2 };
    passed += assertNear(totalSalary(staff1, 3), 88500.0, EPS, "totalSalary(staff1, 3)", t++);
    passed += assertNear(totalSalary(staff1, 1), 32000.0, EPS, "totalSalary(staff1, 1)", t++);
    passed += assertNear(totalSalary(staff2, 3), 69500.0, EPS, "totalSalary(staff2, 3)", t++);
    passed += assertEqualString(mostLeave(staff1, 3)->getName(), "Mehmet", "mostLeave(staff1, 3)->getName()", t++);
    passed += assertEqualString(mostLeave(staff2, 3)->getName(), "Ayse", "mostLeave(staff2, 3)->getName() - esitlikte ilki", t++);

    int total = t - 1;
    std::cout << "\nSonuc: " << passed << " / " << total << " test gecti.\n";
    if (passed == total) {
        std::cout << "Tebrikler, tum testler gecti!\n";
    }
    return 0;
}
