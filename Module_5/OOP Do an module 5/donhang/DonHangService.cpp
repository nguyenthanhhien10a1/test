#include "donhang/DonHangService.h"
#include <stdexcept>

void DonHangService::themDon(std::unique_ptr<DonHang> don) { kho.push_back(std::move(don)); }

DonHang* DonHangService::layDon(const std::string& ma) {
    for (auto& d : kho) if (d->getMaDon() == ma) return d.get();
    throw std::invalid_argument("Không tìm thấy đơn " + ma);
}
std::vector<DonHang*> DonHangService::layTatCa() {
    std::vector<DonHang*> kq; for (auto& d : kho) kq.push_back(d.get()); return kq;
}
std::vector<DonHang*> DonHangService::layDonTheoTrangThai(TrangThaiDonHang tt) {
    std::vector<DonHang*> kq; for (auto& d : kho) if (d->getTrangThai() == tt) kq.push_back(d.get()); return kq;
}
std::vector<DonHang*> DonHangService::layDonTheoKhoangThoiGian(const Ngay& tu, const Ngay& den) {
    std::vector<DonHang*> kq;
    for (auto& d : kho) if (d->getNgayDat() >= tu && d->getNgayDat() <= den) kq.push_back(d.get());
    return kq;
}
void DonHangService::capNhatTrangThai(const std::string& ma, TrangThaiDonHang tt) {
    DonHang* d = layDon(ma);
    if (d->getTrangThai() == TrangThaiDonHang::DA_HUY)
        throw std::logic_error("Đơn đã hủy, không thể cập nhật");
    d->doiTrangThai(tt);                       // friend mới gọi được
}
void DonHangService::capNhatPhiVanChuyen(const std::string& ma, double phi) { layDon(ma)->ganPhiVanChuyen(phi); }
void DonHangService::ghiNhanGiaoXong(const std::string& ma, const Ngay& n) {
    DonHang* d = layDon(ma);
    d->ghiNhanGiao(n);
    d->doiTrangThai(TrangThaiDonHang::DA_GIAO);
}