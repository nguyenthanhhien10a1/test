#include "YeuCauHuyDon.h"

#include <stdexcept>
#include <utility>

using namespace std;

namespace banhang {

YeuCauHuyDon::YeuCauHuyDon(string maYC, string don, string kh, string lyDoHuy, Time luc)
    : maYeuCau(move(maYC)), maDon(move(don)), maKhach(move(kh)),
      lyDo(move(lyDoHuy)), thoiDiemGui(luc){
    if (maYeuCau.find_first_not_of(" \t\r\n") == string::npos){
        throw invalid_argument("Thiếu mã yêu cầu hủy");
    }
}

void YeuCauHuyDon::ghiNhanKetQua(KetQuaHuy kq, string lyDoTuChoi, Time luc){
    ketQua = kq;
    nguyenNhanTuChoi = move(lyDoTuChoi);
    thoiDiemXuLy = luc;
}

const string& YeuCauHuyDon::getmadon() const {
    return this->maDon;
}

const string& YeuCauHuyDon::getmakhach() const {
    return this->maKhach;
}

KetQuaHuy YeuCauHuyDon::getketqua() const {
    return this->ketQua;
}

const string& YeuCauHuyDon::getnguyennhantuchoi() const {
    return this->nguyenNhanTuChoi;
}

}
