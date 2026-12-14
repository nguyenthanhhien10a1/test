#pragma once
#include "KhoHang.h"
#include "KiemTraDuLieu.h"
#include "LichSuSanPham.h"
#include "ThongBao.h"
#include "TimKiemSanPham.h"
#include "BaoCaoSanPham.h"
#include "QuanLyDanhMuc.h"
#include "QuanLyKhuyenMai.h"
#include "SanPhamDienTu.h"
#include "SanPhamThoiTrang.h"

class QuanLySanPham {
private:
    KhoHang kho;
    KiemTraDuLieu kiemTra;
    LichSuSanPham lichSu;
    ThongBao thongBao;
    TimKiemSanPham timKiem;
    QuanLyDanhMuc qlDanhMuc;
    QuanLyKhuyenMai qlKhuyenMai;

public:
    bool themDienTu(string ma, string ten, double gia,
                    int sl, int baoHanh, string congSuat) {
        if (!kiemTra.kiemTraMa(ma) ||
            !kiemTra.kiemTraTen(ten) ||
            !kiemTra.kiemTraGia(gia) ||
            !kiemTra.kiemTraSoLuong(sl)) {

            thongBao.loi("Thong tin san pham khong hop le!");
            return false;
        }

        try {
            unique_ptr<SanPham> sp(
                new SanPhamDienTu(
                    ma, ten, gia, sl, baoHanh, congSuat
                )
            );

            if (!kho.them(move(sp))) {
                thongBao.loi("Ma san pham da ton tai!");
                return false;
            }

            lichSu.ghiNhan("Them san pham dien tu: " + ma);
            thongBao.thanhCong("Them san pham dien tu thanh cong!");
            return true;
        }
        catch (const exception& e) {
            thongBao.loi(e.what());
            return false;
        }
    }

    bool themThoiTrang(string ma, string ten, double gia,
                       int sl, string size, string chatLieu) {
        if (!kiemTra.kiemTraMa(ma) ||
            !kiemTra.kiemTraTen(ten) ||
            !kiemTra.kiemTraGia(gia) ||
            !kiemTra.kiemTraSoLuong(sl)) {

            thongBao.loi("Thong tin san pham khong hop le!");
            return false;
        }

        try {
            unique_ptr<SanPham> sp(
                new SanPhamThoiTrang(
                    ma, ten, gia, sl, size, chatLieu
                )
            );

            if (!kho.them(move(sp))) {
                thongBao.loi("Ma san pham da ton tai!");
                return false;
            }

            lichSu.ghiNhan("Them san pham thoi trang: " + ma);
            thongBao.thanhCong("Them san pham thoi trang thanh cong!");
            return true;
        }
        catch (const exception& e) {
            thongBao.loi(e.what());
            return false;
        }
    }

    bool suaSanPham(string ma, string ten, double gia, int sl) {
        SanPham* sp = kho.timTheoMa(ma);

        if (sp == nullptr) {
            thongBao.loi("Khong tim thay san pham!");
            return false;
        }

        if (!kiemTra.kiemTraTen(ten) ||
            !kiemTra.kiemTraGia(gia) ||
            !kiemTra.kiemTraSoLuong(sl)) {

            thongBao.loi("Du lieu cap nhat khong hop le!");
            return false;
        }

        sp->setTenSP(ten);
        sp->setDonGia(gia);
        sp->setSoLuongTon(sl);

        lichSu.ghiNhan("Cap nhat san pham: " + ma);
        thongBao.thanhCong("Cap nhat san pham thanh cong!");
        return true;
    }

    bool xoaSanPham(string ma) {
        if (!kho.xoa(ma)) {
            thongBao.loi("Khong tim thay san pham!");
            return false;
        }

        lichSu.ghiNhan("Xoa san pham: " + ma);
        thongBao.thanhCong("Xoa san pham thanh cong!");
        return true;
    }

    void hienThiSanPham() const {
        kho.hienThi();
    }

    void timTheoTen(string ten) const {
        timKiem.timTheoTen(kho.layDanhSach(), ten);
    }

    void locTheoGia(double min, double max) const {
        timKiem.locTheoGia(kho.layDanhSach(), min, max);
    }

    void hienThiLichSu() const {
        lichSu.hienThi();
    }

    void lapBaoCao() const {
        vector<SanPham*> ds = kho.layDanhSach();

        BaoCaoSanPham baoCao(ds);

        // Da hinh thong qua lop co so truu tuong
        const IBaoCao& bc = baoCao;
        bc.lapBaoCao();
    }
};