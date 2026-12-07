#pragma once

#include "KieuChung.h"
#include <vector>

namespace banhang {

using namespace std;

class ChiTietDonHang {
private:
    string maSP;
    string tenSPLucDat;
    int soLuong;
    Tien donGiaLucDat;

public:
    ChiTietDonHang(string maSP, string tenSP, int soLuong, Tien donGia);

    string getmasp() const{
        return this->maSP;
    }
    string gettensp() const{
        return this->tenSPLucDat;
    }
    int getsoluong() const{
        return this->soLuong;
    }
    Tien getdongia() const{
        return this->donGiaLucDat;
    }
    Tien tinhThanhTien() const;
};

using DSCT = vector<ChiTietDonHang>;
Tien tinhTongChiTiet(const DSCT& dsChiTiet);

}
