#pragma once
#include "common/NhanVien.h"
#include "common/IXacNhanTrangThai.h"
#include "donhang/IDonHangService.h"

class DonHang;

// abstract vì còn tinhPhiVanChuyen() pure virtual
class NhanVienGiaoHang : public NhanVien, public IXacNhanTrangThai {
protected:
    std::string bienSoXe;
    IDonHangService* dichVu;
public:
    NhanVienGiaoHang(const std::string& ma, const std::string& ten, std::string bsx, IDonHangService* dv);
    const std::string& getBienSoXe() const;
    void nhanDonGiao(DonHang& don);
    void xacNhanDaGiao(DonHang& don);
    virtual double tinhPhiVanChuyen() const = 0;      // TRỪU TƯỢNG
    void capNhatTrangThai(const std::string& maDon, TrangThaiDonHang tt) override;
    void lamViec() override;
    std::string getChucVu() const override;
};