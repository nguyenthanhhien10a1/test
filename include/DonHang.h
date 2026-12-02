#pragma once

#include "ChiTietDonHang.h"
#include "ThanhToan.h"
#include <memory>

namespace banhang {

using namespace std;

class DonHang {
    friend class QuanLyDonHang;

private:
    string maDon, maKhach, maGioHang;
    NguoiNhan nguoiNhan;
    DSCT dsChiTiet;
    unique_ptr<ThanhToan> thanhToan;
    TrangThaiDon trangThai = TrangThaiDon::ChoXacNhan;
    bool daGiuKho = false, daHoanKho = false;

    bool xacNhan(bool giuKhoThanhCong);
    bool danhDauHuy();
    bool chuyenTrangThai(TrangThaiDon moi);

public:
    DonHang(string ma, string kh, NguoiNhan nh, DSCT ct,
            unique_ptr<ThanhToan> tt, string maGioHang = {});
    const string& getmadon() const;
    const string& getmagiohang() const;
    const string& getmakhach() const;
    const NguoiNhan& getnguoinhan() const;
    TrangThaiDon gettrangthai() const;
    const DSCT& getchitiet() const;
    const ThanhToan& getthanhtoan() const;
    Tien tinhTongTien() const;
    bool coTheHuy() const;
    bool canHoanKho() const;
};

}
