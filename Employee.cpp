#include "Employee.h"

Employee::Employee(const string& employeeName) : name(employeeName) {}
Employee::~Employee() = default;

string Employee::getName() const {
    return name;
}

int Employee::actionWorkBonus() const {
    return 0;
}

Programmer::Programmer(const string& employeeName) : Employee(employeeName) {}

int Programmer::getSalary() const {
    return 200;
}

int Programmer::work() const {
    return 25;
}

string Programmer::getJobName() const {
    return "프로그래머";
}

Designer::Designer(const string& employeeName) : Employee(employeeName) {}

int Designer::getSalary() const {
    return 180;
}

int Designer::work() const {
    return 15;
}

int Designer::actionWorkBonus() const {
    return 10;
}

string Designer::getJobName() const {
    return "디자이너";
}
