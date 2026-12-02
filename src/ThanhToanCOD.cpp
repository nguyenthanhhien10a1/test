#include "ThanhToanCOD.h"
#include <utility>

using namespace std;

namespace banhang {

ThanhToanCOD::ThanhToanCOD(string ma, Tien tien) : ThanhToan(move(ma), tien){}

bool ThanhToanCOD::coTheXacNhan() const {
    return gettrangthai() == TrangThaiTien::ChuaThu;
}

bool ThanhToanCOD::ghiNhanThuTien(const KQThu& kq){
    if (!kq.thanhCong || !kq.daXacThuc || kq.maDon != getmadon()
        || kq.soTien != getsotien() || kq.kenh != "COD"
        || kq.maGiaoDich.find_first_not_of(" \t\r\n") == string::npos){
        return false;
    }
    if (gettrangthai() == TrangThaiTien::DaThu){
        return kq.maGiaoDich == maPhieuThu;
    }
    if (gettrangthai() != TrangThaiTien::ChuaThu){
        return false;
    }
    maPhieuThu = kq.maGiaoDich;
    return chuyenTrangThaiTien(TrangThaiTien::DaThu);
}

bool ThanhToanCOD::xuLyKhiHuy(){
    return gettrangthai() == TrangThaiTien::DaHuy
        || chuyenTrangThaiTien(TrangThaiTien::DaHuy);
}

}
