#include "ChiTietGioHangGioiHan.h"

using namespace std;

// Constructor đặt tồn kho và giới hạn trước khi gọi setter kiểm tra số lượng.
ChiTietGioHangGioiHan::ChiTietGioHangGioiHan(const string& ma, const string& ten, int soLuong,
                                           double gia, int tonKho, int gioiHan)
    : ChiTietGioHangThuong(ma, ten, gia, tonKho), gioiHanMoiDon(gioiHan) {
    setSoLuong(soLuong);
}

bool ChiTietGioHangGioiHan::kiemTraGioiHan(int soLuong) const {
    return soLuong > 0 && soLuong <= gioiHanMoiDon;
}

// Dùng lại phép kiểm tra của lớp cha rồi kết hợp với điều kiện của lớp con.
bool ChiTietGioHangGioiHan::kiemTraSoLuong(int soLuong) const {
    return ChiTietGioHangThuong::kiemTraSoLuong(soLuong) && kiemTraGioiHan(soLuong);
}
