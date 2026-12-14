#pragma once

#include "TiengViet.h"
#include <iostream>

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

    const char* gettentrangthai() const{
        switch (this->trangThai){
        case TrangThaiDon::ChoXacNhan: return "Chờ xác nhận";
        case TrangThaiDon::ChoDongGoi: return "Chờ đóng gói";
        case TrangThaiDon::DangDongGoi: return "Đang đóng gói";
        case TrangThaiDon::DongGoiXong: return "Đóng gói xong";
        case TrangThaiDon::ChoShipper: return "Chờ người giao hàng";
        case TrangThaiDon::DangGiao: return "Đang giao";
        case TrangThaiDon::DaGiao: return "Đã giao";
        case TrangThaiDon::DaHuy: return "Đã hủy";
        }
        return "Chưa xác định";
    }

    void Xuat() const{
        batTiengViet();
        cout << "Mã đơn: " << this->maDon << " | Mã khách: " << this->maKhach << '\n';
        cout << "Trạng thái đơn hàng: " << this->gettentrangthai() << '\n';
        cout << "Người nhận: " << this->nguoiNhan.hoTen << " | " << this->nguoiNhan.soDienThoai
             << " | " << this->nguoiNhan.diaChi << '\n';
        if (!this->maGioHang.empty()){
            cout << "Mã giỏ hàng: " << this->maGioHang << '\n';
        }
        for (const ChiTietDonHang& dong : this->dsChiTiet){
            dong.Xuat();
        }
        cout << "Tổng tiền: " << this->tinhTongTien() << " đồng\n";
        this->thanhToan->Xuat();
        if (this->canHoanKho()){
            cout << "Chờ kho xác nhận hoàn hàng.\n";
        }
    }
};

}
