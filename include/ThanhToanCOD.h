#pragma once

#include "ThanhToan.h"

namespace banhang {

class ThanhToanCOD final : public ThanhToan {
private:
    std::string maPhieuThu;

public:
    ThanhToanCOD(std::string ma, Tien tien);
    bool coTheXacNhan() const override;
    bool ghiNhanThuTien(const KQThu& kq) override;
    bool xuLyKhiHuy() override;
};

}
