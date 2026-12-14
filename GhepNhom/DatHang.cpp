#include "DatHang.h"

#include <cmath>
#include <limits>
#include <map>
#include <stdexcept>

using namespace std;

namespace ghepnhom {

string nhanDonTuGio(KhoHang& kho, banhang::QuanLyDonHang& quanLy,
                    const QuyenGioHang& quyen, const DuLieuDatHangTuGio& gio,
                    const banhang::NguoiNhan& nguoiNhan,
                    banhang::PhuongThucThanhToan phuongThuc,
                    const banhang::CauHinhCuaHang& cuaHang){
    if (!quyen.duocSuDungGioHang || quyen.maKhachHang != gio.maKhachHang
        || !banhang::coNoiDung(gio.maGioHang) || gio.chiTiet.empty()){
        return "";
    }

    banhang::DSCT chiTiet;
    map<SanPham*, int> soLuongCon;
    double tongTheoGio = 0;
    for (const auto& dong : gio.chiTiet){
        SanPham* sp = kho.timTheoMa(dong.maSanPham);
        if (!sp || dong.soLuong <= 0) return "";

        // Kiểm tra hết các dòng trước khi thay đổi tồn kho.
        int& con = soLuongCon.emplace(sp, sp->getSoLuongTon()).first->second;
        if (dong.soLuong > con) return "";
        con -= dong.soLuong;

        // Giỏ lưu giá lúc thêm sản phẩm bằng double. Phần 4 tính bằng đồng nguyên.
        double gia = dong.donGia;
        if (!isfinite(gia) || gia < 0 || trunc(gia) != gia
            || gia >= ldexp(1.0, numeric_limits<banhang::Tien>::digits)){
            throw invalid_argument("Đơn giá phải là số nguyên đồng hợp lệ.");
        }
        chiTiet.emplace_back(dong.maSanPham, dong.tenSanPham, dong.soLuong,
                             static_cast<banhang::Tien>(gia));
        tongTheoGio += gia * dong.soLuong;
    }
    if (tongTheoGio != gio.tongTien){
        throw invalid_argument("Tổng tiền giỏ hàng không khớp với chi tiết.");
    }

    string maDon = banhang::taoDonHang(quanLy, quyen.maKhachHang, nguoiNhan,
                                      move(chiTiet), phuongThuc, cuaHang, gio.maGioHang);
    for (const auto& muc : soLuongCon){
        muc.first->setSoLuongTon(muc.second);
    }
    // Đơn online chưa thu tiền vẫn ghi nhận đã giữ kho và chờ thanh toán.
    quanLy.xacNhanDon(maDon, true);
    return maDon;
}

bool hoanKho(KhoHang& kho, banhang::QuanLyDonHang& quanLy, const string& maDon){
    const auto* don = quanLy.timDon(maDon);
    if (!don || !don->canHoanKho()) return false;

    map<SanPham*, int> soLuongMoi;
    for (const auto& dong : don->getchitiet()){
        SanPham* sp = kho.timTheoMa(dong.getmasp());
        if (!sp) return false;
        int& soLuong = soLuongMoi.emplace(sp, sp->getSoLuongTon()).first->second;
        if (dong.getsoluong() > numeric_limits<int>::max() - soLuong) return false;
        soLuong += dong.getsoluong();
    }
    for (const auto& muc : soLuongMoi){
        muc.first->setSoLuongTon(muc.second);
    }
    return quanLy.ghiNhanHoanKho(maDon);
}

}
