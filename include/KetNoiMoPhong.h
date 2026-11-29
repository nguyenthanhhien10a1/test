#pragma once

#include "QuanLyDonHang.h"
#include <optional>
#include <utility>

namespace mo_phong {

using namespace std;

enum class PhuongThucThanhToan { COD, ChuyenKhoan, ViDienTu };

class DongHangNguoi3 {
private:
    string maSP, tenSP;
    int soLuong;
    banhang::Tien donGia;

public:
    DongHangNguoi3(string ma, string ten, int sl, banhang::Tien gia)
        : maSP(move(ma)), tenSP(move(ten)), soLuong(sl), donGia(gia){}

    const string& getMaSP() const { return maSP; }
    const string& getTenSP() const { return tenSP; }
    int getSoLuong() const { return soLuong; }
    banhang::Tien getDonGia() const { return donGia; }
};

class DuLieuDatHangNguoi3 {
private:
    string maKhach;
    banhang::NguoiNhan nguoiNhan;
    vector<DongHangNguoi3> dsSanPham;
    PhuongThucThanhToan phuongThuc;

public:
    DuLieuDatHangNguoi3(string kh, banhang::NguoiNhan nh,
                       vector<DongHangNguoi3> ds, PhuongThucThanhToan pt)
        : maKhach(move(kh)), nguoiNhan(move(nh)),
          dsSanPham(move(ds)), phuongThuc(pt){}

    const string& getMaKhach() const { return maKhach; }
    const banhang::NguoiNhan& getNguoiNhan() const { return nguoiNhan; }
    const vector<DongHangNguoi3>& getDsSanPham() const { return dsSanPham; }
    PhuongThucThanhToan getPhuongThucThanhToan() const { return phuongThuc; }
};

class DuLieuVanHanhNguoi5 {
private:
    string maDon;
    banhang::TrangThaiDon trangThaiMoi;
    optional<banhang::KQThu> ketQuaThuCOD;

public:
    DuLieuVanHanhNguoi5(string ma, banhang::TrangThaiDon tt,
                       optional<banhang::KQThu> kq = nullopt)
        : maDon(move(ma)), trangThaiMoi(tt), ketQuaThuCOD(move(kq)){}

    const string& getMaDon() const { return maDon; }
    banhang::TrangThaiDon getTrangThaiMoi() const { return trangThaiMoi; }
    const optional<banhang::KQThu>& getKetQuaThuCOD() const { return ketQuaThuCOD; }
};

struct CauHinhCuaHang {
    string maNganHang, taiKhoanNhan, nhaCungCap, maViNhan;
    banhang::GuiYeuCauHoan guiHoanChuyenKhoan = {};
    banhang::GuiYeuCauHoan guiHoanVi = {};
};

string taoDonTuNguoi3(banhang::QuanLyDonHang& quanLy, const DuLieuDatHangNguoi3& nguon,
                          const CauHinhCuaHang& cauHinh);
bool capNhatTuNguoi5(banhang::QuanLyDonHang& quanLy, const DuLieuVanHanhNguoi5& nguon);

}
