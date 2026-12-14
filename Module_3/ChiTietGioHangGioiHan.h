#ifndef CHI_TIET_GIO_HANG_GIOI_HAN_H
#define CHI_TIET_GIO_HANG_GIOI_HAN_H

#include "ChiTietGioHangThuong.h"

using namespace std;

// [OOP - KẾ THỪA] Chi tiết giới hạn kế thừa chi tiết thường và dùng lại quy tắc tồn kho.
class ChiTietGioHangGioiHan : public ChiTietGioHangThuong {
private:
    int gioiHanMoiDon;

public:
    // Constructor nhận cả tồn kho và số lượng tối đa mỗi đơn.
    ChiTietGioHangGioiHan(const string& ma, const string& ten, int soLuong,
                         double gia, int tonKho, int gioiHan);
    bool kiemTraGioiHan(int soLuong) const;
    // [OOP - ĐA HÌNH] Bản ghi đè kiểm tra cả tồn kho và giới hạn mỗi đơn.
    bool kiemTraSoLuong(int soLuong) const override;
};

#endif
