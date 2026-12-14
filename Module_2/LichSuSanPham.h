#pragma once
#include <iostream>
#include <vector>
#include <string>
using namespace std;

class LichSuSanPham {
private:
    vector<string> lichSu;

public:
    void ghiNhan(string noiDung) {
        lichSu.push_back(noiDung);
    }

    void hienThi() const {
        cout << "\n--- LICH SU SAN PHAM ---\n";

        for (size_t i = 0; i < lichSu.size(); i++) {
            cout << i + 1 << ". "
                 << lichSu[i] << endl;
        }
    }
};