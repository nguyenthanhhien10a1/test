#include "thongke/ThongKeHieuSuatGiaoHang.h"
#include "donhang/DonHang.h"
#include <sstream>
#include <iomanip>

double ThongKeHieuSuatGiaoHang::tiLeGiaoDungHan() const {
    int daGiao = 0, dungHan = 0;
    for (auto* d : donTrongKy())
        if (d->getTrangThai() == TrangThaiDonHang::DA_GIAO) { daGiao++; if (d->giaoDungHan()) dungHan++; }
    return daGiao == 0 ? 0.0 : (double)dungHan / daGiao;
}
int ThongKeHieuSuatGiaoHang::demDonTheoTrangThai(TrangThaiDonHang tt) const {
    int n = 0; for (auto* d : donTrongKy()) if (d->getTrangThai() == tt) n++; return n;
}
std::string ThongKeHieuSuatGiaoHang::layChiTietThongKe() const {
    std::ostringstream os; os << std::fixed << std::setprecision(0) << tiLeGiaoDungHan() * 100;
    return NhanVienThongKe::layChiTietThongKe() + ", giao đúng hạn " + os.str() + "%";
}