#include "ThanhToanCOD.h"
#include <utility>

using namespace std;

namespace banhang {

ThanhToanCOD::ThanhToanCOD(string ma, Tien tien) : ThanhToan(move(ma), tien){}

bool ThanhToanCOD::ghiNhanThuTien(const KQThu& kq){
    if (!kq.thanhCong || !kq.daXacThuc || kq.maDon != getmadon()
        || kq.soTien != getsotien() || kq.kenh != "COD"
        || !coNoiDung(kq.maGiaoDich)){
        return false;
    }
    if (gettrangthai() == TrangThaiTien::DaThu){
        return kq.maGiaoDich == this->maPhieuThu;
    }
    if (gettrangthai() != TrangThaiTien::ChuaThu){
        return false;
    }
    this->maPhieuThu = kq.maGiaoDich;
    return chuyenTrangThaiTien(TrangThaiTien::DaThu);
}

bool ThanhToanCOD::xuLyKhiHuy(){
    if (gettrangthai() == TrangThaiTien::DaHuy){
        return true;
    }
    return chuyenTrangThaiTien(TrangThaiTien::DaHuy);
}

}
