#ifndef CHI_TIET_GIO_HANG_H
#define CHI_TIET_GIO_HANG_H

#include <string>

class ChiTietGioHang {
private:
    std::string maSanPham;
    std::string tenSanPham;
    int soLuong;
    double donGia;

protected:
    ChiTietGioHang(const std::string& ma, const std::string& ten, double gia);

public:
    virtual ~ChiTietGioHang();

    const std::string& getMaSanPham() const;
    const std::string& getTenSanPham() const;
    int getSoLuong() const;
    double getDonGia() const;
    double tinhThanhTien() const;

    virtual bool kiemTraSoLuong(int soLuongMoi) const = 0;
    void setSoLuong(int soLuongMoi);
};

#endif
