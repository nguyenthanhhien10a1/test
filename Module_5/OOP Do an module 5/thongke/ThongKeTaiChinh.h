#pragma once
#include "thongke/NhanVienThongKe.h"
#include <iostream>

class ThongKeTaiChinh : public NhanVienThongKe {
public:
    using NhanVienThongKe::NhanVienThongKe;
    void xuatBaoCaoTaiChinh() const {
        std::cout << "=== BÁO CÁO TÀI CHÍNH ===\n" << layChiTietThongKe() << "\n";
    }
    std::string getChucVu() const override { return "Thống kê tài chính"; }
};