#pragma once
#include <iostream>
#include <string>
using namespace std;

class DanhMuc {
private:
    string maDM;
    string tenDM;
    string moTa;

public:
    DanhMuc(string ma, string ten, string mt) {
        maDM = ma;
        tenDM = ten;
        moTa = mt;
    }

    string getMaDM() const {
        return maDM;
    }

    void hienThi() const {
        cout << maDM << " | "
             << tenDM << " | "
             << moTa << endl;
    }
};