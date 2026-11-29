#include "DonHang.h"

#include <limits>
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

ChiTietDonHang::ChiTietDonHang(string ma, string ten, int sl, Tien gia)
    : maSP(move(ma)), tenSPLucDat(move(ten)), soLuong(sl), donGiaLucDat(gia){
    if (!coNoiDung(maSP) || !coNoiDung(tenSPLucDat) || soLuong <= 0 || donGiaLucDat < 0){
        throw invalid_argument("Chi tiết sản phẩm không hợp lệ");
    }
}

const string& ChiTietDonHang::getMaSP() const { return maSP; }
const string& ChiTietDonHang::getTenSP() const { return tenSPLucDat; }
int ChiTietDonHang::getSoLuong() const { return soLuong; }
Tien ChiTietDonHang::getDonGia() const { return donGiaLucDat; }

Tien ChiTietDonHang::tinhThanhTien() const {
    if (donGiaLucDat > numeric_limits<Tien>::max() / soLuong){
        throw overflow_error("Thành tiền vượt phạm vi int64_t");
    }
    return donGiaLucDat * soLuong;
}

Tien tinhTongChiTiet(const DSCT& dsChiTiet){
    Tien tong = 0;
    for (const auto& ct : dsChiTiet){
        Tien tien = ct.tinhThanhTien();
        if (tien > numeric_limits<Tien>::max() - tong){
            throw overflow_error("Tổng tiền vượt phạm vi int64_t");
        }
        tong += tien;
    }
    return tong;
}

DonHang::DonHang(string ma, string kh, NguoiNhan nh, DSCT ct, unique_ptr<ThanhToan> tt)
    : maDon(move(ma)), maKhach(move(kh)), nguoiNhan(move(nh)),
      dsChiTiet(move(ct)), thanhToan(move(tt)){
    if (!coNoiDung(maDon) || !coNoiDung(maKhach) || !coNoiDung(nguoiNhan.hoTen)
        || !coNoiDung(nguoiNhan.diaChi)
        || !soDienThoaiHopLe(nguoiNhan.soDienThoai)
        || dsChiTiet.empty()){
        throw invalid_argument("Thiếu thông tin đơn hàng hoặc người nhận");
    }
    Tien tong = tinhTongTien();
    if (!thanhToan || thanhToan->getMaDon() != maDon || thanhToan->getSoTien() != tong
        || thanhToan->getTrangThai() != TrangThaiTien::ChuaThu){
        throw invalid_argument("Thanh toán ban đầu không khớp đơn hàng");
    }
}

const string& DonHang::getMaDon() const { return maDon; }
const string& DonHang::getMaKhach() const { return maKhach; }
const NguoiNhan& DonHang::getNguoiNhan() const { return nguoiNhan; }
TrangThaiDon DonHang::getTrangThai() const { return trangThai; }
const DSCT& DonHang::getChiTiet() const { return dsChiTiet; }
const ThanhToan& DonHang::getThanhToan() const { return *thanhToan; }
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
            && thanhToan->getTrangThai() == TrangThaiTien::DaThu);
    if (hopLe){
        trangThai = moi;
    }
    return hopLe;
}

}
