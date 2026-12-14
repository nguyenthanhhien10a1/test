#ifndef CAU_NOI_NGUOI_DUNG_GIO_HANG_H
#define CAU_NOI_NGUOI_DUNG_GIO_HANG_H

#include "../Module1/NguoiDung.cpp"
#include "KetNoiGioHang.h"

#include <cstring>

using namespace std;

// Gọi lại trước mỗi thao tác để lấy quyền từ phiên hiện tại của Module 1.
inline QuyenGioHang TaoQuyenGioHang(const NguoiDung* nguoiDung) {
    if (nguoiDung == nullptr) return {};

    const bool laKhachHang = strcmp(nguoiDung->GetVaiTro(), VAITRO_KHACHHANG) == 0;
    const char* maKhachHang = laKhachHang ? nguoiDung->GetMa() : "";
    if (!nguoiDung->DaKichHoat() || !nguoiDung->DaDangNhap()) return {maKhachHang, false};

    // [OOP - ĐA HÌNH] Module 1 quyết định quyền quản lý theo vai trò của nhân viên.
    const bool duocQuanLy = !laKhachHang && nguoiDung->KiemTraQuyenHan(QUYEN_QL_GIOHANG);
    return {maKhachHang, laKhachHang, duocQuanLy};
}

#endif
