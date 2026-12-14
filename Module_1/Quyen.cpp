#pragma once
#include <iostream>

using namespace std;

// Mục đích: Gom TẤT CẢ tên vai trò, quyền và mật khẩu xác nhận vào MỘT chỗ.
// Đổi tên thì chỉ sửa đúng file này, các file khác tự đổi theo.

// ---- Vai trò ----
const char *VAITRO_NHANVIEN    = "NHAN_VIEN";
const char *VAITRO_NV_GIOHANG  = "NHAN_VIEN_GIO_HANG";
const char *VAITRO_NV_SANPHAM  = "NHAN_VIEN_SAN_PHAM";
const char *VAITRO_NV_KHO      = "NHAN_VIEN_KHO";
const char *VAITRO_KHACHHANG   = "KHACH_HANG";

// ---- Mật khẩu xác nhận tạo tài khoản nhân viên ----
const char *MATKHAU_TAO_NV     = "666";

// ---- Quyền ----
const char *QUYEN_XEMHOSO      = "XEM_HO_SO";
const char *QUYEN_SUAHOSO      = "SUA_HO_SO";
const char *QUYEN_QL_GIOHANG   = "QUAN_LY_GIO_HANG";
const char *QUYEN_QL_SANPHAM   = "QUAN_LY_SAN_PHAM";
const char *QUYEN_QL_KHO       = "QUAN_LY_KHO";