#include "DonHang.h"

#include <limits>
#include <stdexcept>
#include <utility>

using namespace std;

namespace banhang {

namespace {

bool soDienThoaiHopLe(const string& so){
    return so.find_first_of("0123456789") != string::npos
        && so.find_first_not_of("0123456789+().- \t") == string::npos;
}

}

Tien tinhTongThanhToan(const DSCT& chiTiet, Tien phiVanChuyen){
    if (phiVanChuyen < 0){
        throw invalid_argument("Phí vận chuyển không được âm");
    }
    Tien tienHang = tinhTongChiTiet(chiTiet);
    if (phiVanChuyen > numeric_limits<Tien>::max() - tienHang){
        throw overflow_error("Tổng thanh toán vượt phạm vi int64_t");
    }
    return tienHang + phiVanChuyen;
}

DonHang::DonHang(string maDon, string maKhach, NguoiNhan nguoiNhan, DSCT dsChiTiet,
                 unique_ptr<ThanhToan> thanhToan, string maGioHang, Tien phiVanChuyen)
    : maDon(move(maDon)), maKhach(move(maKhach)), maGioHang(move(maGioHang)),
      nguoiNhan(move(nguoiNhan)), dsChiTiet(move(dsChiTiet)),
      phiVanChuyen(phiVanChuyen), thanhToan(move(thanhToan)){
    if (!coNoiDung(this->maDon) || !coNoiDung(this->maKhach) || this->dsChiTiet.empty()){
        throw invalid_argument("Thiếu thông tin đơn hàng hoặc người nhận");
    }
    if (!coNoiDung(this->nguoiNhan.hoTen) || !coNoiDung(this->nguoiNhan.diaChi)
        || !soDienThoaiHopLe(this->nguoiNhan.soDienThoai)){
        throw invalid_argument("Thiếu thông tin đơn hàng hoặc người nhận");
    }
    Tien tong = tinhTongTien();
    if (!this->thanhToan || this->thanhToan->getmadon() != this->maDon
        || this->thanhToan->getsotien() != tong
        || this->thanhToan->gettrangthai() != TrangThaiTien::ChuaThu){
        throw invalid_argument("Thanh toán ban đầu không khớp đơn hàng");
    }
}

bool DonHang::coTheHuy() const{
    return this->trangThai == TrangThaiDon::ChoXacNhan || this->trangThai == TrangThaiDon::ChoDongGoi
        || this->trangThai == TrangThaiDon::DangDongGoi
        || this->trangThai == TrangThaiDon::DongGoiXong || this->trangThai == TrangThaiDon::ChoShipper;
}

bool DonHang::canHoanKho() const {
    return this->trangThai == TrangThaiDon::DaHuy && this->daGiuKho && !this->daHoanKho;
}

bool DonHang::xacNhan(bool giuKhoThanhCong){
    if (this->trangThai != TrangThaiDon::ChoXacNhan){
        return false;
    }
    if (giuKhoThanhCong){
        this->daGiuKho = true;
    }
    if (!this->daGiuKho || !this->thanhToan->coTheXacNhan()){
        return false;
    }
    this->trangThai = TrangThaiDon::ChoDongGoi;
    return true;
}

bool DonHang::danhDauHuy(){
    if (!coTheHuy()){
        return false;
    }
    this->trangThai = TrangThaiDon::DaHuy;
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
    case TrangThaiDon::ChoDongGoi:
        hopLe = (moi == TrangThaiDon::DangDongGoi);
        break;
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
