#ifndef CHI_TIET_GIO_HANG_THUONG_H
#define CHI_TIET_GIO_HANG_THUONG_H

#include "ChiTietGioHang.h"

class ChiTietGioHangThuong : public ChiTietGioHang {
private:
    int tonKhoLanCuoi;

public:
    ChiTietGioHangThuong(const std::string& ma, const std::string& ten, int soLuong,
                        double gia, int tonKho);

    bool kiemTraTonKho(int soLuong) const;
    bool kiemTraSoLuong(int soLuong) const override;
};

#endif
