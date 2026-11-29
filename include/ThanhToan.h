#pragma once

#include "KieuChung.h"
#include <functional>

namespace banhang {

using GuiYeuCauHoan = std::function<bool(const std::string&, const std::string&, Tien)>;

class ThanhToan {
private:
    std::string maDon;
    Tien soTien;
    TrangThaiTien trangThai = TrangThaiTien::ChuaThu;

protected:
    ThanhToan(std::string ma, Tien tien);
    bool chuyenTrangThaiTien(TrangThaiTien moi);

public:
    virtual ~ThanhToan() = default;
    const std::string& getMaDon() const;
    Tien getSoTien() const;
    TrangThaiTien getTrangThai() const;
    virtual const std::string& getMaHoanTien() const;
    virtual bool coTheXacNhan() const = 0;
    virtual bool ghiNhanThuTien(const KQThu& kq) = 0;
    virtual bool xuLyKhiHuy() = 0;
    virtual bool ghiNhanHoanTien(const KQHoan& kq);
};

class ThanhToanCOD final : public ThanhToan {
private:
    std::string maPhieuThu;

public:
    ThanhToanCOD(std::string ma, Tien tien);
    bool coTheXacNhan() const override;
    bool ghiNhanThuTien(const KQThu& kq) override;
    bool xuLyKhiHuy() override;
};

class ThanhToanOnline : public ThanhToan {
private:
    std::string maGiaoDich, maHoanTien;

protected:
    ThanhToanOnline(std::string ma, Tien tien);
    virtual bool xacMinhGiaoDich(const KQThu& kq) const = 0;
    virtual bool yeuCauHoanTien(const std::string& maHoan) = 0;
    const std::string& getMaGiaoDich() const;

public:
    const std::string& getMaHoanTien() const override;
    bool coTheXacNhan() const override final;
    bool ghiNhanThuTien(const KQThu& kq) override final;
    bool xuLyKhiHuy() override final;
    bool ghiNhanHoanTien(const KQHoan& kq) override final;
};

class ThanhToanChuyenKhoan final : public ThanhToanOnline {
private:
    std::string maNganHang, taiKhoanNhan;
    GuiYeuCauHoan guiHoan;

protected:
    bool xacMinhGiaoDich(const KQThu& kq) const override;
    bool yeuCauHoanTien(const std::string& maHoan) override;

public:
    ThanhToanChuyenKhoan(std::string ma, Tien tien, std::string nganHang,
                        std::string taiKhoan, GuiYeuCauHoan guiHoan = {});
};

class ThanhToanViDienTu final : public ThanhToanOnline {
private:
    std::string nhaCungCap, maViNhan;
    GuiYeuCauHoan guiHoan;

protected:
    bool xacMinhGiaoDich(const KQThu& kq) const override;
    bool yeuCauHoanTien(const std::string& maHoan) override;

public:
    ThanhToanViDienTu(std::string ma, Tien tien, std::string nhaCC,
                      std::string vi, GuiYeuCauHoan guiHoan = {});
};

}
