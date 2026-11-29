#pragma once

#include "ThanhToanOnline.h"

namespace banhang {

class ThanhToanViDienTu final : public ThanhToanOnline {
private:
    std::string nhaCungCap, maViNhan;
    GuiYeuCauHoan guiHoan;

protected:
    bool xacMinhGiaoDich(const KQThu& kq) const override;
    bool yeuCauHoanTien(const std::string& maHoan) override;

public:
    ThanhToanViDienTu(std::string ma, Tien tien, std::string nhaCC,
                      std::string vi, GuiYeuCauHoan guiHoan = {});
};

}
