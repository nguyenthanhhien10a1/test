#pragma once
#include <string>
#include <vector>
#include "common/Ngay.h"
#include "donhang/TrangThaiDonHang.h"
#include "donhang/ChiTietDonHang.h"

class DonHangService;   // chỉ lớp này được sửa dữ liệu riêng

// ĐÓNG GÓI liên module: ngoài chỉ đọc getter; mutator private + friend
class DonHang {
    std::string maDon;
    Ngay ngayDat, ngayHenGiao, ngayGiao;
    bool coNgayGiao = false;
    std::vector<ChiTietDonHang> chiTiet;
    double tongTien;
    TrangThaiDonHang trangThai;
    double phiVanChuyen = 0;

    friend class DonHangService;
    void doiTrangThai(TrangThaiDonHang tt);
    void ganPhiVanChuyen(double phi);
    void ghiNhanGiao(const Ngay& n);
public:
    DonHang(std::string maDon, Ngay ngayDat, Ngay ngayHenGiao, std::vector<ChiTietDonHang> ct);
    const std::string& getMaDon() const { return maDon; }
    const Ngay& getNgayDat() const { return ngayDat; }
    const Ngay& getNgayHenGiao() const { return ngayHenGiao; }
    const Ngay& getNgayGiao() const { return ngayGiao; }
    double getTongTien() const { return tongTien; }
    double getPhiVanChuyen() const { return phiVanChuyen; }
    TrangThaiDonHang getTrangThai() const { return trangThai; }
    const std::vector<ChiTietDonHang>& getChiTiet() const { return chiTiet; }
    bool giaoDungHan() const;
};