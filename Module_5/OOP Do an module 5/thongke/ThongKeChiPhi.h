#pragma once
#include "thongke/ThongKeTaiChinh.h"
#include "donhang/DonHang.h"
#include <sstream>
#include <iomanip>

class ThongKeChiPhi : public ThongKeTaiChinh {
public:
    using ThongKeTaiChinh::ThongKeTaiChinh;
    double tinhChiPhiVanChuyen(const Ngay& tu, const Ngay& den) const {
        double s = 0;
        for (auto* d : dichVu->layDonTheoKhoangThoiGian(tu, den))
            if (d->getTrangThai() != TrangThaiDonHang::DA_HUY) s += d->getPhiVanChuyen();
        return s;
    }
    std::string layChiTietThongKe() const override {
        std::ostringstream os; os << std::fixed << std::setprecision(0) << tinhChiPhiVanChuyen(tuNgay, denNgay);
        return NhanVienThongKe::layChiTietThongKe() + ", chi phí vận chuyển " + os.str() + "đ";
    }
    std::string getChucVu() const override { return "Thống kê chi phí"; }
};