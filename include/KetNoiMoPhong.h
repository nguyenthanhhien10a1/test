#pragma once

#include "QuanLyDonHang.h"
#include <optional>
#include <utility>

namespace mo_phong {

enum class PhuongThucThanhToan { COD, ChuyenKhoan, ViDienTu };

class DongHangNguoi3 {
private:
    std::string maSP, tenSP;
    int soLuong;
    banhang::Tien donGia;

public:
    DongHangNguoi3(std::string ma, std::string ten, int sl, banhang::Tien gia)
        : maSP(std::move(ma)), tenSP(std::move(ten)), soLuong(sl), donGia(gia){}

    const std::string& getMaSP() const { return maSP; }
    const std::string& getTenSP() const { return tenSP; }
    int getSoLuong() const { return soLuong; }
    banhang::Tien getDonGia() const { return donGia; }
};

class DuLieuDatHangNguoi3 {
private:
    std::string maKhach;
    banhang::NguoiNhan nguoiNhan;
    std::vector<DongHangNguoi3> dsSanPham;
    PhuongThucThanhToan phuongThuc;

public:
    DuLieuDatHangNguoi3(std::string kh, banhang::NguoiNhan nh,
                       std::vector<DongHangNguoi3> ds, PhuongThucThanhToan pt)
        : maKhach(std::move(kh)), nguoiNhan(std::move(nh)),
          dsSanPham(std::move(ds)), phuongThuc(pt){}

    const std::string& getMaKhach() const { return maKhach; }
    const banhang::NguoiNhan& getNguoiNhan() const { return nguoiNhan; }
    const std::vector<DongHangNguoi3>& getDsSanPham() const { return dsSanPham; }
    PhuongThucThanhToan getPhuongThucThanhToan() const { return phuongThuc; }
};

class DuLieuVanHanhNguoi5 {
private:
    std::string maDon;
    banhang::TrangThaiDon trangThaiMoi;
    std::optional<banhang::KQThu> ketQuaThuCOD;

public:
    DuLieuVanHanhNguoi5(std::string ma, banhang::TrangThaiDon tt,
                       std::optional<banhang::KQThu> kq = std::nullopt)
        : maDon(std::move(ma)), trangThaiMoi(tt), ketQuaThuCOD(std::move(kq)){}

    const std::string& getMaDon() const { return maDon; }
    banhang::TrangThaiDon getTrangThaiMoi() const { return trangThaiMoi; }
    const std::optional<banhang::KQThu>& getKetQuaThuCOD() const { return ketQuaThuCOD; }
};

struct CauHinhCuaHang {
    std::string maNganHang, taiKhoanNhan, nhaCungCap, maViNhan;
    banhang::GuiYeuCauHoan guiHoanChuyenKhoan = {};
    banhang::GuiYeuCauHoan guiHoanVi = {};
};

std::string taoDonTuNguoi3(banhang::QuanLyDonHang& quanLy, const DuLieuDatHangNguoi3& nguon,
                          const CauHinhCuaHang& cauHinh);
bool capNhatTuNguoi5(banhang::QuanLyDonHang& quanLy, const DuLieuVanHanhNguoi5& nguon);

}
