#pragma once

#include "KieuChung.h"
#include <vector>

namespace banhang {

using namespace std;

class ChiTietDonHang {
private:
    string maSP, tenSPLucDat;
    int soLuong;
    Tien donGiaLucDat;

public:
    ChiTietDonHang(string ma, string ten, int sl, Tien gia);
    const string& getMaSP() const;
    const string& getTenSP() const;
    int getSoLuong() const;
    Tien getDonGia() const;
    Tien tinhThanhTien() const;
};

using DSCT = vector<ChiTietDonHang>;
Tien tinhTongChiTiet(const DSCT& dsChiTiet);

}
