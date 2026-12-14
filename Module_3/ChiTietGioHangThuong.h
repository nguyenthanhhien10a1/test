#ifndef CHI_TIET_GIO_HANG_THUONG_H
#define CHI_TIET_GIO_HANG_THUONG_H

#include "ChiTietGioHang.h"

using namespace std;

// [OOP - KẾ THỪA] ChiTietGioHangThuong kế thừa công khai ChiTietGioHang.
class ChiTietGioHangThuong : public ChiTietGioHang {
private:
    int tonKhoLanCuoi;

protected:
    // Constructor protected chuẩn bị dữ liệu để lớp con có thể áp dụng quy tắc riêng.
    ChiTietGioHangThuong(const string& ma, const string& ten, double gia, int tonKho);

public:
    // Constructor public tạo đầy đủ một chi tiết thường.
    ChiTietGioHangThuong(const string& ma, const string& ten, int soLuong, double gia, int tonKho);
    bool kiemTraTonKho(int soLuong) const;
    // [OOP - ĐA HÌNH] override ghi đè hàm ảo để kiểm tra theo tồn kho.
    bool kiemTraSoLuong(int soLuong) const override;
};

#endif
