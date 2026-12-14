#pragma once
#include "donggoi/NhanVienDongGoi.h"
#include "donhang/DonHang.h"
#include <iostream>

class DongGoiTieuChuan : public NhanVienDongGoi {
public:
    using NhanVienDongGoi::NhanVienDongGoi;    // kế thừa constructor
    void dongGoiNhanh(DonHang& don) {
        std::cout << "  Đóng nhanh theo quy trình tiêu chuẩn\n";
        batDauDongGoi(don); hoanTatDongGoi(don);
    }
    std::string getChucVu() const override { return "Đóng gói tiêu chuẩn"; }
};