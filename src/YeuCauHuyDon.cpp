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

const string& YeuCauHuyDon::getMaDon() const { return maDon; }
const string& YeuCauHuyDon::getMaKhach() const { return maKhach; }
KetQuaHuy YeuCauHuyDon::getKetQua() const { return ketQua; }
const string& YeuCauHuyDon::getNguyenNhanTuChoi() const { return nguyenNhanTuChoi; }

}
