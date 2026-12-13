#pragma once

#include "ThanhToan.h"

namespace banhang {

using namespace std;

class ThanhToanOnline : public ThanhToan {
private:
    string maGiaoDich;
    string maHoanTien;

protected:
    ThanhToanOnline(string ma, Tien tien);
    virtual bool xacMinhGiaoDich(const KQThu& kq) const = 0;
    virtual bool yeuCauHoanTien(const string& maHoan) = 0;
    string getmagiaodich() const{
        return this->maGiaoDich;
    }

public:
    string getmahoantien() const override{
        return this->maHoanTien;
    }
    bool coTheXacNhan() const override final{
        return gettrangthai() == TrangThaiTien::DaThu;
    }

    bool ghiNhanThuTien(const KQThu& kq) override final;
    bool xuLyKhiHuy() override final;
    bool ghiNhanHoanTien(const KQHoan& kq) override final;
};

}
