#pragma once
#include "vanchuyen/NhanVienGiaoHang.h"
#include "donhang/DonHang.h"

class GiaoHangNoiThanh : public NhanVienGiaoHang {
protected:
    std::string khuVucPhuTrach;
public:
    GiaoHangNoiThanh(const std::string& ma, const std::string& ten, const std::string& bsx,
                     std::string kv, IDonHangService* dv)
        : NhanVienGiaoHang(ma, ten, bsx, dv), khuVucPhuTrach(std::move(kv)) {}
    const std::string& getKhuVucPhuTrach() const { return khuVucPhuTrach; }
    double tinhPhiVanChuyen() const override { return 15000; }   // cố định nội thành
    void giaoTrongNgay(DonHang& don) { nhanDonGiao(don); xacNhanDaGiao(don); }
    std::string getChucVu() const override { return "Giao hàng nội thành"; }
};