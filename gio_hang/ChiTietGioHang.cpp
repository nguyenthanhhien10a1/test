#include "ChiTietGioHang.h"

#include <limits>
#include <stdexcept>

using namespace std;

ChiTietGioHang::ChiTietGioHang(const string& ma, const string& ten, double gia)
    : maSanPham(ma), tenSanPham(ten), soLuong(0), donGia(gia) {
    if (ma.empty() || ten.empty() || !(gia >= 0) ||
        gia > numeric_limits<double>::max() / numeric_limits<int>::max()) {
        throw invalid_argument("Thông tin sản phẩm không hợp lệ.");
    }
}

ChiTietGioHang::~ChiTietGioHang() = default;

const string& ChiTietGioHang::getMaSanPham() const {
    return maSanPham;
}

const string& ChiTietGioHang::getTenSanPham() const {
    return tenSanPham;
}

int ChiTietGioHang::getSoLuong() const {
    return soLuong;
}

double ChiTietGioHang::getDonGia() const {
    return donGia;
}

double ChiTietGioHang::tinhThanhTien() const {
    return soLuong * donGia;
}

void ChiTietGioHang::setSoLuong(int soLuongMoi) {
    if (!kiemTraSoLuong(soLuongMoi)) {
        throw invalid_argument("Số lượng phải lớn hơn 0 và trong mức tồn kho hoặc giới hạn mua.");
    }
    soLuong = soLuongMoi;
}
