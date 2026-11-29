#include "QuanLyDonHang.h"

#include <algorithm>
#include <limits>
#include <stdexcept>
#include <type_traits>
#include <utility>

using namespace std;

namespace banhang {

QuyDinhHuyDon::QuyDinhHuyDon(int toiDa, int soNgay, vector<string> lyDo)
    : soLanToiDa(toiDa), soNgayXet(soNgay), dsLyDo(move(lyDo)){
    if (soLanToiDa < 0 || soNgayXet <= 0 || dsLyDo.empty()
        || any_of(dsLyDo.begin(), dsLyDo.end(), [](const string& lyDo){
            return lyDo.find_first_not_of(" \t\r\n") == string::npos;
        })){
        throw invalid_argument("Cấu hình hủy đơn không hợp lệ");
    }
}

bool QuyDinhHuyDon::kiemTraNguong(int soLan) const {
    return soLan >= 0 && soLan < soLanToiDa;
}

bool QuyDinhHuyDon::kiemTraLyDo(const string& lyDo) const {
    return find(dsLyDo.begin(), dsLyDo.end(), lyDo) != dsLyDo.end();
}

int QuyDinhHuyDon::getSoNgayXet() const { return soNgayXet; }

YeuCauHuyDon::YeuCauHuyDon(string maYC, string don, string kh, string lyDoHuy, Time luc)
    : maYeuCau(move(maYC)), maDon(move(don)), maKhach(move(kh)),
      lyDo(move(lyDoHuy)), thoiDiemGui(luc){
    if (maYeuCau.find_first_not_of(" \t\r\n") == string::npos){
        throw invalid_argument("Thiếu mã yêu cầu hủy");
    }
}

void YeuCauHuyDon::ghiNhanKetQua(KetQuaHuy kq, string lyDoTuChoi, Time luc){
    ketQua = kq;
    nguyenNhanTuChoi = move(lyDoTuChoi);
    thoiDiemXuLy = luc;
}

const string& YeuCauHuyDon::getMaDon() const { return maDon; }
const string& YeuCauHuyDon::getMaKhach() const { return maKhach; }
KetQuaHuy YeuCauHuyDon::getKetQua() const { return ketQua; }
const string& YeuCauHuyDon::getNguyenNhanTuChoi() const { return nguyenNhanTuChoi; }

QuanLyDonHang::QuanLyDonHang(QuyDinhHuyDon qd) : quyDinhHuy(move(qd)){}

string QuanLyDonHang::taoMaDon(){
    while (soThuTuDon < numeric_limits<uint64_t>::max()){
        string ma = "DH-" + to_string(++soThuTuDon);
        if (!timDon(ma)){
            return ma;
        }
    }
    throw overflow_error("Hết mã đơn hàng");
}

bool QuanLyDonHang::taoDon(DonHang don){
    if (!don.thanhToan){
        return false;
    }
    string ma = don.getMaDon();
    return dsDon.try_emplace(ma, move(don)).second;
}

const DonHang* QuanLyDonHang::timDon(const string& ma) const {
    auto viTri = dsDon.find(ma);
    return viTri == dsDon.end() ? nullptr : &viTri->second;
}

const YeuCauHuyDon* QuanLyDonHang::timYeuCauHuy(const string& ma) const {
    auto viTri = lichSuHuy.find(ma);
    return viTri == lichSuHuy.end() ? nullptr : &viTri->second;
}

bool QuanLyDonHang::xacNhanDon(const string& ma, bool daGiuKho){
    auto viTri = dsDon.find(ma);
    return viTri != dsDon.end() && viTri->second.xacNhan(daGiuKho);
}

KetQuaHuy QuanLyDonHang::xuLyYeuCauHuy(YeuCauHuyDon yc, Time luc){
    if (const auto* cu = timYeuCauHuy(yc.maYeuCau)){
        bool giongNhau = cu->maDon == yc.maDon && cu->maKhach == yc.maKhach
            && cu->lyDo == yc.lyDo && cu->thoiDiemGui == yc.thoiDiemGui;
        return giongNhau ? cu->ketQua : KetQuaHuy::TuChoi;
    }

    auto viTri = dsDon.find(yc.maDon);
    string lyDoTuChoi;
    if (viTri == dsDon.end()){
        lyDoTuChoi = "Không tìm thấy đơn hàng";
    } else if (viTri->second.maKhach != yc.maKhach){
        lyDoTuChoi = "Khách không sở hữu đơn hàng";
    } else if (!quyDinhHuy.kiemTraLyDo(yc.lyDo)){
        lyDoTuChoi = "Lý do hủy không hợp lệ";
    } else if (canhBaoNguongHuy(yc.maKhach, luc)){
        lyDoTuChoi = "Đã đạt ngưỡng hủy trong kỳ";
    } else if (!viTri->second.coTheHuy()){
        lyDoTuChoi = "Trạng thái đơn không cho phép hủy";
    }

    KetQuaHuy ketQua = lyDoTuChoi.empty() ? KetQuaHuy::ChapNhan : KetQuaHuy::TuChoi;
    yc.ghiNhanKetQua(ketQua, move(lyDoTuChoi), luc);
    string maYeuCau = yc.maYeuCau;
    lichSuHuy.try_emplace(maYeuCau, move(yc));

    if (ketQua == KetQuaHuy::ChapNhan){
        auto& don = viTri->second;
        don.danhDauHuy();
        don.thanhToan->xuLyKhiHuy();
    }
    return ketQua;
}

bool QuanLyDonHang::capNhatTuVanHanh(const string& ma, TrangThaiDon moi){
    auto viTri = dsDon.find(ma);
    return viTri != dsDon.end() && viTri->second.chuyenTrangThai(moi);
}

bool QuanLyDonHang::ghiNhanThuTien(const KQThu& kq){
    auto viTri = dsDon.find(kq.maDon);
    if (viTri == dsDon.end()){
        return false;
    }

    auto& don = viTri->second;
    if (kq.kenh == "COD" && don.trangThai != TrangThaiDon::DangGiao
        && !(don.trangThai == TrangThaiDon::DaGiao
             && don.thanhToan->getTrangThai() == TrangThaiTien::DaThu)){
        return false;
    }

    auto khoa = make_tuple(kq.kenh, kq.kenh == "COD" ? string{} : kq.taiKhoanNhan, kq.maGiaoDich);
    auto daGhiNhan = maDonTheoGiaoDich.find(khoa);
    if (daGhiNhan != maDonTheoGiaoDich.end() && daGhiNhan->second != kq.maDon){
        return false;
    }
    auto truoc = don.thanhToan->getTrangThai();
    if (!don.thanhToan->ghiNhanThuTien(kq)){
        return false;
    }
    maDonTheoGiaoDich.try_emplace(move(khoa), kq.maDon);
    if (don.trangThai == TrangThaiDon::DaHuy && truoc == TrangThaiTien::DaHuy){
        don.thanhToan->xuLyKhiHuy();
    }
    return true;
}

bool QuanLyDonHang::ghiNhanHoanTien(const KQHoan& kq){
    auto viTri = dsDon.find(kq.maDon);
    return viTri != dsDon.end() && viTri->second.trangThai == TrangThaiDon::DaHuy
        && viTri->second.thanhToan->ghiNhanHoanTien(kq);
}

bool QuanLyDonHang::thuLaiYeuCauHoan(const string& ma){
    auto viTri = dsDon.find(ma);
    return viTri != dsDon.end() && viTri->second.trangThai == TrangThaiDon::DaHuy
        && !viTri->second.thanhToan->getMaHoanTien().empty()
        && viTri->second.thanhToan->xuLyKhiHuy();
}

bool QuanLyDonHang::ghiNhanHoanKho(const string& ma){
    auto viTri = dsDon.find(ma);
    if (viTri == dsDon.end()){
        return false;
    }
    auto& don = viTri->second;
    if (don.daHoanKho){
        return true;
    }
    if (!don.canHoanKho()){
        return false;
    }
    don.daHoanKho = true;
    return true;
}

namespace {

bool trongKy(Time daXuLy, Time luc, int soNgay){
    if (daXuLy > luc){
        return false;
    }
    // Hiệu hai mốc rất xa nhau có thể vượt phạm vi kiểu có dấu của đồng hồ.
    using Tick = make_unsigned_t<Time::duration::rep>;
    using Khoang = chrono::duration<Tick, Time::duration::period>;
    using Gio = chrono::duration<Tick, ratio<3600>>;
    Khoang khoang(static_cast<Tick>(luc.time_since_epoch().count())
                  - static_cast<Tick>(daXuLy.time_since_epoch().count()));
    Gio ky(static_cast<Tick>(soNgay) * 24);
    if (ky > chrono::duration_cast<Gio>(Khoang::max())){
        return true;
    }
    return khoang <= chrono::duration_cast<Khoang>(ky);
}

}

int QuanLyDonHang::demLanHuyTrongKy(const string& kh, Time luc) const {
    int dem = 0;
    for (const auto& muc : lichSuHuy){
        const auto& yc = muc.second;
        if (yc.maKhach == kh && yc.ketQua == KetQuaHuy::ChapNhan
            && trongKy(*yc.thoiDiemXuLy, luc, quyDinhHuy.getSoNgayXet())){
            if (dem == numeric_limits<int>::max()){
                break;
            }
            ++dem;
        }
    }
    return dem;
}

bool QuanLyDonHang::canhBaoNguongHuy(const string& kh, Time luc) const {
    return !quyDinhHuy.kiemTraNguong(demLanHuyTrongKy(kh, luc));
}

}
