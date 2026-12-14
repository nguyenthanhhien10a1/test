#pragma once
#include "vanchuyen/GiaoHangDuongDai.h"
#include "donhang/DonHang.h"
#include <iostream>

class GiaoHangLienTinh : public GiaoHangDuongDai {
public:
    using GiaoHangDuongDai::GiaoHangDuongDai;
    double tinhPhiVanChuyen() const override { return GiaoHangDuongDai::tinhPhiVanChuyen() + 30000; }
    void giaoCacTinhThanh(DonHang& don) {
        std::cout << "  Trung chuyển qua bưu cục liên tỉnh\n";
        nhanDonGiao(don); xacNhanDaGiao(don);
    }
    std::string getChucVu() const override { return "Giao hàng liên tỉnh"; }
};