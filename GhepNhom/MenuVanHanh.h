#pragma once

#include "QuanLyPhanQuyen.h"
#include "VanHanh.h"
#include "vanchuyen/NhanVienGiaoHang.h"

namespace ghepnhom {

class MenuVanHanh {
private:
    QuanLyPhanQuyen& phanQuyen;
    IDonHangService& dichVu;
    std::map<std::string, std::unique_ptr<NhanVienGiaoHang>> nguoiGiao;

    bool lietKe(TrangThaiDonHang trangThai);
    DonHang* chonDon(TrangThaiDonHang trangThai);
    void nhanGiao(DonHang& don);
    void baoCao(Ngay tu, Ngay den);

public:
    MenuVanHanh(QuanLyPhanQuyen& phanQuyen, IDonHangService& dichVu);
    void dongGoi();
    void giaoHang();
    void thongKe();
};

}
