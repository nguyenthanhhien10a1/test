#ifndef GIO_HANG_MUA_NGAY_H
#define GIO_HANG_MUA_NGAY_H

#include "GioHangCaNhan.h"

using namespace std;

// [OOP - KẾ THỪA] GioHangMuaNgay kế thừa GioHangCaNhan và dùng lại cơ chế khóa.
class GioHangMuaNgay : public GioHangCaNhan {
private:
    bool daXacNhan;
    string thoiDiemTao;

protected:
    // [OOP - ĐA HÌNH] Giỏ mua ngay ghi đè các quy tắc chỉnh sửa và đặt hàng.
    const char* lyDoKhongTheChinhSua() const override;
    void kiemTraLoaiGioTruocDatHang(const QuyenGioHang& quyen) const override;
    void sauKhiDatHang() override;

public:
    // Constructor của giỏ mua ngay.
    GioHangMuaNgay(const string& maGio, const string& maKhach, TraCuuSanPhamGioHang traCuu);
    bool kiemTraMotSanPham(const QuyenGioHang& quyen) const;
    bool xacNhanMuaNgay(const QuyenGioHang& quyen, const TaoDonTuGioHang& taoDon);
    string xacNhanMuaNgayLayMa(const QuyenGioHang& quyen, const TaoDonTuGioHangCoMa& taoDon);
    void huyMuaNgay(const QuyenGioHang& quyen);
    // Getter thời điểm tạo. Trả tham chiếu chỉ đọc sau khi kiểm tra quyền.
    const string& getThoiDiemTao(const QuyenGioHang& quyen) const;
};

#endif
