#pragma once

#include "TiengViet.h"
#include <iostream>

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

    void Xuat() const{
        batTiengViet();
        cout << "Yêu cầu hủy " << this->maYeuCau << " của đơn " << this->maDon << '\n';
        cout << "Lý do hủy: " << this->lyDo << '\n';
        switch (this->ketQua){
        case KetQuaHuy::ChoXuLy:
            cout << "Đang chờ xử lý.\n";
            break;
        case KetQuaHuy::ChapNhan:
            cout << "Đã chấp nhận hủy.\n";
            break;
        case KetQuaHuy::TuChoi:
            cout << "Từ chối. " << this->nguyenNhanTuChoi << '\n';
            break;
        }
    }
};

}
