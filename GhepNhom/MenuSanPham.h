#pragma once

#include "QuanLyPhanQuyen.h"
#include "../Module_2/QuanLySanPham.h"
#include <functional>
#include <set>

namespace ghepnhom {

class MenuSanPham {
private:
    QuanLyPhanQuyen& phanQuyen;
    KhoHang& kho;
    KiemTraDuLieu kiemTra;
    LichSuSanPham lichSu;
    ThongBao thongBao;
    QuanLyDanhMuc danhMuc;
    std::map<std::string, std::string> tenDanhMuc, nhom;
    std::map<std::string, int> gioiHan;
    std::map<std::string, KhuyenMai> khuyenMai;
    std::set<std::string> ngungBan;
    bool coLichSu = false;

    void hienThi(const SanPham& sp) const;
    SanPham& chonSanPham();
    void ghiNhan(const std::string& noiDung);
    void them();
    void sua();
    void quanLyDanhMuc();
    void giamGia();
    void baoCao() const;

public:
    MenuSanPham(QuanLyPhanQuyen& phanQuyen, KhoHang& kho);
    bool dangBan(const std::string& ma) const;
    double giaBan(const SanPham& sp) const;
    int gioiHanMoiDon(const std::string& ma) const;
    void xemDanhSach() const;
    void timKiem() const;
    void menuSanPham(const std::function<bool(const std::string&)>& dangGiuHang);
    void menuKho();
};

}
