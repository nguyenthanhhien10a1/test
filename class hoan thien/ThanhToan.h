#pragma once

#include "TiengViet.h"
#include <iostream>

#include "KieuChung.h"
#include <functional>

namespace banhang {

using namespace std;

using GuiYeuCauHoan = function<bool(const string&, const string&, Tien)>;

class ThanhToan {
private:
    string maDon;
    Tien soTien;
    TrangThaiTien trangThai = TrangThaiTien::ChuaThu;

protected:
    ThanhToan(string ma, Tien tien);
    bool chuyenTrangThaiTien(TrangThaiTien moi);

public:
    virtual ~ThanhToan() = default;
    string getmadon() const{
        return this->maDon;
    }
    Tien getsotien() const{
        return this->soTien;
    }
    TrangThaiTien gettrangthai() const{
        return this->trangThai;
    }
    virtual string getmahoantien() const{
        return "";
    }
    virtual bool coTheXacNhan() const = 0;
    virtual bool ghiNhanThuTien(const KQThu& kq) = 0;
    virtual bool xuLyKhiHuy() = 0;
    virtual bool ghiNhanHoanTien(const KQHoan& kq);

    const char* gettentrangthai() const{
        switch (this->trangThai){
        case TrangThaiTien::ChuaThu: return "Chưa thu";
        case TrangThaiTien::DaThu: return "Đã thu";
        case TrangThaiTien::DangHoan: return "Đang hoàn";
        case TrangThaiTien::DaHoan: return "Đã hoàn";
        case TrangThaiTien::DaHuy: return "Đã đóng khoản chưa thu";
        }
        return "Chưa xác định";
    }

    void Xuat() const{
        batTiengViet();
        cout << "Trạng thái thanh toán: " << this->gettentrangthai() << '\n';
        string maHoan = this->getmahoantien();
        if (!maHoan.empty()){
            cout << "Mã hoàn: " << maHoan << '\n';
        }
    }
};

}
