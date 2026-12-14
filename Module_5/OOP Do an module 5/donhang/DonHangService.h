#pragma once
#include <vector>
#include <memory>
#include "donhang/IDonHangService.h"
#include "donhang/DonHang.h"

// Bản MÔ PHỎNG in-memory — bạn làm module đơn hàng thay bằng bản thật
class DonHangService : public IDonHangService {
    std::vector<std::unique_ptr<DonHang>> kho;   // sở hữu đơn
public:
    void themDon(std::unique_ptr<DonHang> don) override;
    DonHang* layDon(const std::string& maDon) override;
    std::vector<DonHang*> layTatCa() override;
    std::vector<DonHang*> layDonTheoTrangThai(TrangThaiDonHang tt) override;
    std::vector<DonHang*> layDonTheoKhoangThoiGian(const Ngay& tu, const Ngay& den) override;
    void capNhatTrangThai(const std::string& maDon, TrangThaiDonHang tt) override;
    void capNhatPhiVanChuyen(const std::string& maDon, double phi) override;
    void ghiNhanGiaoXong(const std::string& maDon, const Ngay& ngayGiao) override;
};