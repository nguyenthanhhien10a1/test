#include "ChiTietGioHangGioiHan.h"

using namespace std;

ChiTietGioHangGioiHan::ChiTietGioHangGioiHan(
    const string& ma, const string& ten, int soLuong, double gia, int gioiHan)
    : ChiTietGioHang(ma, ten, gia), gioiHanMoiDon(gioiHan) {
    setSoLuong(soLuong);
}

bool ChiTietGioHangGioiHan::kiemTraGioiHan(int soLuong) const {
    return soLuong <= gioiHanMoiDon;
}

bool ChiTietGioHangGioiHan::kiemTraSoLuong(int soLuong) const {
    return soLuong > 0 && kiemTraGioiHan(soLuong);
}
