#pragma once

#include "../Module_4/QuanLyDonHang.h"
#include "donhang/DonHangService.h"

namespace ghepnhom {

// Nhân viên và báo cáo dùng IDonHangService. Chi tiết đơn lấy từ phần 4.
class VanHanh : public DonHangService {
private:
    banhang::QuanLyDonHang& quanLy;
    std::map<std::string, std::pair<Ngay, Ngay>> ngayDatVaHen;
    const banhang::DonHang& donGoc(const std::string& maDon) const;
    void themDon(std::unique_ptr<DonHang> don) override;

public:
    explicit VanHanh(banhang::QuanLyDonHang& quanLy);
    void nhanDon(const std::string& maDon, Ngay ngayDat, Ngay ngayHen);
    void dongBo(const std::string& maDon);
    void capNhatTrangThai(const std::string& maDon, TrangThaiDonHang moi) override;
    void capNhatPhiVanChuyen(const std::string& maDon, double phi) override;
    void ghiNhanGiaoXong(const std::string& maDon, const Ngay& ngayGiao) override;
};

}
