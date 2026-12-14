#pragma once
#include "common/NhanVien.h"
#include "common/IXacNhanTrangThai.h"
#include "donhang/IDonHangService.h"

class DonHang;

class NhanVienDongGoi : public NhanVien, public IXacNhanTrangThai {
protected:
    int soDonDong = 0;                 // # dùng chung nhánh
    IDonHangService* dichVu;           // quan sát, không sở hữu
public:
    NhanVienDongGoi(const std::string& maNV, const std::string& ten, IDonHangService* dv);
    int getSoDonDong() const;
    void batDauDongGoi(DonHang& don);
    void hoanTatDongGoi(DonHang& don);
    void capNhatTrangThai(const std::string& maDon, TrangThaiDonHang tt) override;
    void lamViec() override;
    std::string getChucVu() const override;
};