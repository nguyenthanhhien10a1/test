#pragma once
#include "donggoi/DongGoiDacBiet.h"

class DongGoiHangDeVo : public DongGoiDacBiet {
public:
    DongGoiHangDeVo(const std::string& ma, const std::string& ten, IDonHangService* dv)
        : DongGoiDacBiet(ma, ten, dv, "Xốp nổ + carton 5 lớp") {}
    void chongSocKyCang(DonHang& don) {
        std::cout << "  Quấn xốp nổ, dán nhãn FRAGILE\n";
        dongGoiCanThan(don);
    }
    std::string getChucVu() const override { return "Đóng gói hàng dễ vỡ"; }
};