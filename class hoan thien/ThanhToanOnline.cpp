#include "ThanhToanOnline.h"
#include <utility>

using namespace std;

namespace banhang {

ThanhToanOnline::ThanhToanOnline(string ma, Tien tien) : ThanhToan(move(ma), tien){}

bool ThanhToanOnline::ghiNhanThuTien(const KQThu& kq){
    if (!kq.thanhCong || !kq.daXacThuc || kq.maDon != getmadon()
        || kq.soTien != getsotien()
        || kq.maGiaoDich.find_first_not_of(" \t\r\n") == string::npos
        || !xacMinhGiaoDich(kq)){
        return false;
    }
    if (!this->maGiaoDich.empty()){
        return kq.maGiaoDich == this->maGiaoDich;
    }
    if (gettrangthai() != TrangThaiTien::ChuaThu && gettrangthai() != TrangThaiTien::DaHuy){
        return false;
    }
    this->maGiaoDich = kq.maGiaoDich;
    return chuyenTrangThaiTien(TrangThaiTien::DaThu);
}

bool ThanhToanOnline::xuLyKhiHuy(){
    switch (gettrangthai()){
    case TrangThaiTien::ChuaThu:
        return chuyenTrangThaiTien(TrangThaiTien::DaHuy);
    case TrangThaiTien::DaThu:
        if (this->maHoanTien.empty()){
            this->maHoanTien = "HT-" + getmadon();
        }
        if (!yeuCauHoanTien(this->maHoanTien)){
            return false;
        }
        return chuyenTrangThaiTien(TrangThaiTien::DangHoan);
    case TrangThaiTien::DaHuy:
    case TrangThaiTien::DangHoan:
    case TrangThaiTien::DaHoan:
        return true;
    }
    return false;
}

bool ThanhToanOnline::ghiNhanHoanTien(const KQHoan& kq){
    if (!kq.thanhCong || !kq.daXacThuc || kq.maDon != getmadon()
        || kq.soTien != getsotien() || this->maHoanTien.empty()
        || kq.maGiaoDich != this->maGiaoDich || kq.maHoanTien != this->maHoanTien){
        return false;
    }
    if (gettrangthai() == TrangThaiTien::DaHoan){
        return true;
    }
    return chuyenTrangThaiTien(TrangThaiTien::DaHoan);
}

}
