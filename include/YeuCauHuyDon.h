#pragma once

#include "KieuChung.h"
#include <optional>

namespace banhang {

using namespace std;

class YeuCauHuyDon {
    friend class QuanLyDonHang;

private:
    string maYeuCau, maDon, maKhach, lyDo;
    Time thoiDiemGui;
    optional<Time> thoiDiemXuLy;
    KetQuaHuy ketQua = KetQuaHuy::ChoXuLy;
    string nguyenNhanTuChoi;

    void ghiNhanKetQua(KetQuaHuy kq, string lyDoTuChoi, Time luc);

public:
    YeuCauHuyDon(string maYC, string don, string kh,
                string lyDoHuy, Time luc);
    const string& getMaDon() const;
    const string& getMaKhach() const;
    KetQuaHuy getKetQua() const;
    const string& getNguyenNhanTuChoi() const;
};

}
