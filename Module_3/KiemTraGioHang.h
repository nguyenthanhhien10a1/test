#ifndef KIEM_TRA_GIO_HANG_H
#define KIEM_TRA_GIO_HANG_H

#include "ChiTietGioHang.h"
#include "KetNoiGioHang.h"

#include <ctime>

using namespace std;

// Tách quy tắc kiểm tra ra khỏi phần thêm, xóa và đặt hàng của giỏ.
class KiemTraGioHang {
private:
    // mutable cho phép ghi thời điểm kiểm tra trong hàm const.
    mutable time_t lanKiemTraCuoi = 0;

public:
    // Phương thức static chỉ cần dữ liệu đầu vào, không cần một đối tượng kiểm tra.
    static bool kiemTraSoLuongHienTai(const ThongTinSanPhamGioHang& sanPham, int soLuong);
    bool kiemTraGioRong(const DanhSachChiTietGioHang& danhSach) const;
    bool kiemTraTongTien(double tongTien) const;
    bool kiemTraTruocDatHang(const DanhSachChiTietGioHang& danhSach,
                            const TraCuuSanPhamGioHang& traCuu, double tongTien) const;
    // Getter trả thời điểm gần nhất đã chạy kiểm tra.
    time_t getLanKiemTraCuoi() const;
};

#endif
