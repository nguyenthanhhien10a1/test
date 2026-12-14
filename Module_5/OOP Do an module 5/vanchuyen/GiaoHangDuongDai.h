#pragma once
#include "vanchuyen/NhanVienGiaoHang.h"

class GiaoHangDuongDai : public NhanVienGiaoHang {
protected:
    double quangDuongDiChuyen;         // km
public:
    GiaoHangDuongDai(const std::string& ma, const std::string& ten, const std::string& bsx,
                     double km, IDonHangService* dv)
        : NhanVienGiaoHang(ma, ten, bsx, dv), quangDuongDiChuyen(km) {}
    double getQuangDuongDiChuyen() const { return quangDuongDiChuyen; }
    double tinhPhiVanChuyen() const override { return 20000 + quangDuongDiChuyen * 4000; }  // theo km
    std::string getChucVu() const override { return "Giao hàng đường dài"; }
};