#pragma once

#include "KieuChung.h"
#include <vector>

namespace banhang {

class ChiTietDonHang {
private:
    std::string maSP, tenSPLucDat;
    int soLuong;
    Tien donGiaLucDat;

public:
    ChiTietDonHang(std::string ma, std::string ten, int sl, Tien gia);
    const std::string& getMaSP() const;
    const std::string& getTenSP() const;
    int getSoLuong() const;
    Tien getDonGia() const;
    Tien tinhThanhTien() const;
};

using DSCT = std::vector<ChiTietDonHang>;
Tien tinhTongChiTiet(const DSCT& dsChiTiet);

}
