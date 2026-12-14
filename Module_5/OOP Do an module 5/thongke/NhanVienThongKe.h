#pragma once
#include "common/NhanVien.h"
#include "common/IThongKeHeThong.h"
#include "donhang/IDonHangService.h"
#include "common/Ngay.h"
#include <vector>

class DonHang;

class NhanVienThongKe : public NhanVien, public IThongKeHeThong {
protected:
    Ngay tuNgay, denNgay;
    IDonHangService* dichVu;
    std::vector<DonHang*> donTrongKy() const;
public:
    NhanVienThongKe(const std::string& ma, const std::string& ten, IDonHangService* dv, Ngay tu, Ngay den);
    std::vector<DonHang*> locTheoNgay(const Ngay& n) const;
    std::vector<DonHang*> locTheoThang(int thang, int nam) const;
    std::string layChiTietThongKe() const override;
    void lamViec() override;
    std::string getChucVu() const override;
};