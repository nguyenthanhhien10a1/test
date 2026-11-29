#pragma once

#include "KieuChung.h"
#include <optional>

namespace banhang {

class YeuCauHuyDon {
    friend class QuanLyDonHang;

private:
    std::string maYeuCau, maDon, maKhach, lyDo;
    Time thoiDiemGui;
    std::optional<Time> thoiDiemXuLy;
    KetQuaHuy ketQua = KetQuaHuy::ChoXuLy;
    std::string nguyenNhanTuChoi;

    void ghiNhanKetQua(KetQuaHuy kq, std::string lyDoTuChoi, Time luc);

public:
    YeuCauHuyDon(std::string maYC, std::string don, std::string kh,
                std::string lyDoHuy, Time luc);
    const std::string& getMaDon() const;
    const std::string& getMaKhach() const;
    KetQuaHuy getKetQua() const;
    const std::string& getNguyenNhanTuChoi() const;
};

}
