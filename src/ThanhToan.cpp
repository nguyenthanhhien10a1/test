#include "ThanhToan.h"
#include <stdexcept>
#include <utility>

using namespace std;

namespace banhang {

ThanhToan::ThanhToan(string ma, Tien tien) : maDon(move(ma)), soTien(tien){
    if (maDon.empty() || soTien < 0){
        throw invalid_argument("Mã đơn hoặc số tiền thanh toán không hợp lệ");
    }
}

const string& ThanhToan::getmadon() const {
    return this->maDon;
}

Tien ThanhToan::getsotien() const {
    return this->soTien;
}

TrangThaiTien ThanhToan::gettrangthai() const {
    return this->trangThai;
}

const string& ThanhToan::getmahoantien() const {
    static const string maRong;
    return maRong;
}

bool ThanhToan::chuyenTrangThaiTien(TrangThaiTien moi){
    using TT = TrangThaiTien;
    bool hopLe = (trangThai == TT::ChuaThu && (moi == TT::DaThu || moi == TT::DaHuy))
        || (trangThai == TT::DaHuy && moi == TT::DaThu)
        || (trangThai == TT::DaThu && moi == TT::DangHoan)
        || (trangThai == TT::DangHoan && moi == TT::DaHoan);
    if (hopLe){
        trangThai = moi;
    }
    return hopLe;
}

bool ThanhToan::ghiNhanHoanTien(const KQHoan&){
    return false;
}

}
