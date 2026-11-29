#pragma once

#include "KetNoiMoPhong.h"
#include <iosfwd>

namespace mo_phong {

using namespace std;

struct KetQuaDocDuLieuNhom {
    // Ánh xạ mã tham chiếu trong file sang mã đơn nội bộ.
    map<string, string> maDon;
    size_t soDongHopLe = 0;
    size_t soDongLoi = 0;
    bool loiDoc = false;
};

KetQuaDocDuLieuNhom docDuLieuNhom(istream& nguon, banhang::QuanLyDonHang& quanLy,
                                 const CauHinhCuaHang& cauHinh, banhang::Time luc,
                                 ostream& baoLoi);

}
