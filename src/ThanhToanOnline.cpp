#include "ThanhToanOnline.h"
#include <utility>

using namespace std;

namespace banhang {

ThanhToanOnline::ThanhToanOnline(string ma, Tien tien) : ThanhToan(move(ma), tien){}

const string& ThanhToanOnline::getmagiaodich() const {
    return this->maGiaoDich;
}

const string& ThanhToanOnline::getmahoantien() const {
    return this->maHoanTien;
}

bool ThanhToanOnline::coTheXacNhan() const {
    return gettrangthai() == TrangThaiTien::DaThu;
}

bool ThanhToanOnline::ghiNhanThuTien(const KQThu& kq){
    if (!kq.thanhCong || !kq.daXacThuc || kq.maDon != getmadon()
        || kq.soTien != getsotien()
        || kq.maGiaoDich.find_first_not_of(" \t\r\n") == string::npos
        || !xacMinhGiaoDich(kq)){
        return false;
    }
    if (!maGiaoDich.empty()){
        return kq.maGiaoDich == maGiaoDich;
    }
    if (gettrangthai() != TrangThaiTien::ChuaThu && gettrangthai() != TrangThaiTien::DaHuy){
        return false;
    }
    maGiaoDich = kq.maGiaoDich;
    return chuyenTrangThaiTien(TrangThaiTien::DaThu);
}

bool ThanhToanOnline::xuLyKhiHuy(){
    switch (gettrangthai()){
    case TrangThaiTien::ChuaThu:
        return chuyenTrangThaiTien(TrangThaiTien::DaHuy);
    case TrangThaiTien::DaThu:
        if (maHoanTien.empty()){
            maHoanTien = "HT-" + getmadon();
        }
        return yeuCauHoanTien(maHoanTien) && chuyenTrangThaiTien(TrangThaiTien::DangHoan);
    case TrangThaiTien::DaHuy:
    case TrangThaiTien::DangHoan:
    case TrangThaiTien::DaHoan:
        return true;
    }
    return false;
}

bool ThanhToanOnline::ghiNhanHoanTien(const KQHoan& kq){
    if (!kq.thanhCong || !kq.daXacThuc || kq.maDon != getmadon()
        || kq.soTien != getsotien() || maHoanTien.empty()
        || kq.maGiaoDich != maGiaoDich || kq.maHoanTien != maHoanTien){
        return false;
    }
    return gettrangthai() == TrangThaiTien::DaHoan
        || chuyenTrangThaiTien(TrangThaiTien::DaHoan);
}

}
