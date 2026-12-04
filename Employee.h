#pragma once
#include <string>

using namespace std;

// 모든 직원이 공통으로 가지는 정보와 기능을 모은 부모 클래스
class Employee {
protected:
    string name;

public:
    Employee(const string& employeeName);
    virtual ~Employee();

    string getName() const;
    virtual int getSalary() const = 0;
    virtual int work() const = 0;
    virtual int actionWorkBonus() const;
    virtual string getJobName() const = 0;
};

// 프로그래머는 월급 200만원, 개발량 25를 담당
class Programmer : public Employee {
public:
    Programmer(const string& employeeName);
    int getSalary() const override;
    int work() const override;
    string getJobName() const override;
};

// 디자이너는 월급 180만원, 개발량 15를 담당
class Designer : public Employee {
public:
    Designer(const string& employeeName);
    int getSalary() const override;
    int work() const override;
    int actionWorkBonus() const override;
    string getJobName() const override;
};
