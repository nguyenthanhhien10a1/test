#pragma once

#include "ThanhToan.h"

namespace banhang {

class ThanhToanOnline : public ThanhToan {
private:
    std::string maGiaoDich, maHoanTien;

protected:
    ThanhToanOnline(std::string ma, Tien tien);
    virtual bool xacMinhGiaoDich(const KQThu& kq) const = 0;
    virtual bool yeuCauHoanTien(const std::string& maHoan) = 0;
    const std::string& getMaGiaoDich() const;

public:
    const std::string& getMaHoanTien() const override;
    bool coTheXacNhan() const override final;
    bool ghiNhanThuTien(const KQThu& kq) override final;
    bool xuLyKhiHuy() override final;
    bool ghiNhanHoanTien(const KQHoan& kq) override final;
};

}
