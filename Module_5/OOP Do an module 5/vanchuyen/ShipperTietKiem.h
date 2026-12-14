#pragma once
#include "vanchuyen/GiaoHangNoiThanh.h"
#include <iostream>
#include <algorithm>

class ShipperTietKiem : public GiaoHangNoiThanh {
public:
    using GiaoHangNoiThanh::GiaoHangNoiThanh;
    double tinhPhiVanChuyen() const override { return std::max(10000.0, GiaoHangNoiThanh::tinhPhiVanChuyen() - 5000); }
    void gomDonGiaoCuoiCa(DonHang& don) {
        std::cout << "  Gom đơn giao cuối ca (vẫn trong ngày)\n";
        giaoTrongNgay(don);
    }
    std::string getChucVu() const override { return "Shipper tiết kiệm"; }
};