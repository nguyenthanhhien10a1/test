#pragma once
#include "thongke/ThongKeTaiChinh.h"
#include "donhang/DonHang.h"
#include <iomanip>
#include <sstream>

class ThongKeDoanhThu : public ThongKeTaiChinh {
public:
    using ThongKeTaiChinh::ThongKeTaiChinh;
    double tinhDoanhThu(const Ngay& tu, const Ngay& den) const {
        double s = 0;
        for (auto* d : dichVu->layDonTheoKhoangThoiGian(tu, den))
            if (d->getTrangThai() == TrangThaiDonHang::DA_GIAO) s += d->getTongTien();
        return s;
    }
    void xuatBaoCaoDoanhThu() const {
        std::cout << "DOANH THU (đơn đã giao): " << std::fixed << std::setprecision(0)
                  << tinhDoanhThu(tuNgay, denNgay) << "đ\n";
    }
    std::string layChiTietThongKe() const override {
        std::ostringstream os; os << std::fixed << std::setprecision(0) << tinhDoanhThu(tuNgay, denNgay);
        return NhanVienThongKe::layChiTietThongKe() + ", doanh thu " + os.str() + "đ";
    }
    std::string getChucVu() const override { return "Thống kê doanh thu"; }
};