#pragma once
#include <iostream>
#include <string>
using namespace std;

class KhuyenMai {
private:
    string maKM;
    string tenKM;
    double phanTramGiam;

public:
    KhuyenMai(string ma, string ten, double giam) {
        if (ma.empty() || ten.empty() || giam < 0 || giam > 100)
            throw invalid_argument("Khuyen mai khong hop le!");

        maKM = ma;
        tenKM = ten;
        phanTramGiam = giam;
    }

    string getMaKM() const {
        return maKM;
    }

    double getPhanTramGiam() const {
        return phanTramGiam;
    }

    void hienThi() const {
        cout << maKM << " | "
             << tenKM << " | Giam "
             << phanTramGiam << "%" << endl;
    }
};