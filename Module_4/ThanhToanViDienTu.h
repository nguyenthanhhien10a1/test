#pragma once

#include "ThanhToanOnline.h"

namespace banhang {

using namespace std;

class ThanhToanViDienTu final : public ThanhToanOnline {
private:
    string nhaCungCap, maViNhan;
    GuiYeuCauHoan guiHoan;

protected:
    bool xacMinhGiaoDich(const KQThu& kq) const override;
    bool yeuCauHoanTien(const string& maHoan) override;

public:
    ThanhToanViDienTu(string ma, Tien tien, string nhaCC,
                      string vi, GuiYeuCauHoan guiHoan = {});
};

}
