#pragma once

#include "../Module_2/KhoHang.h"
#include "../Module_3/KetNoiGioHang.h"
#include "../Module_4/TaoDonHang.h"

namespace ghepnhom {

// Hàm nhận dùng chung cho giỏ cá nhân, mua ngay và giỏ tạm.
std::string nhanDonTuGio(KhoHang& kho, banhang::QuanLyDonHang& quanLy,
                         const QuyenGioHang& quyen, const DuLieuDatHangTuGio& gio,
                         const banhang::NguoiNhan& nguoiNhan,
                         banhang::PhuongThucThanhToan phuongThuc,
                         const banhang::CauHinhCuaHang& cuaHang);

bool hoanKho(KhoHang& kho, banhang::QuanLyDonHang& quanLy, const std::string& maDon);

}
