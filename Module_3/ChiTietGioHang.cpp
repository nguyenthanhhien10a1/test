#include "ChiTietGioHang.h"

#include <cmath>
#include <limits>
#include <stdexcept>

using namespace std;

// Constructor sử dụng danh sách khởi tạo. Dữ liệu sai làm quá trình tạo đối tượng thất bại.
ChiTietGioHang::ChiTietGioHang(const string& ma, const string& ten, double gia)
    : maSanPham(ma), tenSanPham(ten), soLuong(0), donGia(gia) {
    if (ma.empty() || ten.empty() || !isfinite(gia) || gia < 0 ||
        gia > numeric_limits<double>::max() / numeric_limits<int>::max()) {
        throw invalid_argument("Thông tin sản phẩm hoặc đơn giá không hợp lệ.");
    }
}

// [OOP - ĐA HÌNH] Setter gọi hàm ảo kiemTraSoLuong() theo kiểu thực tế của chi tiết.
// throw báo lỗi lên nơi gọi và giữ nguyên số lượng cũ.
void ChiTietGioHang::setSoLuong(int soLuongMoi) {
    if (!kiemTraSoLuong(soLuongMoi)) {
        throw invalid_argument("Số lượng phải lớn hơn 0 và trong mức tồn kho, giới hạn mua.");
    }
    soLuong = soLuongMoi;
}
