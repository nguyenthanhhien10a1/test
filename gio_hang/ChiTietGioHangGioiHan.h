#ifndef CHI_TIET_GIO_HANG_GIOI_HAN_H
#define CHI_TIET_GIO_HANG_GIOI_HAN_H

#include "ChiTietGioHang.h"

class ChiTietGioHangGioiHan : public ChiTietGioHang {
private:
    int gioiHanMoiDon;

public:
    ChiTietGioHangGioiHan(const std::string& ma, const std::string& ten, int soLuong,
                         double gia, int gioiHan);

    bool kiemTraGioiHan(int soLuong) const;
    bool kiemTraSoLuong(int soLuong) const override;
};

#endif
