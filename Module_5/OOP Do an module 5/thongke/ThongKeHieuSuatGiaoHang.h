#pragma once
#include "thongke/ThongKeVanHanh.h"

class ThongKeHieuSuatGiaoHang : public ThongKeVanHanh {
public:
    using ThongKeVanHanh::ThongKeVanHanh;
    double tiLeGiaoDungHan() const;
    int demDonTheoTrangThai(TrangThaiDonHang tt) const;
    std::string layChiTietThongKe() const override;
    std::string getChucVu() const override { return "Thống kê hiệu suất giao hàng"; }
};