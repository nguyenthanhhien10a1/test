#pragma once
#include <iostream>
#include <string>
using namespace std;

class ThongBao {
public:
    void thanhCong(string noiDung) const {
        cout << "[THANH CONG] "
             << noiDung << endl;
    }

    void loi(string noiDung) const {
        cout << "[LOI] "
             << noiDung << endl;
    }

    void canhBao(string noiDung) const {
        cout << "[CANH BAO] "
             << noiDung << endl;
    }
};