#include "donhang/DonHang.h"

DonHang::DonHang(std::string ma, Ngay dat, Ngay hen, std::vector<ChiTietDonHang> ct)
    : maDon(std::move(ma)), ngayDat(dat), ngayHenGiao(hen),
      chiTiet(std::move(ct)), tongTien(0), trangThai(TrangThaiDonHang::CHO_DONG_GOI) {
    for (const auto& c : chiTiet) tongTien += c.getThanhTien();
}
void DonHang::doiTrangThai(TrangThaiDonHang tt) { trangThai = tt; }
void DonHang::ganPhiVanChuyen(double phi) { phiVanChuyen = phi; }
void DonHang::ghiNhanGiao(const Ngay& n) { ngayGiao = n; coNgayGiao = true; }
bool DonHang::giaoDungHan() const { return coNgayGiao && ngayGiao <= ngayHenGiao; }