#include "Company.h"
#include <iostream>
#include <sstream>

namespace {
    const string gameSizes[] = { "소형", "중형", "대형" };
    const int developmentTargets[] = { 210, 280, 360 };
    const int baseRevenues[] = { 1000, 2000, 3500 };

    int calculateGenreBonus(int genre, int size) {
        // 규모 번호는 소형 1, 중형 2, 대형 3이다.
        if (genre == 1) return 150 * size;
        if (genre == 3) return 300 * size;
        return 0;
    }

    string genreBonusList(int genre) {
        return "+" + to_string(calculateGenreBonus(genre, 1))
               + " / +" + to_string(calculateGenreBonus(genre, 2))
               + " / +" + to_string(calculateGenreBonus(genre, 3)) + "만원";
    }

    // 한 줄 전체를 받아 숫자인지 확인하므로 잘못된 입력으로 메뉴가 멈추지 않음
    int readNumber(const string& prompt, int minimum, int maximum) {
        while (true) {
            printCentered(prompt, false);
            string line;
            if (!getline(cin, line)) return -1;
            stringstream input(line);
            int value;
            char extra;
            if (input >> value && !(input >> extra) && value >= minimum && value <= maximum) {
                return value;
            }
            printFeedback(to_string(minimum) + "~" + to_string(maximum)
                          + " 사이의 숫자를 입력해 주세요.", true);
        }
    }

    string readName() {
        while (true) {
            printCentered("직원 이름 (0은 메인 메뉴): ", false);
            string name;
            if (!getline(cin, name)) return "";
            size_t first = name.find_first_not_of(" \t");
            if (first != string::npos) {
                size_t last = name.find_last_not_of(" \t");
                return name.substr(first, last - first + 1);
            }
            printFeedback("직원 이름을 입력해 주세요.", true);
        }
    }

    string developmentBar(int progress, int target) {
        int percent = progress * 100 / target;
        int filled = percent / 10;
        return "[" + string(filled, '#') + string(10 - filled, '-') + "] " + to_string(percent) + "%";
    }
}

Company::Company()
    : workers(new Employee*[MAX_WORKERS]), workerCount(0), money(3000), month(1),
      releasedGames(0), releasedMediumOrLarge(false), deadlineExpired(false),
      hasGame(false), genre(0), size(0), progress(0), target(0), baseRevenue(0) {
    // 배열을 만든 직후 모든 칸을 빈 상태로 초기화
    for (int i = 0; i < MAX_WORKERS; ++i) {
        workers[i] = nullptr;
    }
}

Company::~Company() {
    // 직원 객체를 먼저 지우고, 직원 주소를 담았던 배열도 지움
    for (int i = 0; i < workerCount; ++i) {
        delete workers[i];
    }
    delete[] workers;
}

bool Company::isBankrupt() const {
    return money <= 0;
}

bool Company::hasWon() const {
    return releasedGames >= RELEASE_GOAL && releasedMediumOrLarge;
}

int Company::monthlyExpense() const {
    int expense = 50; // 고정 운영비
    for (int i = 0; i < workerCount; ++i) {
        expense += workers[i]->getSalary();
    }
    return expense;
}

int Company::monthlyWork(int selectedGenre) const {
    int workTotal = 0;
    for (int i = 0; i < workerCount; ++i) {
        workTotal += workers[i]->work();
        if (selectedGenre == 1) workTotal += workers[i]->actionWorkBonus();
    }
    if (selectedGenre == 2) workTotal += 10;
    return workTotal;
}

void Company::clearGame() {
    hasGame = false;
    genre = 0;
    size = 0;
    progress = 0;
    target = 0;
    baseRevenue = 0;
}

string Company::genreName() const {
    if (genre == 1) return "액션";
    if (genre == 2) return "퍼즐";
    if (genre == 3) return "RPG";
    return "없음";
}

string Company::sizeName() const {
    if (size < 1 || size > 3) return "없음";
    return gameSizes[size - 1];
}

void Company::showStatus() const {
    printPanelBorder();
    if (month <= MAX_MONTHS) {
        printPanelRow("회사 운영  /  " + to_string(month) + "개월 차");
    } else {
        printPanelRow("회사 운영  /  " + to_string(MAX_MONTHS) + "개월 진행 완료");
    }
    printPanelBorder();
    printPanelRow("자본금: " + to_string(money) + "만원");
    printPanelRow("남은 월 진행: " + to_string(MAX_MONTHS - month + 1) + "회");
    printPanelRow("직원: " + to_string(workerCount) + "/" + to_string(MAX_WORKERS) + "명");
    printPanelRow("월 운영비: 50만원  /  월 급여: " + to_string(monthlyExpense() - 50) + "만원");
    printPanelBorder();
    cout << '\n';
    printPanelBorder();
    printPanelRow("게임 개발  /  출시 " + to_string(releasedGames) + "개");
    printPanelBorder();
    printPanelRow("출시 목표: " + to_string(RELEASE_GOAL) + "개 이상");
    printPanelRow(releasedMediumOrLarge ? "중형 이상 1개 출시: 완료" : "중형 이상 1개 출시: 미완료");
    printPanelRow("월 개발량: " + to_string(monthlyWork(genre)));
    if (hasGame) {
        printPanelRow("개발 중: " + genreName() + " / " + sizeName() + " ("
                      + to_string(progress) + "/" + to_string(target) + ")");
        printPanelRow(developmentBar(progress, target));
    } else {
        printPanelRow("개발 중인 게임: 없음");
    }
    printPanelBorder();
}

void Company::showWorkers() const {
    printPanelBorder();
    printPanelRow("현재 직원  /  " + to_string(workerCount) + "/" + to_string(MAX_WORKERS) + "명");
    printPanelBorder();
    if (workerCount == 0) {
        printPanelRow("아직 채용한 직원이 없어요.");
    }
    for (int i = 0; i < workerCount; ++i) {
        const Employee* worker = workers[i];
        printPanelRow(to_string(i + 1) + ". " + worker->getName() + " / " + worker->getJobName());
        printPanelRow("   월급 " + to_string(worker->getSalary()) + "만원  /  개발량 +"
                      + to_string(worker->work()));
    }
    printPanelBorder();
    cout << '\n';
}

bool Company::hireWorker() {
    if (workerCount >= MAX_WORKERS) {
        printFeedback("직원은 최대 5명까지 채용할 수 있어요.", true);
        return true;
    }
    while (true) {
        showWorkers();
        string name = readName();
        if (name.empty() || name == "0") return false;
        for (int i = 0; i < workerCount; ++i) {
            if (workers[i]->getName() == name) {
                printFeedback("같은 이름의 직원이 이미 있어요.", true);
                return true;
            }
        }

        cout << '\n';
        printPanelBorder();
        printPanelRow("직업 선택");
        printPanelBorder();
        printPanelRow("1. 프로그래머  /  월급 200만원  /  개발량 +25");
        printPanelRow("2. 디자이너    /  월급 180만원  /  개발량 +15");
        printPanelRow("0. 이름 입력으로 돌아가기");
        printPanelBorder();
        int job = readNumber("선택: ", 0, 2);
        if (job == -1) return false;
        if (job == 0) {
            redrawSetupScreen("직원 채용", money);
            continue;
        }

        if (job == 1) workers[workerCount] = new Programmer(name);
        else workers[workerCount] = new Designer(name);
        ++workerCount;
        printFeedback(name + " 직원을 채용했어요.");
        printCentered("월급은 한 달 진행 때 지출됩니다.");
        return true;
    }
}

bool Company::fireWorker() {
    if (workerCount == 0) {
        printFeedback("해고할 직원이 없어요.", true);
        return true;
    }
    showWorkers();
    int index = readNumber("해고할 직원 번호 (0은 메인 메뉴): ", 0, workerCount);
    if (index <= 0) return false;

    --index;
    string name = workers[index]->getName();
    delete workers[index];
    for (int i = index; i < workerCount - 1; ++i) {
        workers[i] = workers[i + 1];
    }
    --workerCount;
    workers[workerCount] = nullptr;
    printFeedback(name + " 직원을 해고했어요.");
    return true;
}

bool Company::startGame() {
    if (month > MAX_MONTHS) {
        printFeedback("남은 개발 기간이 없어 새 게임을 시작할 수 없어요.", true);
        return true;
    }
    if (hasGame) {
        printFeedback("개발 중인 게임을 먼저 출시해 주세요.", true);
        return true;
    }
    if (hasWon()) {
        printFeedback("이미 목표를 달성했어요.", true);
        return true;
    }

    while (true) {
        printPanelBorder();
        printPanelRow("장르 선택  /  보너스: 소형·중형·대형 순");
        printPanelBorder();
        printPanelRow("1. 액션  /  " + genreBonusList(1));
        printPanelRow("   디자이너 1명당 월 개발량 +10");
        printPanelRow("2. 퍼즐  /  매월 개발량 +10");
        printPanelRow("3. RPG   /  " + genreBonusList(3));
        printPanelRow("0. 메인 메뉴로 돌아가기");
        printPanelBorder();
        int selectedGenre = readNumber("선택: ", 0, 3);
        if (selectedGenre <= 0) return false;

        cout << '\n';
        printPanelBorder();
        printPanelRow("규모 선택  /  예상 수익과 비용");
        printPanelBorder();
        int workPerMonth = monthlyWork(selectedGenre);
        int expense = monthlyExpense();
        int remainingMonths = MAX_MONTHS - month + 1;
        printPanelRow("현재 직원 기준  /  월 지출 " + to_string(expense) + "만원");
        for (int i = 0; i < 3; ++i) {
            int expectedRevenue = baseRevenues[i] + calculateGenreBonus(selectedGenre, i + 1);
            printPanelRow(to_string(i + 1) + ". " + gameSizes[i] + "  /  목표 "
                          + to_string(developmentTargets[i]) + "  /  수익 "
                          + to_string(expectedRevenue) + "만원");
            if (workPerMonth > 0) {
                // 목표를 넘기는 마지막 달까지 비용을 낸다.
                int monthsNeeded = (developmentTargets[i] + workPerMonth - 1) / workPerMonth;
                int estimatedCost = monthsNeeded * expense;
                printPanelRow("   예상 " + to_string(monthsNeeded) + "개월  /  비용 "
                              + to_string(estimatedCost) + "만원");
                string warning;
                if (estimatedCost >= money) warning += " 자금 부족";
                if (monthsNeeded > remainingMonths) warning += " 기한 부족";
                if (!warning.empty()) printPanelRow("   주의:" + warning);
            }
        }
        if (workPerMonth == 0) printPanelRow("현재 월 개발량 0: 직원 채용이 필요해요.");
        printPanelRow("0. 장르 선택으로 돌아가기");
        printPanelBorder();
        int selectedSize = readNumber("선택: ", 0, 3);
        if (selectedSize == -1) return false;
        if (selectedSize == 0) {
            redrawSetupScreen("새 게임 개발 시작", money);
            continue;
        }

        // 장르와 규모를 모두 선택한 뒤에만 개발 상태를 바꾼다.
        genre = selectedGenre;
        size = selectedSize;
        target = developmentTargets[size - 1];
        baseRevenue = baseRevenues[size - 1];
        progress = 0;
        hasGame = true;
        printFeedback(genreName() + " / " + sizeName() + " 게임 개발을 시작했어요.");
        printCentered("한 달을 진행하면 개발도가 올라갑니다.");
        return true;
    }
}

bool Company::cancelGame() {
    if (!hasGame) {
        printFeedback("취소할 게임이 없어요.", true);
        return true;
    }

    printPanelBorder();
    printPanelRow("개발 중인 게임: " + genreName() + " / " + sizeName());
    printPanelRow("취소하면 진행도는 사라져요.");
    printPanelRow("이미 쓴 비용과 기간은 돌아오지 않아요.");
    printPanelBorder();
    printPanelRow("1. 개발 취소");
    printPanelRow("0. 메인 메뉴로 돌아가기");
    printPanelBorder();
    if (readNumber("선택: ", 0, 1) != 1) return false;

    clearGame();
    printFeedback("개발을 취소했어요.");
    return true;
}

void Company::passMonth() {
    if (hasGame && progress >= target) {
        printCashBadge(money);
        printFeedback("출시 대기 중이에요. 7번에서 게임을 출시해 주세요.", true);
        printCentered("이번에는 비용이나 시간이 소모되지 않았어요.");
        return;
    }

    // 마지막 달에 완성한 게임도 출시할 수 있도록, 다음 월 진행 때 종료한다.
    if (month > MAX_MONTHS) {
        deadlineExpired = true;
        printFeedback(to_string(MAX_MONTHS) + "개월 안에 출시 목표를 달성하지 못했어요.", true);
        return;
    }

    int expense = monthlyExpense();
    money -= expense;
    printPanelBorder();
    printPanelRow(to_string(month) + "개월 차 운영 결과");
    printPanelBorder();
    printPanelRow("운영비와 급여: -" + to_string(expense) + "만원");
    printPanelRow("남은 자본금: " + to_string(money) + "만원");
    printPanelRow("남은 월 진행: " + to_string(MAX_MONTHS - month) + "회");

    // 게임을 시작하기 전에는 비용만 내고, 진행도는 바꾸지 않음
    if (hasGame) {
        int oldProgress = progress;
        progress += monthlyWork(genre);
        if (progress > target) progress = target;
        printPanelRow("이번 달 개발량: +" + to_string(progress - oldProgress));
        printPanelRow("개발도: " + to_string(progress) + "/" + to_string(target));
        printPanelRow(developmentBar(progress, target));
    } else {
        printPanelRow("개발 중인 게임: 없음");
    }
    printPanelBorder();

    ++month;
    if (isBankrupt()) {
        printFeedback("자본금이 0만원 이하가 되어 파산했어요.", true);
    } else {
        if (hasGame && progress == target) {
            printFeedback("개발 완료! 메뉴에서 게임을 출시해 주세요.");
        }
        if (month > MAX_MONTHS) {
            printFeedback("월 진행 횟수를 모두 썼어요.", true);
            if (hasGame && progress == target) {
                printCentered("완성된 게임은 지금 출시할 수 있어요.");
            } else {
                printCentered("다시 한 달 진행을 선택하면 기한 초과로 종료돼요.");
            }
        }
    }
}

void Company::releaseGame() {
    if (!hasGame) {
        printCashBadge(money);
        printFeedback("먼저 새 게임 개발을 시작해 주세요.", true);
        return;
    }
    if (progress < target) {
        printCashBadge(money);
        printFeedback("아직 개발이 끝나지 않았어요.", true);
        printPanelBorder();
        printPanelRow("개발도: " + to_string(progress) + "/" + to_string(target));
        printPanelRow(developmentBar(progress, target));
        printPanelBorder();
        return;
    }

    int genreBonus = calculateGenreBonus(genre, size);
    int revenue = baseRevenue + genreBonus;
    money += revenue;
    ++releasedGames;
    if (size >= 2) releasedMediumOrLarge = true;
    printPanelBorder();
    printPanelRow(genreName() + " / " + sizeName() + " 출시 결과");
    printPanelBorder();
    printPanelRow("기본 수익: +" + to_string(baseRevenue) + "만원");
    printPanelRow("장르 보너스: +" + to_string(genreBonus) + "만원");
    printPanelRow("출시 수익: +" + to_string(revenue) + "만원");
    printPanelRow("현재 자본금: " + to_string(money) + "만원");
    printPanelRow("출시한 게임: " + to_string(releasedGames) + "개");
    printPanelRow(releasedMediumOrLarge ? "중형 이상 1개 출시: 완료" : "중형 이상 1개 출시: 미완료");
    printPanelBorder();
    printFeedback("게임을 출시했어요!");
    clearGame();
    if (hasWon()) {
        printFeedback("승리! 게임 출시 목표를 모두 달성했어요.");
    } else if (releasedGames >= RELEASE_GOAL) {
        printFeedback("중형 이상 게임을 1개 출시해야 승리해요.", true);
    }
}

int Company::getMoney() const {
    return money;
}

bool Company::isGameOver() const {
    return isBankrupt() || deadlineExpired || hasWon();
}
