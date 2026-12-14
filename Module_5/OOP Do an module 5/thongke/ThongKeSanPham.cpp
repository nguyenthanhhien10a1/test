#include "thongke/ThongKeSanPham.h"
#include "donhang/DonHang.h"
#include <map>
#include <algorithm>
#include <iostream>

std::vector<std::string> ThongKeSanPham::topSanPhamBanChay(int top) const {
    std::map<std::string, int> sl;
    for (auto* d : donTrongKy())
        if (d->getTrangThai() != TrangThaiDonHang::DA_HUY)
            for (const auto& ct : d->getChiTiet()) sl[ct.getTenSP()] += ct.getSoLuong();
    std::vector<std::pair<std::string, int>> v(sl.begin(), sl.end());
    std::sort(v.begin(), v.end(), [](const auto& a, const auto& b) { return a.second > b.second; });
    std::vector<std::string> kq;
    for (int i = 0; i < top && i < (int)v.size(); ++i)
        kq.push_back(v[i].first + " (x" + std::to_string(v[i].second) + ")");
    return kq;
}
void ThongKeSanPham::xuatBaoCaoSoLuong() const {
    int tong = 0;
    for (auto* d : donTrongKy())
        if (d->getTrangThai() != TrangThaiDonHang::DA_HUY)
            for (const auto& ct : d->getChiTiet()) tong += ct.getSoLuong();
    std::cout << "TỔNG SẢN PHẨM BÁN RA: " << tong << "\n";
}