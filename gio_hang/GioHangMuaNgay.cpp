#include "GioHangMuaNgay.h"

#include <stdexcept>
#include <utility>

using namespace std;

GioHangMuaNgay::GioHangMuaNgay(const string& maGio, const string& maKhach,
                               TraCuuSanPhamGioHang traCuu)
    : GioHang(maGio, maKhach, move(traCuu)), daXacNhan(false),
      thoiDiemTao(dinhDangThoiGian(time(nullptr))) {}

void GioHangMuaNgay::kiemTraChinhSua() const {
    if (daXacNhan) {
        throw logic_error("Giỏ mua ngay đã xác nhận.");
    }
}

void GioHangMuaNgay::kiemTraTruocDatHang(const QuyenGioHang& quyen) const {
    if (!kiemTraMotSanPham(quyen)) {
        throw logic_error("Giỏ mua ngay phải có đúng một mã sản phẩm.");
    }
}

void GioHangMuaNgay::sauKhiDatHang() noexcept {
    daXacNhan = true;
}

bool GioHangMuaNgay::kiemTraMotSanPham(const QuyenGioHang& quyen) const {
    kiemTraTruyCap(quyen);
    return soDongSanPham() == 1;
}

bool GioHangMuaNgay::xacNhanMuaNgay(const QuyenGioHang& quyen, const TaoDonTuGioHang& taoDon) {
    return datHang(quyen, taoDon);
}

void GioHangMuaNgay::huyMuaNgay(const QuyenGioHang& quyen) {
    xoaToanBoGioHang(quyen);
}

const string& GioHangMuaNgay::getThoiDiemTao(const QuyenGioHang& quyen) const {
    kiemTraTruyCap(quyen);
    return thoiDiemTao;
}
