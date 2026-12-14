#include "LichSuGioHang.h"

#include <climits>
#include <iostream>
#include <stdexcept>

using namespace std;

// Hàm private dùng chung để thêm nội dung vào vector rồi tăng bộ đếm.
void LichSuGioHang::ghiNhan(const string& noiDung) {
    if (soLanThayDoi == INT_MAX) {
        throw overflow_error("Số mục lịch sử vượt phạm vi cho phép.");
    }
    danhSachLichSu.push_back(noiDung);
    ++soLanThayDoi;
}

void LichSuGioHang::ghiNhanThem(const string& ma, int soLuong) {
    ghiNhan("Thêm " + ma + " | Số lượng thêm: " + to_string(soLuong));
}

void LichSuGioHang::ghiNhanXoa(const string& ma) {
    ghiNhan("Xóa " + ma);
}

void LichSuGioHang::ghiNhanCapNhat(const string& ma, int soLuongCu, int soLuongMoi) {
    ghiNhan("Cập nhật " + ma + " | " + to_string(soLuongCu) + " → " + to_string(soLuongMoi));
}

// Vòng lặp for theo phạm vi đọc từng mục và in vào Terminal.
void LichSuGioHang::hienThiLichSu() const {
    cout << "Số lần thay đổi giỏ: " << soLanThayDoi << '\n';
    for (const auto& noiDung : danhSachLichSu) cout << "- " << noiDung << '\n';
}
