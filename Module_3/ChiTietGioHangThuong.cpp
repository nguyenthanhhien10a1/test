#include "ChiTietGioHangThuong.h"

using namespace std;

// Gọi constructor lớp cha để khởi tạo dữ liệu chung, rồi lưu tồn kho.
ChiTietGioHangThuong::ChiTietGioHangThuong(const string& ma, const string& ten, double gia, int tonKho)
    : ChiTietGioHang(ma, ten, gia), tonKhoLanCuoi(tonKho) {}

// Constructor ủy quyền cho constructor trên rồi dùng setter kiểm tra số lượng ban đầu.
ChiTietGioHangThuong::ChiTietGioHangThuong(const string& ma, const string& ten, int soLuong,
                                         double gia, int tonKho)
    : ChiTietGioHangThuong(ma, ten, gia, tonKho) {
    setSoLuong(soLuong);
}

bool ChiTietGioHangThuong::kiemTraTonKho(int soLuong) const {
    return soLuong > 0 && soLuong <= tonKhoLanCuoi;
}

bool ChiTietGioHangThuong::kiemTraSoLuong(int soLuong) const {
    return kiemTraTonKho(soLuong);
}
