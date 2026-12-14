#include "KiemTraGioHang.h"

#include <cmath>
#include <ctime>

using namespace std;

bool KiemTraGioHang::kiemTraSoLuongHienTai(const ThongTinSanPhamGioHang& sanPham, int soLuong) {
    return !sanPham.tenSanPham.empty() && isfinite(sanPham.donGia) && sanPham.donGia >= 0 &&
           soLuong > 0 && soLuong <= sanPham.tonKho && sanPham.gioiHanMoiDon >= 0 &&
           (sanPham.gioiHanMoiDon == 0 || soLuong <= sanPham.gioiHanMoiDon);
}

bool KiemTraGioHang::kiemTraGioRong(const DanhSachChiTietGioHang& danhSach) const {
    return danhSach.empty();
}

bool KiemTraGioHang::kiemTraTongTien(double tongTien) const {
    return isfinite(tongTien) && tongTien >= 0;
}

// Duyệt danh sách và dùng hàm tra cứu để kiểm tra theo dữ liệu mới nhất từ mô-đun sản phẩm.
bool KiemTraGioHang::kiemTraTruocDatHang(const DanhSachChiTietGioHang& danhSach,
                                        const TraCuuSanPhamGioHang& traCuu, double tongTien) const {
    lanKiemTraCuoi = time(nullptr);
    if (kiemTraGioRong(danhSach) || !kiemTraTongTien(tongTien)) return false;
    for (const auto& chiTiet : danhSach) {
        ThongTinSanPhamGioHang thongTin{};
        if (!traCuu(chiTiet->getMaSanPham(), thongTin) ||
            !kiemTraSoLuongHienTai(thongTin, chiTiet->getSoLuong())) return false;
    }
    return true;
}

time_t KiemTraGioHang::getLanKiemTraCuoi() const {
    return lanKiemTraCuoi;
}
