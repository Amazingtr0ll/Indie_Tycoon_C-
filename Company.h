#pragma once
#include "Employee.h"

using namespace std;

// 한 줄을 가운데에 출력한다. 입력 안내는 false를 넘기면 줄을 바꾸지 않는다.
void printCentered(const string& text, bool newLine = true);
void printCashBadge(int amount);
void printPanelBorder();
void printPanelRow(const string& text);
void printFeedback(const string& text, bool warning = false);
void redrawSetupScreen(const string& title, int amount);

// 회사 운영과 게임 개발 진행을 관리하는 클래스
class Company {
private:
    static const int MAX_WORKERS = 5;
    Employee** workers; // 직원 주소를 담는 동적 배열
    int workerCount;
    int money;          // 단위: 만원
    int month;
    int releasedGames;
    bool releasedMediumOrLarge;
    bool deadlineExpired;

    bool hasGame;
    int genre;          // 1 액션, 2 퍼즐, 3 RPG
    int size;           // 1 소형, 2 중형, 3 대형
    int progress;
    int target;
    int baseRevenue;

    bool isBankrupt() const;
    bool hasWon() const;
    int monthlyExpense() const;
    int monthlyWork(int selectedGenre) const;
    void clearGame();
    string genreName() const;
    string sizeName() const;

public:
    static const int MAX_MONTHS = 12;
    static const int RELEASE_GOAL = 3;

    Company();
    ~Company();

    void showStatus() const;
    void showWorkers() const;
    // 취소하면 false를 돌려주고 바로 메인 메뉴로 돌아간다.
    bool hireWorker();
    bool fireWorker();
    bool startGame();
    bool cancelGame();
    void passMonth();
    void releaseGame();
    int getMoney() const;
    bool isGameOver() const;
};
