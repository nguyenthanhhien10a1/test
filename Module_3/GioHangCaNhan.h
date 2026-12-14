#ifndef GIO_HANG_CA_NHAN_H
#define GIO_HANG_CA_NHAN_H

#include "GioHang.h"

using namespace std;

// [OOP - KẾ THỪA] GioHangCaNhan kế thừa GioHang và bổ sung trạng thái khóa.
class GioHangCaNhan : public GioHang {
private:
    bool daKhoa;
    // time_t là kiểu lưu thời điểm của thư viện <ctime>.
    time_t lanCapNhatCuoi;

protected:
    // [OOP - ĐA HÌNH] override cung cấp quy tắc chỉnh sửa riêng cho giỏ cá nhân.
    const char* lyDoKhongTheChinhSua() const override;
    void sauKhiChinhSua() override;

public:
    // Constructor của giỏ cá nhân.
    GioHangCaNhan(const string& maGio, const string& maKhach, TraCuuSanPhamGioHang traCuu);
    bool xacThucChuSoHuu(const QuyenGioHang& quyen) const;
    bool kiemTraQuyenChinhSua(const QuyenGioHang& quyen) const;
    // Thay đổi trạng thái khóa qua một thao tác có kiểm tra quyền.
    void khoaGioHang(const QuyenGioHang& quyen);
    // Getter thời điểm cập nhật gần nhất.
    string getLanCapNhatCuoi(const QuyenGioHang& quyen) const;
};

#endif
