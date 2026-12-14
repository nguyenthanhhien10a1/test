#pragma once
#include "vanchuyen/GiaoHangDuongDai.h"
#include "donhang/DonHang.h"
#include <iostream>

class GiaoHangNgoaiThanh : public GiaoHangDuongDai {
public:
    using GiaoHangDuongDai::GiaoHangDuongDai;
    void giaoChuyenNgan(DonHang& don) {
        std::cout << "  Chuyến ngắn ngoại thành, đi về trong ngày\n";
        nhanDonGiao(don); xacNhanDaGiao(don);
    }
    std::string getChucVu() const override { return "Giao hàng ngoại thành"; }
};