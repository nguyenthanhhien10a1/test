#pragma once

#include "KetNoiGioHang.h"
#include "QuanLyDonHang.h"

namespace banhang {

using namespace std;

enum class PhuongThucThanhToan { COD, ChuyenKhoan, ViDienTu };

struct CauHinhCuaHang {
    string maNganHang, taiKhoanNhan, nhaCungCap, maViNhan;
    GuiYeuCauHoan guiHoanChuyenKhoan = {};
    GuiYeuCauHoan guiHoanVi = {};
};

string taoDonTuNguoi3(QuanLyDonHang& quanLy, const DuLieuDatHangTuGio& duLieu,
                      const NguoiNhan& nguoiNhan, PhuongThucThanhToan phuongThuc,
                      const CauHinhCuaHang& cauHinh);

}
