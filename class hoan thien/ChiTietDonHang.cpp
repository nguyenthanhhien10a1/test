#include "ChiTietDonHang.h"

#include <limits>
#include <stdexcept>
#include <utility>

using namespace std;

namespace banhang {

ChiTietDonHang::ChiTietDonHang(string maSP, string tenSP, int soLuong, Tien donGia){
    this->maSP = move(maSP);
    this->tenSPLucDat = move(tenSP);
    this->soLuong = soLuong;
    this->donGiaLucDat = donGia;

    if (this->maSP.find_first_not_of(" \t\r\n") == string::npos
        || this->tenSPLucDat.find_first_not_of(" \t\r\n") == string::npos
        || this->soLuong <= 0 || this->donGiaLucDat < 0){
        throw invalid_argument("Chi tiết sản phẩm không hợp lệ");
    }
}

Tien ChiTietDonHang::tinhThanhTien() const {
    if (this->donGiaLucDat > numeric_limits<Tien>::max() / this->soLuong){
        throw overflow_error("Thành tiền vượt phạm vi int64_t");
    }
    return this->donGiaLucDat * this->soLuong;
}

Tien tinhTongChiTiet(const DSCT& dsChiTiet){
    Tien tong = 0;
    for (const ChiTietDonHang& chiTiet : dsChiTiet){
        Tien thanhTien = chiTiet.tinhThanhTien();
        if (thanhTien > numeric_limits<Tien>::max() - tong){
            throw overflow_error("Tổng tiền vượt phạm vi int64_t");
        }
        tong += thanhTien;
    }
    return tong;
}

}
