#include "common/Menu.h"
#include <windows.h>
#include <conio.h>
#include <cstdlib>
#include <iostream>

namespace {
HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
void gotoXY(int x, int y) { COORD c{ (SHORT)x, (SHORT)y }; SetConsoleCursorPosition(hOut, c); }
void mau(int ma) { SetConsoleTextAttribute(hOut, (WORD)ma); }
void anConTro(bool an) {
    CONSOLE_CURSOR_INFO info; GetConsoleCursorInfo(hOut, &info);
    info.bVisible = an ? FALSE : TRUE; SetConsoleCursorInfo(hOut, &info);
}
int rongManHinh() {
    CONSOLE_SCREEN_BUFFER_INFO csbi; GetConsoleScreenBufferInfo(hOut, &csbi);
    return csbi.srWindow.Right - csbi.srWindow.Left + 1;
}
}

Menu::Menu(std::string tieuDe, std::vector<std::string> muc, bool ngang)
    : tieuDe(std::move(tieuDe)), muc(std::move(muc)), ngang(ngang) {}

void Menu::ve() const {
    gotoXY(0, 0); mau(11);
    int x = (rongManHinh() - (int)tieuDe.size()) / 2; if (x < 0) x = 0;
    gotoXY(x, 0); std::cout << tieuDe;
    if (ngang) {
        int cx = 4;
        for (size_t i = 0; i < muc.size(); ++i) {
            gotoXY(cx, 3);
            mau((int)i == dangChon ? 14 : 7);
            std::cout << ((int)i == dangChon ? "> " : "  ") << muc[i];
            cx += (int)muc[i].size() + 4;
        }
    } else {
        for (size_t i = 0; i < muc.size(); ++i) {
            gotoXY(4, 3 + (int)i);
            mau((int)i == dangChon ? 14 : 7);
            std::cout << ((int)i == dangChon ? "> " : "  ") << muc[i];
        }
    }
    mau(8);
    gotoXY(4, ngang ? 6 : 3 + (int)muc.size() + 2);
    std::cout << (ngang ? "<-/->: di chuyen | Enter: chon | Esc: thoat"
                        : "Len/xuong: di chuyen | Enter: chon | Esc: quay lai");
    mau(7);
}

int Menu::chon() {
    anConTro(true);
    system("cls");
    ve();
    while (true) {
        int c = _getch();
        if (c == 224 || c == 0) {
            int c2 = _getch();
            if (c2 == 75 || c2 == 72) { dangChon = (dangChon - 1 + (int)muc.size()) % (int)muc.size(); ve(); }
            else if (c2 == 77 || c2 == 80) { dangChon = (dangChon + 1) % (int)muc.size(); ve(); }
        } else if (c == 13) { anConTro(false); return dangChon; }
        else if (c == 27) { anConTro(false); return -1; }
    }
}