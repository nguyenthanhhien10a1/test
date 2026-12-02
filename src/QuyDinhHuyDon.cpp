#include "QuyDinhHuyDon.h"

#include <algorithm>
#include <stdexcept>
#include <utility>

using namespace std;

namespace banhang {

QuyDinhHuyDon::QuyDinhHuyDon(int toiDa, int soNgay, vector<string> lyDo)
    : soLanToiDa(toiDa), soNgayXet(soNgay), dsLyDo(move(lyDo)){
    if (soLanToiDa < 0 || soNgayXet <= 0 || dsLyDo.empty()
        || any_of(dsLyDo.begin(), dsLyDo.end(), [](const string& lyDo){
            return lyDo.find_first_not_of(" \t\r\n") == string::npos;
        })){
        throw invalid_argument("Cấu hình hủy đơn không hợp lệ");
    }
}

bool QuyDinhHuyDon::kiemTraNguong(int soLan) const {
    return soLan >= 0 && soLan < soLanToiDa;
}

bool QuyDinhHuyDon::kiemTraLyDo(const string& lyDo) const {
    return find(dsLyDo.begin(), dsLyDo.end(), lyDo) != dsLyDo.end();
}

int QuyDinhHuyDon::getsongayxet() const {
    return this->soNgayXet;
}

}
