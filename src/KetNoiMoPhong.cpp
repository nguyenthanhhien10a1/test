#include "KetNoiMoPhong.h"
#include "ThanhToanCOD.h"
#include "ThanhToanChuyenKhoan.h"
#include "ThanhToanViDienTu.h"

#include <stdexcept>

using namespace std;
using namespace banhang;

namespace mo_phong {

string taoDonTuNguoi3(QuanLyDonHang& quanLy, const DuLieuDatHangNguoi3& nguon,
                     const CauHinhCuaHang& cauHinh){
    DSCT dsChiTiet;
    dsChiTiet.reserve(nguon.getDsSanPham().size());
    for (const auto& dong : nguon.getDsSanPham()){
        dsChiTiet.emplace_back(dong.getMaSP(), dong.getTenSP(), dong.getSoLuong(), dong.getDonGia());
    }

    Tien tong = tinhTongChiTiet(dsChiTiet);
    string maDon = quanLy.taoMaDon();
    unique_ptr<ThanhToan> thanhToan;
    switch (nguon.getPhuongThucThanhToan()){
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
    DonHang don(maDon, nguon.getMaKhach(), nguon.getNguoiNhan(), move(dsChiTiet), move(thanhToan));
    if (!quanLy.taoDon(move(don))){
        throw logic_error("Trùng mã đơn hàng");
    }
    return maDon;
}

bool capNhatTuNguoi5(QuanLyDonHang& quanLy, const DuLieuVanHanhNguoi5& nguon){
    const string& maDon = nguon.getMaDon();
    TrangThaiDon moi = nguon.getTrangThaiMoi();
    const auto& kqCOD = nguon.getKetQuaThuCOD();
    if (kqCOD){
        if (kqCOD->maDon != maDon || kqCOD->kenh != "COD"
            || (moi != TrangThaiDon::DangGiao && moi != TrangThaiDon::DaGiao)
            || !quanLy.ghiNhanThuTien(*kqCOD)){
            return false;
        }
    }
    return quanLy.capNhatTuVanHanh(maDon, moi);
}

}
