#pragma once

#include "ThanhToanOnline.h"

namespace banhang {

class ThanhToanChuyenKhoan final : public ThanhToanOnline {
private:
    std::string maNganHang, taiKhoanNhan;
    GuiYeuCauHoan guiHoan;

protected:
    bool xacMinhGiaoDich(const KQThu& kq) const override;
    bool yeuCauHoanTien(const std::string& maHoan) override;

public:
    ThanhToanChuyenKhoan(std::string ma, Tien tien, std::string nganHang,
                        std::string taiKhoan, GuiYeuCauHoan guiHoan = {});
};

}
