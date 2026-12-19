#include "TaoDonHang.h"
#include "ThanhToanCOD.h"
#include "ThanhToanChuyenKhoan.h"
#include "ThanhToanViDienTu.h"

#include <stdexcept>
#include <utility>

namespace banhang {

string taoDonHang(QuanLyDonHang& quanLy, const string& maKhach, const NguoiNhan& nguoiNhan,
                  DSCT chiTiet, PhuongThucThanhToan phuongThuc, const CauHinhCuaHang& cauHinh,
                  const string& maGioHang, Tien phiVanChuyen){
    Tien tongTien = tinhTongThanhToan(chiTiet, phiVanChuyen);
    string maDon = quanLy.taoMaDon();
    unique_ptr<ThanhToan> thanhToan;
    switch (phuongThuc){
    case PhuongThucThanhToan::COD:
        thanhToan = make_unique<ThanhToanCOD>(maDon, tongTien);
        break;
    case PhuongThucThanhToan::ChuyenKhoan:
        thanhToan = make_unique<ThanhToanChuyenKhoan>(
            maDon, tongTien, cauHinh.maNganHang, cauHinh.taiKhoanNhan, cauHinh.guiHoanChuyenKhoan);
        break;
    case PhuongThucThanhToan::ViDienTu:
        thanhToan = make_unique<ThanhToanViDienTu>(
            maDon, tongTien, cauHinh.nhaCungCap, cauHinh.maViNhan, cauHinh.guiHoanVi);
        break;
    default:
        throw invalid_argument("Phương thức thanh toán không hợp lệ");
    }
    DonHang don(maDon, maKhach, nguoiNhan, move(chiTiet), move(thanhToan), maGioHang, phiVanChuyen);
    if (!quanLy.taoDon(move(don))){
        throw logic_error("Trùng mã đơn hàng");
    }
    return maDon;
}

}
