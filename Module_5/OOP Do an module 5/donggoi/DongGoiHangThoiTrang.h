#pragma once
#include "donggoi/DongGoiTieuChuan.h"

class DongGoiHangThoiTrang : public DongGoiTieuChuan {
public:
    using DongGoiTieuChuan::DongGoiTieuChuan;
    void dongGoiTuiChongAm(DonHang& don) {
        std::cout << "  Dùng túi chống ẩm cho hàng thời trang\n";
        dongGoiNhanh(don);
    }
    std::string getChucVu() const override { return "Đóng gói hàng thời trang"; }
};