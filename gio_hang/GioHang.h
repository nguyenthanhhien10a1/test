#ifndef GIO_HANG_H
#define GIO_HANG_H

#include "ChiTietGioHang.h"
#include "KetNoiGioHang.h"

#include <cstddef>
#include <ctime>
#include <memory>
#include <string>
#include <vector>

class GioHang {
private:
    std::string maGioHang;
    std::string maKhachHang;
    std::vector<std::unique_ptr<ChiTietGioHang>> danhSachSanPham;
    TraCuuSanPhamGioHang traCuuSanPham;

    std::vector<std::unique_ptr<ChiTietGioHang>>::iterator timSanPham(const std::string& ma);
    std::unique_ptr<ChiTietGioHang> taoChiTiet(const std::string& ma, int soLuong,
                                             const ChiTietGioHang* chiTietCu) const;

protected:
    GioHang(const std::string& maGio, const std::string& maKhach,
            TraCuuSanPhamGioHang traCuu);

    bool laChuSoHuu(const QuyenGioHang& quyen) const;
    void kiemTraTruyCap(const QuyenGioHang& quyen) const;
    static std::string dinhDangThoiGian(std::time_t thoiDiem);
    std::size_t soDongSanPham() const;
    virtual void kiemTraChinhSua() const = 0;
    virtual void sauKhiChinhSua() noexcept;
    virtual void kiemTraTruocDatHang(const QuyenGioHang& quyen) const;
    virtual void sauKhiDatHang() noexcept;

public:
    virtual ~GioHang();

    const std::string& getMaKhachHang() const;
    void themSanPham(const QuyenGioHang& quyen, const std::string& ma, int soLuong);
    void xoaSanPham(const QuyenGioHang& quyen, const std::string& ma);
    void capNhatSoLuong(const QuyenGioHang& quyen, const std::string& ma, int soLuong);
    double tinhTongTien(const QuyenGioHang& quyen) const;
    void hienThiGioHang(const QuyenGioHang& quyen) const;
    bool kiemTraGioHang(const QuyenGioHang& quyen) const;
    void xoaToanBoGioHang(const QuyenGioHang& quyen);
    bool datHang(const QuyenGioHang& quyen, const TaoDonTuGioHang& taoDon);
};

#endif
