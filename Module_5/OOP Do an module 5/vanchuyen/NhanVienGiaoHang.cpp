#include "vanchuyen/NhanVienGiaoHang.h"
#include "donhang/DonHang.h"
#include <iostream>
#include <iomanip>
#include <stdexcept>

NhanVienGiaoHang::NhanVienGiaoHang(const std::string& ma, const std::string& ten, std::string bsx, IDonHangService* dv)
    : NhanVien(ma, ten), bienSoXe(std::move(bsx)), dichVu(dv) {}

const std::string& NhanVienGiaoHang::getBienSoXe() const { return bienSoXe; }

void NhanVienGiaoHang::nhanDonGiao(DonHang& don) {
    if (don.getTrangThai() != TrangThaiDonHang::DA_DONG_GOI)
        throw std::logic_error("Đơn chưa đóng gói xong");
    capNhatTrangThai(don.getMaDon(), TrangThaiDonHang::DANG_GIAO);
    double phi = tinhPhiVanChuyen();                  // ĐA HÌNH
    dichVu->capNhatPhiVanChuyen(don.getMaDon(), phi);
    std::cout << "  [" << getTen() << "] nhận giao " << don.getMaDon()
              << " (xe " << bienSoXe << "), phí " << std::fixed << std::setprecision(0) << phi << "đ\n";
}
void NhanVienGiaoHang::xacNhanDaGiao(DonHang& don) {
    dichVu->ghiNhanGiaoXong(don.getMaDon(), Ngay::homNay());
    std::cout << "  [" << getTen() << "] đã giao thành công " << don.getMaDon() << "\n";
}
void NhanVienGiaoHang::capNhatTrangThai(const std::string& ma, TrangThaiDonHang tt) { dichVu->capNhatTrangThai(ma, tt); }
void NhanVienGiaoHang::lamViec() { std::cout << getTen() << " đang đi giao hàng.\n"; }
std::string NhanVienGiaoHang::getChucVu() const { return "Nhân viên giao hàng"; }