#include "YeuCauHuyDon.h"

#include <stdexcept>
#include <utility>

using namespace std;

namespace banhang {

YeuCauHuyDon::YeuCauHuyDon(string maYC, string don, string kh, string lyDoHuy, Time luc)
    : maYeuCau(move(maYC)), maDon(move(don)), maKhach(move(kh)),
      lyDo(move(lyDoHuy)), thoiDiemGui(luc){
    if (!coNoiDung(this->maYeuCau)){
        throw invalid_argument("Thiếu mã yêu cầu hủy");
    }
}

void YeuCauHuyDon::ghiNhanKetQua(KetQuaHuy kq, string lyDoTuChoi, Time luc){
    this->ketQua = kq;
    this->nguyenNhanTuChoi = move(lyDoTuChoi);
    this->thoiDiemXuLy = luc;
}

}
