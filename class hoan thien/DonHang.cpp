#include "DonHang.h"

#include <stdexcept>
#include <utility>

using namespace std;

namespace banhang {

namespace {

bool coNoiDung(const string& chuoi){
    return chuoi.find_first_not_of(" \t\r\n") != string::npos;
}

bool soDienThoaiHopLe(const string& so){
    return so.find_first_of("0123456789") != string::npos
        && so.find_first_not_of("0123456789+().- \t") == string::npos;
}

}

DonHang::DonHang(string ma, string kh, NguoiNhan nh, DSCT ct, unique_ptr<ThanhToan> tt, string maGioHang)
    : maDon(move(ma)), maKhach(move(kh)), maGioHang(move(maGioHang)), nguoiNhan(move(nh)),
      dsChiTiet(move(ct)), thanhToan(move(tt)){
    if (!coNoiDung(maDon) || !coNoiDung(maKhach) || !coNoiDung(nguoiNhan.hoTen)
        || !coNoiDung(nguoiNhan.diaChi)
        || !soDienThoaiHopLe(nguoiNhan.soDienThoai)
        || dsChiTiet.empty()){
        throw invalid_argument("Thiếu thông tin đơn hàng hoặc người nhận");
    }
    Tien tong = tinhTongTien();
    if (!thanhToan || thanhToan->getmadon() != maDon || thanhToan->getsotien() != tong
        || thanhToan->gettrangthai() != TrangThaiTien::ChuaThu){
        throw invalid_argument("Thanh toán ban đầu không khớp đơn hàng");
    }
}

Tien DonHang::tinhTongTien() const{
    return tinhTongChiTiet(this->dsChiTiet);
}

bool DonHang::coTheHuy() const{
    return this->trangThai == TrangThaiDon::ChoXacNhan || this->trangThai == TrangThaiDon::DangDongGoi
        || this->trangThai == TrangThaiDon::DongGoiXong || this->trangThai == TrangThaiDon::ChoShipper;
}

bool DonHang::canHoanKho() const {
    return trangThai == TrangThaiDon::DaHuy && daGiuKho && !daHoanKho;
}

bool DonHang::xacNhan(bool giuKhoThanhCong){
    if (trangThai != TrangThaiDon::ChoXacNhan){
        return false;
    }
    if (giuKhoThanhCong){
        daGiuKho = true;
    }
    if (!daGiuKho || !thanhToan->coTheXacNhan()){
        return false;
    }
    trangThai = TrangThaiDon::DangDongGoi;
    return true;
}

bool DonHang::danhDauHuy(){
    if (!coTheHuy()){
        return false;
    }
    trangThai = TrangThaiDon::DaHuy;
    return true;
}

bool DonHang::chuyenTrangThai(TrangThaiDon moi){
    if (this->trangThai == TrangThaiDon::DaHuy){
        return false;
    }
    if (moi == this->trangThai){
        return true;
    }
    bool hopLe;
    switch (this->trangThai){
    case TrangThaiDon::DangDongGoi:
        hopLe = (moi == TrangThaiDon::DongGoiXong);
        break;
    case TrangThaiDon::DongGoiXong:
        hopLe = (moi == TrangThaiDon::ChoShipper);
        break;
    case TrangThaiDon::ChoShipper:
        hopLe = (moi == TrangThaiDon::DangGiao);
        break;
    case TrangThaiDon::DangGiao:
        hopLe = (moi == TrangThaiDon::DaGiao && this->thanhToan->gettrangthai() == TrangThaiTien::DaThu);
        break;
    default:
        return false;
    }
    if (hopLe){
        this->trangThai = moi;
    }
    return hopLe;
}

}
