#ifndef GIO_HANG_MUA_NGAY_H
#define GIO_HANG_MUA_NGAY_H

#include "GioHang.h"

class GioHangMuaNgay : public GioHang {
private:
    bool daXacNhan;
    std::string thoiDiemTao;

protected:
    void kiemTraChinhSua() const override;
    void kiemTraTruocDatHang(const QuyenGioHang& quyen) const override;
    void sauKhiDatHang() noexcept override;

public:
    GioHangMuaNgay(const std::string& maGio, const std::string& maKhach,
                  TraCuuSanPhamGioHang traCuu);

    bool kiemTraMotSanPham(const QuyenGioHang& quyen) const;
    bool xacNhanMuaNgay(const QuyenGioHang& quyen, const TaoDonTuGioHang& taoDon);
    void huyMuaNgay(const QuyenGioHang& quyen);
    const std::string& getThoiDiemTao(const QuyenGioHang& quyen) const;
};

#endif
