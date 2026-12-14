#include "thongke/NhanVienThongKe.h"
#include "donhang/DonHang.h"
#include <iostream>

NhanVienThongKe::NhanVienThongKe(const std::string& ma, const std::string& ten, IDonHangService* dv, Ngay tu, Ngay den)
    : NhanVien(ma, ten), tuNgay(tu), denNgay(den), dichVu(dv) {}

std::vector<DonHang*> NhanVienThongKe::donTrongKy() const {
    return dichVu->layDonTheoKhoangThoiGian(tuNgay, denNgay);
}
std::vector<DonHang*> NhanVienThongKe::locTheoNgay(const Ngay& n) const {
    std::vector<DonHang*> kq;
    for (auto* d : dichVu->layTatCa()) if (d->getNgayDat() == n) kq.push_back(d);
    return kq;
}
std::vector<DonHang*> NhanVienThongKe::locTheoThang(int t, int n) const {
    std::vector<DonHang*> kq;
    for (auto* d : dichVu->layTatCa())
        if (d->getNgayDat().thang == t && d->getNgayDat().nam == n) kq.push_back(d);
    return kq;
}
std::string NhanVienThongKe::layChiTietThongKe() const {
    return "Kỳ " + tuNgay.chuoi() + " → " + denNgay.chuoi() + ": " + std::to_string(donTrongKy().size()) + " đơn";
}
void NhanVienThongKe::lamViec() { std::cout << getTen() << " đang tổng hợp số liệu.\n"; }
std::string NhanVienThongKe::getChucVu() const { return "Nhân viên thống kê"; }