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
    string getmadon() const{
        return this->maDon;
    }
    string getmakhach() const{
        return this->maKhach;
    }
    KetQuaHuy getketqua() const{
        return this->ketQua;
    }
    string getnguyennhantuchoi() const{
        return this->nguyenNhanTuChoi;
    }
};

}
