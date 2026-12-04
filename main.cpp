#include <windows.h>
#include "Company.h"
#include <iostream>
#include <sstream>

using namespace std;

namespace {
    const int cashRows = 2; // 자금 표시와 그 아래 한 줄 여백
    const int actionRows = 20;
    const int cancelChoice = 8;
    const int helpChoice = 9;
    const int menuColumnWidth = 27;
    const int panelWidth = 52; // 테두리 사이에 들어가는 칸 수
    const int textDelayMs = 45; // 타이틀과 결과 창이 한 줄씩 나오는 간격

    // 한글은 화면에서 보통 두 칸을 차지하므로 UTF-8 글자 폭을 간단히 계산
    int getDisplayWidth(const string& text) {
        int width = 0;
        for (size_t i = 0; i < text.size();) {
            unsigned char first = static_cast<unsigned char>(text[i]);
            if (first < 0x80) {
                ++width;
                ++i;
            } else if ((first & 0xF0) == 0xE0 && i + 2 < text.size()) {
                width += 2;
                i += 3;
            } else if ((first & 0xE0) == 0xC0 && i + 1 < text.size()) {
                ++width;
                i += 2;
            } else if ((first & 0xF8) == 0xF0 && i + 3 < text.size()) {
                width += 2;
                i += 4;
            } else {
                ++width;
                ++i;
            }
        }
        return width;
    }

    int getConsoleWidth() {
        CONSOLE_SCREEN_BUFFER_INFO info;
        HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
        if (GetConsoleScreenBufferInfo(console, &info)) {
            return info.srWindow.Right - info.srWindow.Left + 1;
        }
        return 120; // 터미널 폭을 알아내지 못하면 사용할 기본 폭
    }

    int getMenuRows() {
        if (getConsoleWidth() > 2 * menuColumnWidth + 3) return 11;
        return 12; // 한 열 메뉴는 아래쪽 선택지도 따로 표시한다.
    }

    int getTopPadding(int screenRows) {
        CONSOLE_SCREEN_BUFFER_INFO info;
        HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
        if (!GetConsoleScreenBufferInfo(console, &info)) return 0;

        int height = info.srWindow.Bottom - info.srWindow.Top + 1;
        int cursorRow = info.dwCursorPosition.Y - info.srWindow.Top;
        int padding = (height - screenRows) / 2 - cursorRow;
        if (padding < 0) padding = 0;
        return padding;
    }

    // Windows 터미널에서 글자색 변경과 화면 지우기 명령을 보낸다.
    bool writeConsoleEffect(const char* effect) {
        HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
        DWORD mode;
        if (GetConsoleMode(console, &mode)
            && SetConsoleMode(console, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING)) {
            cout << effect << flush;
            SetConsoleMode(console, mode);
            return true;
        }
        return false;
    }

    void clearScreen() {
        if (!writeConsoleEffect("\x1b[2J\x1b[H")) cout << '\n';
    }

    void waitForText() {
        DWORD mode;
        if (!GetConsoleMode(GetStdHandle(STD_OUTPUT_HANDLE), &mode)) return;
        cout << flush; // 방금 쓴 줄을 먼저 화면에 표시한다.
        Sleep(textDelayMs);
    }

    void printScreenTitle(const string& title) {
        writeConsoleEffect("\x1b[93m");
        printCentered("[ " + title + " ]");
        writeConsoleEffect("\x1b[39m");
        cout << '\n';
        waitForText();
    }

    bool waitForEnter(const string& message) {
        cout << '\n';
        writeConsoleEffect("\x1b[96m");
        printCentered(message, false);
        writeConsoleEffect("\x1b[39m");
        string line;
        if (!getline(cin, line)) return false;
        return true;
    }

    int readMenuChoice() {
        while (true) {
            printCentered("메뉴 선택: ", false);
            string line;
            if (!getline(cin, line)) return -1;
            stringstream input(line);
            int choice;
            char extra;
            if (input >> choice && !(input >> extra) && choice >= 0 && choice <= helpChoice) {
                return choice;
            }
            printCentered("0부터 " + to_string(helpChoice) + " 사이의 메뉴 번호를 입력해 주세요.");
        }
    }

    void printWideTitle(const string& padding) {
        // padding은 가운데에 놓기 위해 앞에 붙이는 공백이다.
        cout << padding << " ___  ________   ________  ___  _______           _________    ___    ___ ________  ________  ________  ________" << endl;
        waitForText();
        cout << padding << "|\\  \\|\\   ___  \\|\\   ___ \\|\\  \\|\\  ___ \\         |\\___   ___\\ |\\  \\  /  /|\\   ____\\|\\   __  \\|\\   __  \\|\\   ___  \\" << endl;
        waitForText();
        cout << padding << "\\ \\  \\ \\  \\\\ \\  \\ \\  \\_|\\ \\ \\  \\ \\   __/|        \\|___ \\  \\_| \\ \\  \\/  / | \\  \\___|\\ \\  \\|\\  \\ \\  \\|\\  \\ \\  \\\\ \\  \\" << endl;
        waitForText();
        cout << padding << " \\ \\  \\ \\  \\\\ \\  \\ \\  \\ \\\\ \\ \\  \\ \\  \\_|/__           \\ \\  \\   \\ \\    / / \\ \\  \\    \\ \\  \\\\\\  \\ \\  \\\\\\  \\ \\  \\\\ \\  \\" << endl;
        waitForText();
        cout << padding << "  \\ \\  \\ \\  \\\\ \\  \\ \\  \\_\\\\ \\ \\  \\ \\  \\_|\\ \\           \\ \\  \\   \\/  /  /   \\ \\  \\____\\ \\  \\\\\\  \\ \\  \\\\\\  \\ \\  \\\\ \\  \\" << endl;
        waitForText();
        cout << padding << "   \\ \\__\\ \\__\\\\ \\__\\ \\_______\\ \\__\\ \\_______\\           \\ \\__\\__/  / /      \\ \\_______\\ \\_______\\ \\_______\\ \\__\\\\ \\__\\" << endl;
        waitForText();
        cout << padding << "    \\|__|\\|__| \\|__|\\|_______|\\|__|\\|_______|            \\|__|\\___/ /        \\|_______|\\|_______|\\|_______|\\|__| \\|__|" << endl;
        waitForText();
        cout << padding << "                                                             \\|___|/" << endl;
        waitForText();
    }

    void printCompactTitle(const string& padding) {
        cout << padding << "##### #   # ####  ##### #####     ##### #   #  ####  ###   ###  #   #" << endl;
        waitForText();
        cout << padding << "  #   ##  # #   #   #   #           #    # #  #     #   # #   # ##  #" << endl;
        waitForText();
        cout << padding << "  #   # # # #   #   #   ####        #     #   #     #   # #   # # # #" << endl;
        waitForText();
        cout << padding << "  #   #  ## #   #   #   #           #     #   #     #   # #   # #  ##" << endl;
        waitForText();
        cout << padding << "##### #   # ####  ##### #####       #     #    ####  ###   ###  #   #" << endl;
        waitForText();
    }

    void showOpeningTitle() {
        // 모든 줄에 같은 여백을 줘서 아스키 아트 모양을 유지한다.
        const int titleWidth = 118;
        const int compactTitleWidth = 69;
        const int subtitleRows = 4; // 부제 한 줄과 빈 줄 세 개
        int consoleWidth = getConsoleWidth();

        int titleRows = 1;
        if (consoleWidth > titleWidth) titleRows = 8;
        else if (consoleWidth > compactTitleWidth) titleRows = 5;
        cout << string(getTopPadding(titleRows + subtitleRows + getMenuRows()), '\n');

        writeConsoleEffect("\x1b[93m"); // 타이틀은 밝은 금색
        if (consoleWidth > titleWidth) {
            string padding((consoleWidth - titleWidth) / 2, ' ');
            printWideTitle(padding);
        } else if (consoleWidth > compactTitleWidth) {
            string padding((consoleWidth - compactTitleWidth) / 2, ' ');
            printCompactTitle(padding);
        } else {
            printCentered("INDIE TYCOON");
        }
        writeConsoleEffect("\x1b[39m");
        cout << '\n';
        printCentered("방구석 게임 스튜디오");
        cout << "\n\n";
    }

    string menuCell(const string& text) {
        string cell = "  " + text;
        int spaces = menuColumnWidth - getDisplayWidth(cell);
        if (spaces > 0) cell += string(spaces, ' ');
        return cell;
    }

    void printMenuRow(const string& left, const string& right) {
        printCentered("|" + menuCell(left) + "|" + menuCell(right) + "|");
    }

    void showMenu() {
        const string options[] = {
            "1. 회사 현황", "2. 직원 채용", "3. 직원 목록", "4. 직원 해고",
            "5. 새 게임 개발 시작", "6. 한 달 진행", "7. 게임 출시"
        };
        string help = to_string(helpChoice) + ". 게임 설명";
        string cancel = to_string(cancelChoice) + ". 개발 취소";

        writeConsoleEffect("\x1b[96m"); // 메뉴 제목과 테두리는 청록색
        printCentered("[ 메인 메뉴 ]");
        if (getConsoleWidth() > 2 * menuColumnWidth + 3) {
            string edge(menuColumnWidth, '-');
            string border = "+" + edge + "+" + edge + "+";
            printCentered(border);
            printMenuRow("회사 운영", "게임 개발");
            printCentered(border);
            writeConsoleEffect("\x1b[39m");
            printMenuRow(options[0], options[4]);
            printMenuRow(options[1], options[5]);
            printMenuRow(options[2], options[6]);
            printMenuRow(options[3], cancel);
            writeConsoleEffect("\x1b[96m");
            printCentered(border);
            writeConsoleEffect("\x1b[39m");
            printCentered(help + "        0. 게임 종료");
        } else {
            // 좁은 창에서는 메뉴를 한 줄에 하나씩 보여 준다.
            writeConsoleEffect("\x1b[39m");
            for (int i = 0; i < 7; ++i) {
                printCentered(options[i]);
            }
            printCentered(cancel);
            printCentered(help);
            printCentered("0. 게임 종료");
        }
    }

    void showGameGuide() {
        printScreenTitle("게임 설명");
        printPanelBorder();
        printPanelRow("승리와 파산 조건");
        printPanelBorder();
        printPanelRow(to_string(Company::MAX_MONTHS) + "개월 안에 게임 "
                      + to_string(Company::RELEASE_GOAL) + "개 이상 출시");
        printPanelRow("중형 또는 대형 게임을 1개 이상 포함");
        printPanelRow("마지막 달에 완성한 게임도 출시 가능");
        printPanelRow("그다음 달로 넘어가려 하면 기한 초과");
        printPanelRow("자본금이 0만원 이하면 파산");
        printPanelBorder();
        cout << '\n';
        printPanelBorder();
        printPanelRow("진행 방법");
        printPanelBorder();
        printPanelRow("2. 직원 채용 -> 5. 새 게임 개발 시작");
        printPanelRow("6. 한 달 진행 -> 개발 완료 후 7. 게임 출시");
        printPanelRow("초기 자본금: 3,000만원");
        printPanelRow("매달 운영비 50만원과 직원 급여 지출");
        printPanelRow("한 번에 게임 1개 개발 / 직원 최대 5명");
        printPanelRow("액션·RPG는 게임이 클수록 출시 보너스 증가");
        printPanelRow("액션: 디자이너 1명당 월 개발량 +10");
        printPanelRow("채용·개발 설정 중 0으로 뒤로 이동");
        printPanelRow(to_string(cancelChoice) + ". 개발 취소  /  비용과 시간은 환불되지 않음");
        printPanelBorder();
    }
}

void printCentered(const string& text, bool newLine) {
    int spaces = (getConsoleWidth() - getDisplayWidth(text)) / 2;
    if (spaces < 0) spaces = 0;
    cout << string(spaces, ' ') << text;
    if (newLine) cout << '\n';
}

void printCashBadge(int amount) {
    string money = to_string(amount);
    int firstDigit = 0;
    if (amount < 0) firstDigit = 1;
    // 금액을 읽기 쉽도록 오른쪽부터 세 자리마다 쉼표를 넣는다.
    for (int i = static_cast<int>(money.size()) - 3; i > firstDigit; i -= 3) {
        money.insert(i, ",");
    }
    writeConsoleEffect("\x1b[93m");
    printCentered("+-- 현재 자금: " + money + "만원 --+");
    writeConsoleEffect("\x1b[39m");
    cout << '\n';
}

void printPanelBorder() {
    if (getConsoleWidth() <= panelWidth + 2) return;
    writeConsoleEffect("\x1b[96m");
    printCentered("+" + string(panelWidth, '-') + "+");
    writeConsoleEffect("\x1b[39m");
    waitForText();
}

void printPanelRow(const string& text) {
    int spaces = panelWidth - 4 - getDisplayWidth(text);
    if (getConsoleWidth() <= panelWidth + 2 || spaces < 0) {
        printCentered(text);
    } else {
        printCentered("|  " + text + string(spaces, ' ') + "  |");
    }
    waitForText();
}

void printFeedback(const string& text, bool warning) {
    cout << '\n';
    if (warning) {
        writeConsoleEffect("\x1b[93m");
        printCentered("[ 안내 ] " + text);
    } else {
        writeConsoleEffect("\x1b[92m");
        printCentered("[ 완료 ] " + text);
    }
    writeConsoleEffect("\x1b[39m");
}

void redrawSetupScreen(const string& title, int amount) {
    clearScreen();
    cout << string(getTopPadding(actionRows + cashRows), '\n');
    printCashBadge(amount);
    printScreenTitle(title);
}

int main() {
    // 한글 출력과 직원 이름 입력이 되도록 Windows 콘솔을 UTF-8로 설정
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    Company company;
    showOpeningTitle();
    showMenu();
    while (!company.isGameOver()) {
        int choice = readMenuChoice();

        if (choice == -1) {
            printCentered("입력이 끝나 게임을 종료합니다.");
            break;
        }

        if (choice == 0) {
            printCentered("게임을 종료합니다. 수고했어요!");
            break;
        }

        // 선택한 기능을 메뉴와 별도의 화면에 보여 준다.
        clearScreen();
        int screenRows = actionRows;
        if (choice == helpChoice) screenRows = 27;
        // 채용, 목록, 해고, 개발 시작·취소 화면에는 자본금 항목이 따로 없다.
        bool showCash = (choice >= 2 && choice <= 5) || choice == cancelChoice;
        if (showCash) screenRows += cashRows;
        cout << string(getTopPadding(screenRows), '\n');
        if (showCash) printCashBadge(company.getMoney());
        bool showResult = true;
        if (choice == 1) {
            printScreenTitle("회사 현황");
            company.showStatus();
        } else if (choice == 2) {
            printScreenTitle("직원 채용");
            showResult = company.hireWorker();
        } else if (choice == 3) {
            printScreenTitle("직원 목록");
            company.showWorkers();
        } else if (choice == 4) {
            printScreenTitle("직원 해고");
            showResult = company.fireWorker();
        } else if (choice == 5) {
            printScreenTitle("새 게임 개발 시작");
            showResult = company.startGame();
        } else if (choice == 6) {
            printScreenTitle("한 달 진행 결과");
            company.passMonth();
        } else if (choice == 7) {
            printScreenTitle("게임 출시");
            company.releaseGame();
        } else if (choice == helpChoice) {
            showGameGuide();
        } else if (choice == cancelChoice) {
            printScreenTitle("개발 취소");
            showResult = company.cancelGame();
        }

        if (company.isGameOver()) {
            cout << '\n';
            printScreenTitle("최종 회사 현황");
            company.showStatus();
            waitForEnter("[ Enter ] 게임 종료");
            break;
        }

        if (!cin || (showResult && !waitForEnter("[ Enter ] 메인 메뉴로 돌아가기"))) {
            cout << '\n';
            printCentered("입력이 끝나 게임을 종료합니다.");
            break;
        }

        clearScreen();
        cout << string(getTopPadding(getMenuRows() + cashRows), '\n');
        printCashBadge(company.getMoney());
        showMenu();
    }
    return 0;
}
