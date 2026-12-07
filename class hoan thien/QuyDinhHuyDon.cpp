#include "QuyDinhHuyDon.h"

#include <stdexcept>
#include <utility>

using namespace std;

namespace banhang {

QuyDinhHuyDon::QuyDinhHuyDon(int toiDa, int soNgay, vector<string> lyDo)
    : soLanToiDa(toiDa), soNgayXet(soNgay), dsLyDo(move(lyDo)){
    if (this->soLanToiDa < 0 || this->soNgayXet <= 0 || this->dsLyDo.empty()){
        throw invalid_argument("Cấu hình hủy đơn không hợp lệ");
    }
    for (const string& lyDoHuy : this->dsLyDo){
        if (lyDoHuy.find_first_not_of(" \t\r\n") == string::npos){
            throw invalid_argument("Cấu hình hủy đơn không hợp lệ");
        }
    }
}

bool QuyDinhHuyDon::kiemTraNguong(int soLan) const {
    return soLan >= 0 && soLan < this->soLanToiDa;
}

bool QuyDinhHuyDon::kiemTraLyDo(const string& lyDo) const {
    for (const string& lyDoHuy : this->dsLyDo){
        if (lyDoHuy == lyDo){
            return true;
        }
    }
    return false;
}

}
