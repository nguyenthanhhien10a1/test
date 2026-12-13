#include "ThanhToan.h"
#include <stdexcept>
#include <utility>

using namespace std;

namespace banhang {

ThanhToan::ThanhToan(string ma, Tien tien) : maDon(move(ma)), soTien(tien){
    if (!coNoiDung(this->maDon) || this->soTien < 0){
        throw invalid_argument("Mã đơn hoặc số tiền thanh toán không hợp lệ");
    }
}

bool ThanhToan::chuyenTrangThaiTien(TrangThaiTien moi){
    bool hopLe;
    switch (this->trangThai){
    case TrangThaiTien::ChuaThu:
        hopLe = (moi == TrangThaiTien::DaThu || moi == TrangThaiTien::DaHuy);
        break;
    case TrangThaiTien::DaHuy:
        hopLe = (moi == TrangThaiTien::DaThu);
        break;
    case TrangThaiTien::DaThu:
        hopLe = (moi == TrangThaiTien::DangHoan);
        break;
    case TrangThaiTien::DangHoan:
        hopLe = (moi == TrangThaiTien::DaHoan);
        break;
    default:
        return false;
    }
    if (hopLe){
        this->trangThai = moi;
    }
    return hopLe;
}

bool ThanhToan::ghiNhanHoanTien(const KQHoan&){
    return false;
}

}
