#pragma once

#include "TiengViet.h"
#include <iostream>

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

    void Xuat() const{
        batTiengViet();
        cout << this->maSP << " - " << this->tenSPLucDat
             << " | Số lượng: " << this->soLuong
             << " | Đơn giá: " << this->donGiaLucDat << " đồng\n";
    }
};

using DSCT = vector<ChiTietDonHang>;
Tien tinhTongChiTiet(const DSCT& dsChiTiet);

}
