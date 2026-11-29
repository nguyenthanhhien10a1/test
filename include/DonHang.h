#pragma once

#include "ChiTietDonHang.h"
#include "ThanhToan.h"
#include <memory>

namespace banhang {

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
