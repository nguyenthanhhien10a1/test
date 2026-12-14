#pragma once
#include <string>
using namespace std;

class KiemTraDuLieu {
public:
    bool kiemTraMa(string ma) const {
        return !ma.empty();
    }

    bool kiemTraTen(string ten) const {
        return !ten.empty();
    }

    bool kiemTraGia(double gia) const {
        return gia > 0;
    }

    bool kiemTraSoLuong(int sl) const {
        return sl >= 0;
    }
};