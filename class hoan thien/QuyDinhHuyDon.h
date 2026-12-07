#pragma once

#include "TiengViet.h"
#include <iostream>
#include <string>
#include <vector>

namespace banhang {

using namespace std;

class QuyDinhHuyDon {
private:
    int soLanToiDa;
    int soNgayXet;
    vector<string> dsLyDo;

public:
    QuyDinhHuyDon(int toiDa, int soNgay, vector<string> lyDo);
    bool kiemTraNguong(int soLan) const;
    bool kiemTraLyDo(const string& lyDo) const;
    int getsongayxet() const{
        return this->soNgayXet;
    }

    void Xuat() const{
        batTiengViet();
        cout << "Ngưỡng hủy: " << this->soLanToiDa << " lần trong " << this->soNgayXet << " ngày.\n";
    }
};

}
