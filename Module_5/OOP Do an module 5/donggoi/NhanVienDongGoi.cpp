#include "donggoi/NhanVienDongGoi.h"
#include "donhang/DonHang.h"
#include <iostream>
#include <stdexcept>

NhanVienDongGoi::NhanVienDongGoi(const std::string& ma, const std::string& ten, IDonHangService* dv)
    : NhanVien(ma, ten), dichVu(dv) {}

int NhanVienDongGoi::getSoDonDong() const { return soDonDong; }

void NhanVienDongGoi::batDauDongGoi(DonHang& don) {
    if (don.getTrangThai() != TrangThaiDonHang::CHO_DONG_GOI)
        throw std::logic_error("Đơn chưa sẵn sàng đóng gói");
    capNhatTrangThai(don.getMaDon(), TrangThaiDonHang::DANG_DONG_GOI);
    std::cout << "  [" << getTen() << "] bắt đầu đóng gói " << don.getMaDon() << "\n";
}
void NhanVienDongGoi::hoanTatDongGoi(DonHang& don) {
    capNhatTrangThai(don.getMaDon(), TrangThaiDonHang::DA_DONG_GOI);
    soDonDong++;
    std::cout << "  [" << getTen() << "] hoàn tất đóng gói " << don.getMaDon() << "\n";
}
void NhanVienDongGoi::capNhatTrangThai(const std::string& ma, TrangThaiDonHang tt) {
    dichVu->capNhatTrangThai(ma, tt);          // gọi dịch vụ, KHÔNG sửa trực tiếp
}
void NhanVienDongGoi::lamViec() { std::cout << getTen() << " đang đóng gói đơn hàng.\n"; }
std::string NhanVienDongGoi::getChucVu() const { return "Nhân viên đóng gói"; }