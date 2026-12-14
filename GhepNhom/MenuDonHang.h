#pragma once

#include "DatHang.h"
#include "QuanLyPhanQuyen.h"

namespace ghepnhom {

class MenuDonHang {
private:
    using PhuongThuc = banhang::PhuongThucThanhToan;
    QuanLyPhanQuyen& phanQuyen;
    KhoHang& kho;
    banhang::QuanLyDonHang& quanLy;
    const banhang::CauHinhCuaHang cuaHang{"NH_MAU", "TK_MAU", "VI_MAU", "TAI_KHOAN_VI_MAU"};
    const std::vector<std::string> lyDoHuy;
    std::map<std::string, PhuongThuc> cachTra;
    int soYeuCau = 0;
    std::function<void(const std::string&)> baoVanHanh;

    const banhang::DonHang& donCuaToi(const std::string& ma) const;
    void thanhToan(const std::string& ma);
    void huyDon(const std::string& ma);

public:
    MenuDonHang(QuanLyPhanQuyen& quyen, KhoHang& kho, banhang::QuanLyDonHang& quanLy,
                const std::vector<std::string>& lyDo, std::function<void(const std::string&)> baoVanHanh);
    std::string datHang(const DuLieuDatHangTuGio& gio);
    void sauDatHang(const std::string& ma);
    void xemDon();
    bool dangGiuHang(const std::string& maSP) const;
};

}
