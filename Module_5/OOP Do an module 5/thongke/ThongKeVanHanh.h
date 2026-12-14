#pragma once
#include "thongke/NhanVienThongKe.h"
#include <iostream>

class ThongKeVanHanh : public NhanVienThongKe {
public:
    using NhanVienThongKe::NhanVienThongKe;
    void xuatBaoCaoVanHanh() const {
        std::cout << "=== BÁO CÁO VẬN HÀNH ===\n" << layChiTietThongKe() << "\n";
    }
    std::string getChucVu() const override { return "Thống kê vận hành"; }
};