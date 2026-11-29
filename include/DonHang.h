#pragma once

#include "ThanhToan.h"
#include <memory>
#include <vector>

namespace banhang {

class ChiTietDonHang {
private:
    std::string maSP, tenSPLucDat;
    int soLuong;
    Tien donGiaLucDat;

public:
    ChiTietDonHang(std::string ma, std::string ten, int sl, Tien gia);
    const std::string& getMaSP() const;
    const std::string& getTenSP() const;
    int getSoLuong() const;
    Tien getDonGia() const;
    Tien tinhThanhTien() const;
};

using DSCT = std::vector<ChiTietDonHang>;
Tien tinhTongChiTiet(const DSCT& dsChiTiet);

class DonHang {
    friend class QuanLyDonHang;

private:
    std::string maDon, maKhach;
    NguoiNhan nguoiNhan;
    DSCT dsChiTiet;
    std::unique_ptr<ThanhToan> thanhToan;
    TrangThaiDon trangThai = TrangThaiDon::ChoXacNhan;
    bool daGiuKho = false, daHoanKho = false;

    bool xacNhan(bool giuKhoThanhCong);
    bool danhDauHuy();
    bool chuyenTrangThai(TrangThaiDon moi);

public:
    DonHang(std::string ma, std::string kh, NguoiNhan nh, DSCT ct,
            std::unique_ptr<ThanhToan> tt);
    const std::string& getMaDon() const;
    const std::string& getMaKhach() const;
    const NguoiNhan& getNguoiNhan() const;
    TrangThaiDon getTrangThai() const;
    const DSCT& getChiTiet() const;
    const ThanhToan& getThanhToan() const;
    Tien tinhTongTien() const;
    bool coTheHuy() const;
    bool canHoanKho() const;
};

}
