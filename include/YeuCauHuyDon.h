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
    const string& getmadon() const;
    const string& getmakhach() const;
    KetQuaHuy getketqua() const;
    const string& getnguyennhantuchoi() const;
};

}
