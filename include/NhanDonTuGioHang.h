#pragma once

#include "KetNoiGioHang.h"
#include "QuanLyDonHang.h"
#include <optional>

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

string taoDonTuChiTiet(QuanLyDonHang& quanLy, const string& maGioHang, const string& maKhachHang,
                       const NguoiNhan& nguoiNhan, DSCT chiTiet, PhuongThucThanhToan phuongThuc,
                       const CauHinhCuaHang& cauHinh, optional<Tien> tongTienTuGio = nullopt);

}
