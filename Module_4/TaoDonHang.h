#pragma once

#include "QuanLyDonHang.h"

namespace banhang {

enum class PhuongThucThanhToan { COD, ChuyenKhoan, ViDienTu };

struct CauHinhCuaHang {
    string maNganHang, taiKhoanNhan, nhaCungCap, maViNhan;
    GuiYeuCauHoan guiHoanChuyenKhoan = {};
    GuiYeuCauHoan guiHoanVi = {};
};

// Dữ liệu đầu vào đã thuộc phần đơn hàng, đơn giá tính bằng đồng.
string taoDonHang(QuanLyDonHang& quanLy, const string& maKhach, const NguoiNhan& nguoiNhan,
                  DSCT chiTiet, PhuongThucThanhToan phuongThuc, const CauHinhCuaHang& cauHinh,
                  const string& maGioHang = {}, Tien phiVanChuyen = 0);

}
