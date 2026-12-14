#pragma once
#include "donggoi/DongGoiDacBiet.h"

class DongGoiHangCongKenh : public DongGoiDacBiet {
public:
    DongGoiHangCongKenh(const std::string& ma, const std::string& ten, IDonHangService* dv)
        : DongGoiDacBiet(ma, ten, dv, "Thùng gỗ + đai thép") {}
    void dongGoiKhoLon(DonHang& don) {
        std::cout << "  Đóng kiện lớn, gia cố 4 góc\n";
        dongGoiCanThan(don);
    }
    std::string getChucVu() const override { return "Đóng gói hàng cồng kềnh"; }
};