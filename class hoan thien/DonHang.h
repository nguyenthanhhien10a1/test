#pragma once

#include "ChiTietDonHang.h"
#include "ThanhToan.h"
#include <memory>

namespace banhang {

using namespace std;

class DonHang {
    friend class QuanLyDonHang;

private:
    string maDon;
    string maKhach;
    string maGioHang;
    NguoiNhan nguoiNhan;
    DSCT dsChiTiet;
    unique_ptr<ThanhToan> thanhToan;
    TrangThaiDon trangThai = TrangThaiDon::ChoXacNhan;
    bool daGiuKho = false;
    bool daHoanKho = false;

    bool xacNhan(bool giuKhoThanhCong);
    bool danhDauHuy();
    bool chuyenTrangThai(TrangThaiDon moi);

public:
    DonHang(string maDon, string maKhach, NguoiNhan nguoiNhan, DSCT dsChiTiet,
            unique_ptr<ThanhToan> thanhToan, string maGioHang = {});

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
    Tien tinhTongTien() const{
        return tinhTongChiTiet(this->dsChiTiet);
    }
    bool coTheHuy() const;
    bool canHoanKho() const;
};

}
