#pragma once
#include "vanchuyen/GiaoHangNoiThanh.h"
#include <iostream>

class ShipperHoaToc : public GiaoHangNoiThanh {
public:
    using GiaoHangNoiThanh::GiaoHangNoiThanh;
    double tinhPhiVanChuyen() const override { return GiaoHangNoiThanh::tinhPhiVanChuyen() + 20000; }
    void giaoHangGap(DonHang& don) {
        std::cout << "  Cam kết giao trong 1-2 giờ\n";
        giaoTrongNgay(don);
    }
    std::string getChucVu() const override { return "Shipper hỏa tốc"; }
};