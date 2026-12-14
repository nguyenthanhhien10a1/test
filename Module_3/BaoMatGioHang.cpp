#include "BaoMatGioHang.h"

#include <climits>

using namespace std;

// Phương thức kiểm tra chủ sở hữu. const cho biết hàm không sửa đối tượng bảo mật.
bool BaoMatGioHang::kiemTraChuSoHuu(const string& maChuSoHuu, const QuyenGioHang& quyen) const {
    return !maChuSoHuu.empty() && maChuSoHuu == quyen.maKhachHang;
}

// Phiên phải đúng chủ giỏ và có quyền do mô-đun người dùng cung cấp.
bool BaoMatGioHang::kiemTraQuyenThaoTac(const string& maChuSoHuu, const QuyenGioHang& quyen) const {
    return quyen.duocSuDungGioHang && kiemTraChuSoHuu(maChuSoHuu, quyen);
}

// Cập nhật thuộc tính private qua phương thức công khai.
void BaoMatGioHang::ghiNhanTruyCapBiTuChoi() {
    if (soLanTruyCapBiTuChoi < INT_MAX) ++soLanTruyCapBiTuChoi;
}

// Getter trả về giá trị bộ đếm.
int BaoMatGioHang::getSoLanTruyCapBiTuChoi() const {
    return soLanTruyCapBiTuChoi;
}
