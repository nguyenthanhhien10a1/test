#ifndef GIO_HANG_CA_NHAN_H
#define GIO_HANG_CA_NHAN_H

#include "GioHang.h"

class GioHangCaNhan : public GioHang {
private:
    bool daKhoa;
    std::time_t lanCapNhatCuoi;

protected:
    void kiemTraChinhSua() const override;
    void sauKhiChinhSua() noexcept override;

public:
    GioHangCaNhan(const std::string& maGio, const std::string& maKhach,
                  TraCuuSanPhamGioHang traCuu);

    bool xacThucChuSoHuu(const QuyenGioHang& quyen) const;
    bool kiemTraQuyenChinhSua(const QuyenGioHang& quyen) const;
    void khoaGioHang(const QuyenGioHang& quyen);
    std::string getLanCapNhatCuoi(const QuyenGioHang& quyen) const;
};

#endif
