#pragma once

#include "ThanhToanOnline.h"

namespace banhang {

using namespace std;

class ThanhToanChuyenKhoan final : public ThanhToanOnline {
private:
    string maNganHang, taiKhoanNhan;
    GuiYeuCauHoan guiHoan;

protected:
    bool xacMinhGiaoDich(const KQThu& kq) const override;
    bool yeuCauHoanTien(const string& maHoan) override;

public:
    ThanhToanChuyenKhoan(string ma, Tien tien, string nganHang,
                        string taiKhoan, GuiYeuCauHoan guiHoan = {});
};

}
