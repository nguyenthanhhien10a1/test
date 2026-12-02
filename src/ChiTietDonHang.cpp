#include "ChiTietDonHang.h"

#include <limits>
#include <stdexcept>
#include <utility>

using namespace std;

namespace banhang {

ChiTietDonHang::ChiTietDonHang(string ma, string ten, int sl, Tien gia)
    : maSP(move(ma)), tenSPLucDat(move(ten)), soLuong(sl), donGiaLucDat(gia){
    if (maSP.find_first_not_of(" \t\r\n") == string::npos
        || tenSPLucDat.find_first_not_of(" \t\r\n") == string::npos || soLuong <= 0 || donGiaLucDat < 0){
        throw invalid_argument("Chi tiết sản phẩm không hợp lệ");
    }
}

const string& ChiTietDonHang::getmasp() const {
    return this->maSP;
}

const string& ChiTietDonHang::gettensp() const {
    return this->tenSPLucDat;
}

int ChiTietDonHang::getsoluong() const {
    return this->soLuong;
}

Tien ChiTietDonHang::getdongia() const {
    return this->donGiaLucDat;
}

Tien ChiTietDonHang::tinhThanhTien() const {
    if (donGiaLucDat > numeric_limits<Tien>::max() / soLuong){
        throw overflow_error("Thành tiền vượt phạm vi int64_t");
    }
    return donGiaLucDat * soLuong;
}

Tien tinhTongChiTiet(const DSCT& dsChiTiet){
    Tien tong = 0;
    for (const auto& ct : dsChiTiet){
        Tien tien = ct.tinhThanhTien();
        if (tien > numeric_limits<Tien>::max() - tong){
            throw overflow_error("Tổng tiền vượt phạm vi int64_t");
        }
        tong += tien;
    }
    return tong;
}

}
