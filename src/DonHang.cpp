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

const string& DonHang::getmadon() const {
    return this->maDon;
}

const string& DonHang::getmagiohang() const {
    return this->maGioHang;
}

const string& DonHang::getmakhach() const {
    return this->maKhach;
}

const NguoiNhan& DonHang::getnguoinhan() const {
    return this->nguoiNhan;
}

TrangThaiDon DonHang::gettrangthai() const {
    return this->trangThai;
}

const DSCT& DonHang::getchitiet() const {
    return this->dsChiTiet;
}

const ThanhToan& DonHang::getthanhtoan() const {
    return *this->thanhToan;
}

Tien DonHang::tinhTongTien() const { return tinhTongChiTiet(dsChiTiet); }

bool DonHang::coTheHuy() const {
    using TT = TrangThaiDon;
    return trangThai == TT::ChoXacNhan || trangThai == TT::DangDongGoi
        || trangThai == TT::DongGoiXong || trangThai == TT::ChoShipper;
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
    using TT = TrangThaiDon;
    if (trangThai == TT::DaHuy || moi == TT::DaHuy){
        return false;
    }
    if (moi == trangThai){
        return true;
    }
    bool hopLe = (trangThai == TT::DangDongGoi && moi == TT::DongGoiXong)
        || (trangThai == TT::DongGoiXong && moi == TT::ChoShipper)
        || (trangThai == TT::ChoShipper && moi == TT::DangGiao)
        || (trangThai == TT::DangGiao && moi == TT::DaGiao
            && thanhToan->gettrangthai() == TrangThaiTien::DaThu);
    if (hopLe){
        trangThai = moi;
    }
    return hopLe;
}

}
