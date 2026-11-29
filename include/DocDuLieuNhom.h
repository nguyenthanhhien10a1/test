#pragma once

#include "KetNoiMoPhong.h"
#include <iosfwd>

namespace mo_phong {

struct KetQuaDocDuLieuNhom {
    // Ánh xạ mã tham chiếu trong file sang mã đơn nội bộ.
    std::map<std::string, std::string> maDon;
    std::size_t soDongHopLe = 0;
    std::size_t soDongLoi = 0;
    bool loiDoc = false;
};

KetQuaDocDuLieuNhom docDuLieuNhom(std::istream& nguon, banhang::QuanLyDonHang& quanLy,
                                 const CauHinhCuaHang& cauHinh, banhang::Time luc,
                                 std::ostream& baoLoi);

}
