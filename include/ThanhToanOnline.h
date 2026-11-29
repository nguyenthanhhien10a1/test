#pragma once

#include "ThanhToan.h"

namespace banhang {

using namespace std;

class ThanhToanOnline : public ThanhToan {
private:
    string maGiaoDich, maHoanTien;

protected:
    ThanhToanOnline(string ma, Tien tien);
    virtual bool xacMinhGiaoDich(const KQThu& kq) const = 0;
    virtual bool yeuCauHoanTien(const string& maHoan) = 0;
    const string& getMaGiaoDich() const;

public:
    const string& getMaHoanTien() const override;
    bool coTheXacNhan() const override final;
    bool ghiNhanThuTien(const KQThu& kq) override final;
    bool xuLyKhiHuy() override final;
    bool ghiNhanHoanTien(const KQHoan& kq) override final;
};

}
