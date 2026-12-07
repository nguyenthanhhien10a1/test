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

Tien doiDonGiaSangVND(double donGia){
    if (!isfinite(donGia) || donGia < 0 || trunc(donGia) != donGia){
        throw invalid_argument("Đơn giá từ giỏ phải là số nguyên đồng không âm");
    }
    // 2^63 là giá trị đầu tiên nằm ngoài phạm vi số nguyên VND có dấu.
    if (donGia >= ldexp(1.0, numeric_limits<Tien>::digits)){
        throw overflow_error("Đơn giá từ giỏ vượt phạm vi VND");
    }
    return static_cast<Tien>(donGia);
}

string luuDon(QuanLyDonHang& quanLy, const string& maKhach, const NguoiNhan& nguoiNhan,
              DSCT chiTiet, Tien tong, PhuongThucThanhToan phuongThuc,
              const CauHinhCuaHang& cauHinh, const string& maGioHang){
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
    default:
        throw invalid_argument("Phương thức thanh toán không hợp lệ");
    }
    DonHang don(maDon, maKhach, nguoiNhan, move(chiTiet), move(thanhToan), maGioHang);
    if (!quanLy.taoDon(move(don))){
        throw logic_error("Trùng mã đơn hàng");
    }
    return maDon;
}

}

string taoDonTuNguoi3(QuanLyDonHang& quanLy, const DuLieuDatHangTuGio& duLieu,
                     const NguoiNhan& nguoiNhan, PhuongThucThanhToan phuongThuc,
                     const CauHinhCuaHang& cauHinh){
    if (duLieu.maGioHang.find_first_not_of(" \t\r\n") == string::npos){
        throw invalid_argument("Thiếu mã giỏ hàng");
    }
    DSCT chiTiet;
    chiTiet.reserve(duLieu.chiTiet.size());
    double tongTheoGio = 0;
    for (const DongDatHangTuGio& dong : duLieu.chiTiet){
        Tien donGia = doiDonGiaSangVND(dong.donGia);
        chiTiet.emplace_back(dong.maSanPham, dong.tenSanPham, dong.soLuong, donGia);
        // Đối chiếu theo thứ tự cộng của giỏ. Đơn và thanh toán dùng tổng nguyên bên dưới.
        tongTheoGio += static_cast<double>(chiTiet.back().tinhThanhTien());
    }
    Tien tong = tinhTongChiTiet(chiTiet);
    if (duLieu.tongTien != tongTheoGio){
        throw invalid_argument("Tổng tiền từ giỏ khác tổng các dòng sản phẩm");
    }
    return luuDon(quanLy, duLieu.maKhachHang, nguoiNhan, move(chiTiet), tong,
                  phuongThuc, cauHinh, duLieu.maGioHang);
}

}
