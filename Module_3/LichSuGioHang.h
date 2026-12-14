#ifndef LICH_SU_GIO_HANG_H
#define LICH_SU_GIO_HANG_H

#include <string>
#include <vector>

using namespace std;

// [OOP - ĐÓNG GÓI] Nhật ký là private. Giỏ ghi nhận thay đổi qua các hàm public.
class LichSuGioHang {
private:
    vector<string> danhSachLichSu;
    // Khởi tạo thuộc tính ngay tại chỗ. vector lịch sử ban đầu rỗng.
    int soLanThayDoi = 0;
    void ghiNhan(const string& noiDung);

public:
    // Các phương thức public ghi đúng loại thay đổi mà giỏ vừa thực hiện.
    void ghiNhanThem(const string& ma, int soLuong);
    void ghiNhanXoa(const string& ma);
    void ghiNhanCapNhat(const string& ma, int soLuongCu, int soLuongMoi);
    void hienThiLichSu() const;
};

#endif
