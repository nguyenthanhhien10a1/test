#ifndef BAO_MAT_GIO_HANG_H
#define BAO_MAT_GIO_HANG_H

#include "KetNoiGioHang.h"

#include <string>

using namespace std;

// Lớp hỗ trợ bảo mật. Mỗi giỏ có một đối tượng để theo dõi quyền và lỗi truy cập.
class BaoMatGioHang {
private:
    // [OOP - ĐÓNG GÓI] Bộ đếm là private và bắt đầu bằng 0.
    int soLanTruyCapBiTuChoi = 0;

public:
    bool kiemTraChuSoHuu(const string& maChuSoHuu, const QuyenGioHang& quyen) const;
    bool kiemTraQuyenThaoTac(const string& maChuSoHuu, const QuyenGioHang& quyen) const;
    void ghiNhanTruyCapBiTuChoi();
    // Getter chỉ đọc bộ đếm.
    int getSoLanTruyCapBiTuChoi() const;
};

#endif
