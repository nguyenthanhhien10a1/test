#include "GioHangCaNhan.h"

#include <utility>

using namespace std;

// Constructor gọi GioHang trước, rồi khởi tạo các thuộc tính riêng của giỏ cá nhân.
GioHangCaNhan::GioHangCaNhan(const string& maGio, const string& maKhach, TraCuuSanPhamGioHang traCuu)
    : GioHang(maGio, maKhach, move(traCuu)), daKhoa(false), lanCapNhatCuoi(time(nullptr)) {}

const char* GioHangCaNhan::lyDoKhongTheChinhSua() const {
    return daKhoa ? "Giỏ hàng đã khóa." : nullptr;
}

void GioHangCaNhan::sauKhiChinhSua() {
    lanCapNhatCuoi = time(nullptr);
}

bool GioHangCaNhan::xacThucChuSoHuu(const QuyenGioHang& quyen) const {
    return laChuSoHuu(quyen);
}

bool GioHangCaNhan::kiemTraQuyenChinhSua(const QuyenGioHang& quyen) const {
    return coQuyenTruyCap(quyen) && !dangGuiDon() && !lyDoKhongTheChinhSua();
}

// [OOP - ĐÓNG GÓI] Đổi trạng thái private daKhoa qua hàm kiểm tra quyền.
void GioHangCaNhan::khoaGioHang(const QuyenGioHang& quyen) {
    kiemTraTruyCap(quyen);
    kiemTraTrangThaiChinhSua();
    daKhoa = true;
    sauKhiChinhSua();
}

string GioHangCaNhan::getLanCapNhatCuoi(const QuyenGioHang& quyen) const {
    kiemTraTruyCap(quyen);
    return dinhDangThoiGian(lanCapNhatCuoi);
}
