#include "ChiTietGioHangThuong.h"

using namespace std;

ChiTietGioHangThuong::ChiTietGioHangThuong(
    const string& ma, const string& ten, int soLuong, double gia, int tonKho)
    : ChiTietGioHang(ma, ten, gia), tonKhoLanCuoi(tonKho) {
    setSoLuong(soLuong);
}

bool ChiTietGioHangThuong::kiemTraTonKho(int soLuong) const {
    return soLuong <= tonKhoLanCuoi;
}

bool ChiTietGioHangThuong::kiemTraSoLuong(int soLuong) const {
    return soLuong > 0 && kiemTraTonKho(soLuong);
}
