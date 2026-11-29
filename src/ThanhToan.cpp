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

const string& ThanhToan::getMaDon() const { return maDon; }
Tien ThanhToan::getSoTien() const { return soTien; }
TrangThaiTien ThanhToan::getTrangThai() const { return trangThai; }

const string& ThanhToan::getMaHoanTien() const {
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

ThanhToanCOD::ThanhToanCOD(string ma, Tien tien) : ThanhToan(move(ma), tien){}

bool ThanhToanCOD::coTheXacNhan() const {
    return getTrangThai() == TrangThaiTien::ChuaThu;
}

bool ThanhToanCOD::ghiNhanThuTien(const KQThu& kq){
    if (!kq.thanhCong || !kq.daXacThuc || kq.maDon != getMaDon()
        || kq.soTien != getSoTien() || kq.kenh != "COD"
        || kq.maGiaoDich.find_first_not_of(" \t\r\n") == string::npos){
        return false;
    }
    if (getTrangThai() == TrangThaiTien::DaThu){
        return kq.maGiaoDich == maPhieuThu;
    }
    if (getTrangThai() != TrangThaiTien::ChuaThu){
        return false;
    }
    maPhieuThu = kq.maGiaoDich;
    return chuyenTrangThaiTien(TrangThaiTien::DaThu);
}

bool ThanhToanCOD::xuLyKhiHuy(){
    return getTrangThai() == TrangThaiTien::DaHuy
        || chuyenTrangThaiTien(TrangThaiTien::DaHuy);
}

ThanhToanOnline::ThanhToanOnline(string ma, Tien tien) : ThanhToan(move(ma), tien){}

const string& ThanhToanOnline::getMaGiaoDich() const { return maGiaoDich; }
const string& ThanhToanOnline::getMaHoanTien() const { return maHoanTien; }

bool ThanhToanOnline::coTheXacNhan() const {
    return getTrangThai() == TrangThaiTien::DaThu;
}

bool ThanhToanOnline::ghiNhanThuTien(const KQThu& kq){
    if (!kq.thanhCong || !kq.daXacThuc || kq.maDon != getMaDon()
        || kq.soTien != getSoTien()
        || kq.maGiaoDich.find_first_not_of(" \t\r\n") == string::npos
        || !xacMinhGiaoDich(kq)){
        return false;
    }
    if (!maGiaoDich.empty()){
        return kq.maGiaoDich == maGiaoDich;
    }
    if (getTrangThai() != TrangThaiTien::ChuaThu && getTrangThai() != TrangThaiTien::DaHuy){
        return false;
    }
    maGiaoDich = kq.maGiaoDich;
    return chuyenTrangThaiTien(TrangThaiTien::DaThu);
}

bool ThanhToanOnline::xuLyKhiHuy(){
    switch (getTrangThai()){
    case TrangThaiTien::ChuaThu:
        return chuyenTrangThaiTien(TrangThaiTien::DaHuy);
    case TrangThaiTien::DaThu:
        if (maHoanTien.empty()){
            maHoanTien = "HT-" + getMaDon();
        }
        return yeuCauHoanTien(maHoanTien) && chuyenTrangThaiTien(TrangThaiTien::DangHoan);
    case TrangThaiTien::DaHuy:
    case TrangThaiTien::DangHoan:
    case TrangThaiTien::DaHoan:
        return true;
    }
    return false;
}

bool ThanhToanOnline::ghiNhanHoanTien(const KQHoan& kq){
    if (!kq.thanhCong || !kq.daXacThuc || kq.maDon != getMaDon()
        || kq.soTien != getSoTien() || maHoanTien.empty()
        || kq.maGiaoDich != maGiaoDich || kq.maHoanTien != maHoanTien){
        return false;
    }
    return getTrangThai() == TrangThaiTien::DaHoan
        || chuyenTrangThaiTien(TrangThaiTien::DaHoan);
}

ThanhToanChuyenKhoan::ThanhToanChuyenKhoan(string ma, Tien tien, string nganHang,
                                          string taiKhoan, GuiYeuCauHoan guiHoan)
    : ThanhToanOnline(move(ma), tien), maNganHang(move(nganHang)),
      taiKhoanNhan(move(taiKhoan)), guiHoan(move(guiHoan)){
    if (maNganHang.empty() || taiKhoanNhan.empty()){
        throw invalid_argument("Thiếu cấu hình tài khoản chuyển khoản");
    }
}

bool ThanhToanChuyenKhoan::xacMinhGiaoDich(const KQThu& kq) const {
    return kq.kenh == "CHUYEN_KHOAN:" + maNganHang && kq.taiKhoanNhan == taiKhoanNhan;
}

bool ThanhToanChuyenKhoan::yeuCauHoanTien(const string& maHoan){
    return !guiHoan || guiHoan(maHoan, getMaGiaoDich(), getSoTien());
}

ThanhToanViDienTu::ThanhToanViDienTu(string ma, Tien tien, string nhaCC, string vi,
                                    GuiYeuCauHoan guiHoan)
    : ThanhToanOnline(move(ma), tien), nhaCungCap(move(nhaCC)),
      maViNhan(move(vi)), guiHoan(move(guiHoan)){
    if (nhaCungCap.empty() || maViNhan.empty()){
        throw invalid_argument("Thiếu cấu hình ví điện tử");
    }
}

bool ThanhToanViDienTu::xacMinhGiaoDich(const KQThu& kq) const {
    return kq.kenh == "VI_DIEN_TU:" + nhaCungCap && kq.taiKhoanNhan == maViNhan;
}

bool ThanhToanViDienTu::yeuCauHoanTien(const string& maHoan){
    return !guiHoan || guiHoan(maHoan, getMaGiaoDich(), getSoTien());
}

}
