#pragma once
#include "thongke/ThongKeVanHanh.h"
#include <vector>
#include <string>

class ThongKeSanPham : public ThongKeVanHanh {
public:
    using ThongKeVanHanh::ThongKeVanHanh;
    std::vector<std::string> topSanPhamBanChay(int top) const;
    void xuatBaoCaoSoLuong() const;
    std::string getChucVu() const override { return "Thống kê sản phẩm"; }
};