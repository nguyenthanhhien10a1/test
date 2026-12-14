#pragma once
#include <string>
#include <vector>
#include <memory>
#include "common/Ngay.h"
#include "donhang/TrangThaiDonHang.h"

class DonHang;

// HỢP ĐỒNG với module đơn hàng — chốt với bạn kia trước khi ghép
class IDonHangService {
public:
    virtual ~IDonHangService() = default;
    virtual void themDon(std::unique_ptr<DonHang> don) = 0;
    virtual DonHang* layDon(const std::string& maDon) = 0;          // con trỏ quan sát
    virtual std::vector<DonHang*> layTatCa() = 0;
    virtual std::vector<DonHang*> layDonTheoTrangThai(TrangThaiDonHang tt) = 0;
    virtual std::vector<DonHang*> layDonTheoKhoangThoiGian(const Ngay& tu, const Ngay& den) = 0;
    virtual void capNhatTrangThai(const std::string& maDon, TrangThaiDonHang tt) = 0;
    virtual void capNhatPhiVanChuyen(const std::string& maDon, double phi) = 0;
    virtual void ghiNhanGiaoXong(const std::string& maDon, const Ngay& ngayGiao) = 0;
};