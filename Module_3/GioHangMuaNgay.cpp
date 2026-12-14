#include "GioHangMuaNgay.h"

#include <stdexcept>
#include <utility>

using namespace std;

// Constructor gọi lớp cha trực tiếp GioHangCaNhan, rồi lưu trạng thái riêng của giỏ mua ngay.
GioHangMuaNgay::GioHangMuaNgay(const string& maGio, const string& maKhach, TraCuuSanPhamGioHang traCuu)
    : GioHangCaNhan(maGio, maKhach, move(traCuu)), daXacNhan(false),
      thoiDiemTao(dinhDangThoiGian(time(nullptr))) {}

const char* GioHangMuaNgay::lyDoKhongTheChinhSua() const {
    if (daXacNhan) return "Giỏ mua ngay đã xác nhận.";
    return GioHangCaNhan::lyDoKhongTheChinhSua();
}

void GioHangMuaNgay::kiemTraLoaiGioTruocDatHang(const QuyenGioHang& quyen) const {
    if (!kiemTraMotSanPham(quyen)) throw logic_error("Giỏ mua ngay phải có đúng một mã sản phẩm.");
}

// [OOP - ĐA HÌNH] Bản ghi đè giữ chi tiết giỏ mua ngay và đánh dấu đã xác nhận.
void GioHangMuaNgay::sauKhiDatHang() {
    daXacNhan = true;
    sauKhiChinhSua();
}

bool GioHangMuaNgay::kiemTraMotSanPham(const QuyenGioHang& quyen) const {
    kiemTraTruyCap(quyen);
    return soDongSanPham() == 1;
}

bool GioHangMuaNgay::xacNhanMuaNgay(const QuyenGioHang& quyen, const TaoDonTuGioHang& taoDon) {
    return datHang(quyen, taoDon);
}

string GioHangMuaNgay::xacNhanMuaNgayLayMa(const QuyenGioHang& quyen, const TaoDonTuGioHangCoMa& taoDon) {
    return datHangLayMa(quyen, taoDon);
}

void GioHangMuaNgay::huyMuaNgay(const QuyenGioHang& quyen) {
    xoaToanBoGioHang(quyen);
}

const string& GioHangMuaNgay::getThoiDiemTao(const QuyenGioHang& quyen) const {
    kiemTraTruyCap(quyen);
    return thoiDiemTao;
}
