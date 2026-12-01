#include "NhanDonTuGioHang.h"
#include "ThanhToanCOD.h"
#include "ThanhToanChuyenKhoan.h"
#include "ThanhToanViDienTu.h"

#include <cmath>
#include <limits>
#include <stdexcept>
#include <utility>

using namespace std;

namespace banhang {

namespace {

Tien doiSangDong(double giaTri){
    if (!isfinite(giaTri) || giaTri < 0 || trunc(giaTri) != giaTri){
        throw invalid_argument("Giá và tổng tiền từ giỏ phải là số nguyên đồng không âm");
    }
    // 2^63 là cận trên loại trừ và biểu diễn chính xác được bằng double.
    if (giaTri >= ldexp(1.0, numeric_limits<Tien>::digits)){
        throw overflow_error("Số tiền từ giỏ vượt phạm vi VND của đơn hàng");
    }
    return static_cast<Tien>(giaTri);
}

}

string taoDonTuNguoi3(QuanLyDonHang& quanLy, const DuLieuDatHangTuGio& duLieu,
                      const NguoiNhan& nguoiNhan, PhuongThucThanhToan phuongThuc,
                      const CauHinhCuaHang& cauHinh){
    DSCT chiTiet;
    chiTiet.reserve(duLieu.chiTiet.size());
    for (const DongDatHangTuGio& dong : duLieu.chiTiet){
        chiTiet.emplace_back(dong.maSanPham, dong.tenSanPham, dong.soLuong, doiSangDong(dong.donGia));
    }
    return taoDonTuChiTiet(quanLy, duLieu.maGioHang, duLieu.maKhachHang, nguoiNhan,
                           move(chiTiet), phuongThuc, cauHinh, doiSangDong(duLieu.tongTien));
}

string taoDonTuChiTiet(QuanLyDonHang& quanLy, const string& maGioHang, const string& maKhachHang,
                       const NguoiNhan& nguoiNhan, DSCT chiTiet, PhuongThucThanhToan phuongThuc,
                       const CauHinhCuaHang& cauHinh, optional<Tien> tongTienTuGio){
    if (maGioHang.find_first_not_of(" \t\r\n") == string::npos){
        throw invalid_argument("Thiếu mã giỏ hàng");
    }
    Tien tong = tinhTongChiTiet(chiTiet);
    if (tongTienTuGio && *tongTienTuGio != tong){
        throw invalid_argument("Tổng tiền từ giỏ khác tổng các dòng sản phẩm");
    }
    string maDon = quanLy.taoMaDon();
    unique_ptr<ThanhToan> thanhToan;
    switch (phuongThuc){
    case PhuongThucThanhToan::COD:
        thanhToan = make_unique<ThanhToanCOD>(maDon, tong);
        break;
    case PhuongThucThanhToan::ChuyenKhoan:
        thanhToan = make_unique<ThanhToanChuyenKhoan>(
            maDon, tong, cauHinh.maNganHang, cauHinh.taiKhoanNhan, cauHinh.guiHoanChuyenKhoan);
        break;
    case PhuongThucThanhToan::ViDienTu:
        thanhToan = make_unique<ThanhToanViDienTu>(
            maDon, tong, cauHinh.nhaCungCap, cauHinh.maViNhan, cauHinh.guiHoanVi);
        break;
    }
    DonHang don(maDon, maKhachHang, nguoiNhan, move(chiTiet), move(thanhToan), maGioHang);
    if (!quanLy.taoDon(move(don))){
        throw logic_error("Trùng mã đơn hàng");
    }
    return maDon;
}

}
