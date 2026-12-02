#pragma once

#include "KetNoiMoPhong.h"
#include <iosfwd>

namespace mo_phong {

using namespace std;

struct KetQuaDocDuLieuNhom {
    size_t soDongHopLe = 0;
    size_t soDongLoi = 0;
    bool loiDoc = false;
};

KetQuaDocDuLieuNhom docDuLieuNhom(istream& nguon, banhang::QuanLyDonHang& quanLy,
                                 banhang::Time luc,
                                 ostream& baoLoi);

}
