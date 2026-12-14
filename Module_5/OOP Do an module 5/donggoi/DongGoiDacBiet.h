#pragma once
#include "donggoi/NhanVienDongGoi.h"
#include "donhang/DonHang.h"
#include <iostream>

class DongGoiDacBiet : public NhanVienDongGoi {
protected:
    std::string dungCuBaoQuan;         // # chia sẻ cho DeVo / CongKenh
public:
    DongGoiDacBiet(const std::string& ma, const std::string& ten, IDonHangService* dv, std::string dc)
        : NhanVienDongGoi(ma, ten, dv), dungCuBaoQuan(std::move(dc)) {}
    const std::string& getDungCuBaoQuan() const { return dungCuBaoQuan; }
    void dongGoiCanThan(DonHang& don) {
        std::cout << "  Đóng cẩn thận bằng " << dungCuBaoQuan << "\n";
        batDauDongGoi(don); hoanTatDongGoi(don);
    }
    std::string getChucVu() const override { return "Đóng gói đặc biệt"; }
};