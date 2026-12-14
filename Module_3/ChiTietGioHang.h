#ifndef CHI_TIET_GIO_HANG_H
#define CHI_TIET_GIO_HANG_H

#include <memory>
#include <string>
#include <vector>

using namespace std;

// [OOP - TRỪU TƯỢNG] Lớp cha mô tả dữ liệu chung của một dòng sản phẩm trong giỏ.
class ChiTietGioHang {
private:
    string maSanPham, tenSanPham;
    int soLuong;
    double donGia;

protected:
    // Constructor ở phạm vi protected để lớp con khởi tạo phần dữ liệu chung.
    ChiTietGioHang(const string& ma, const string& ten, double gia);

public:
    // Destructor ảo giúp hủy đúng kiểu lớp con khi dùng con trỏ lớp cha.
    // = default để trình biên dịch tạo phần cài đặt.
    virtual ~ChiTietGioHang() = default;
    // [OOP - ĐÓNG GÓI] Getter đọc thuộc tính private. const string& trả tham chiếu chỉ đọc.
    const string& getMaSanPham() const { return maSanPham; }
    const string& getTenSanPham() const { return tenSanPham; }
    int getSoLuong() const { return soLuong; }
    double getDonGia() const { return donGia; }
    double tinhThanhTien() const { return soLuong * donGia; }
    // [OOP - TRỪU TƯỢNG] Hàm thuần ảo (= 0) buộc các lớp cụ thể cung cấp quy tắc kiểm tra.
    virtual bool kiemTraSoLuong(int soLuongMoi) const = 0;
    // [OOP - ĐÓNG GÓI] Setter chỉ thay đổi soLuong sau khi kiểm tra hợp lệ.
    void setSoLuong(int soLuongMoi);
};

using DanhSachChiTietGioHang = vector<unique_ptr<ChiTietGioHang>>;

#endif
