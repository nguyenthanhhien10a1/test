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
    string getmadon() const{
        return this->maDon;
    }
    string getmagiohang() const{
        return this->maGioHang;
    }
    string getmakhach() const{
        return this->maKhach;
    }
    const NguoiNhan& getnguoinhan() const{
        return this->nguoiNhan;
    }
    TrangThaiDon gettrangthai() const{
        return this->trangThai;
    }
    const DSCT& getchitiet() const{
        return this->dsChiTiet;
    }
    const ThanhToan& getthanhtoan() const{
        return *this->thanhToan;
    }
    Tien tinhTongTien() const;
    bool coTheHuy() const;
    bool canHoanKho() const;
};

}
