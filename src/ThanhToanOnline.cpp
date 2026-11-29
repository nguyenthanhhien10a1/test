#include "ThanhToanOnline.h"
#include <utility>

using namespace std;

namespace banhang {

ThanhToanOnline::ThanhToanOnline(string ma, Tien tien) : ThanhToan(move(ma), tien){}

const string& ThanhToanOnline::getMaGiaoDich() const { return maGiaoDich; }
const string& ThanhToanOnline::getMaHoanTien() const { return maHoanTien; }

bool ThanhToanOnline::coTheXacNhan() const {
    return getTrangThai() == TrangThaiTien::DaThu;
}

bool ThanhToanOnline::ghiNhanThuTien(const KQThu& kq){
    if (!kq.thanhCong || !kq.daXacThuc || kq.maDon != getMaDon()
        || kq.soTien != getSoTien()
        || kq.maGiaoDich.find_first_not_of(" \t\r\n") == string::npos
        || !xacMinhGiaoDich(kq)){
        return false;
    }
    if (!maGiaoDich.empty()){
        return kq.maGiaoDich == maGiaoDich;
    }
    if (getTrangThai() != TrangThaiTien::ChuaThu && getTrangThai() != TrangThaiTien::DaHuy){
        return false;
    }
    maGiaoDich = kq.maGiaoDich;
    return chuyenTrangThaiTien(TrangThaiTien::DaThu);
}

bool ThanhToanOnline::xuLyKhiHuy(){
    switch (getTrangThai()){
    case TrangThaiTien::ChuaThu:
        return chuyenTrangThaiTien(TrangThaiTien::DaHuy);
    case TrangThaiTien::DaThu:
        if (maHoanTien.empty()){
            maHoanTien = "HT-" + getMaDon();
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
    if (!kq.thanhCong || !kq.daXacThuc || kq.maDon != getMaDon()
        || kq.soTien != getSoTien() || maHoanTien.empty()
        || kq.maGiaoDich != maGiaoDich || kq.maHoanTien != maHoanTien){
        return false;
    }
    return getTrangThai() == TrangThaiTien::DaHoan
        || chuyenTrangThaiTien(TrangThaiTien::DaHoan);
}

}
