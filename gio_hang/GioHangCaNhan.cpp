#include "GioHangCaNhan.h"

#include <stdexcept>
#include <utility>

using namespace std;

GioHangCaNhan::GioHangCaNhan(const string& maGio, const string& maKhach,
                             TraCuuSanPhamGioHang traCuu)
    : GioHang(maGio, maKhach, move(traCuu)), daKhoa(false), lanCapNhatCuoi(time(nullptr)) {}

void GioHangCaNhan::kiemTraChinhSua() const {
    if (daKhoa) {
        throw logic_error("Giỏ cá nhân đã khóa.");
    }
}

void GioHangCaNhan::sauKhiChinhSua() noexcept {
    lanCapNhatCuoi = time(nullptr);
}

bool GioHangCaNhan::xacThucChuSoHuu(const QuyenGioHang& quyen) const {
    return laChuSoHuu(quyen);
}

bool GioHangCaNhan::kiemTraQuyenChinhSua(const QuyenGioHang& quyen) const {
    return xacThucChuSoHuu(quyen) && !daKhoa;
}

void GioHangCaNhan::khoaGioHang(const QuyenGioHang& quyen) {
    kiemTraTruyCap(quyen);
    kiemTraChinhSua();
    daKhoa = true;
    sauKhiChinhSua();
}

string GioHangCaNhan::getLanCapNhatCuoi(const QuyenGioHang& quyen) const {
    kiemTraTruyCap(quyen);
    return dinhDangThoiGian(lanCapNhatCuoi);
}
