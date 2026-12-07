#pragma once

#include "ThanhToan.h"

namespace banhang {

using namespace std;

class ThanhToanCOD final : public ThanhToan {
private:
    string maPhieuThu;

public:
    ThanhToanCOD(string ma, Tien tien);
    bool coTheXacNhan() const override{
        return gettrangthai() == TrangThaiTien::ChuaThu;
    }

    bool ghiNhanThuTien(const KQThu& kq) override;
    bool xuLyKhiHuy() override;
};

}
