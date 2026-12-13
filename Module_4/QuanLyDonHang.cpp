#include "QuanLyDonHang.h"

#include <limits>
#include <stdexcept>
#include <type_traits>
#include <utility>

using namespace std;

namespace banhang {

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
    string ma = don.getmadon();
    return dsDon.try_emplace(ma, move(don)).second;
}

const DonHang* QuanLyDonHang::timDon(const string& ma) const {
    auto viTri = dsDon.find(ma);
    if (viTri == this->dsDon.end()){
        return nullptr;
    }
    return &viTri->second;
}

const YeuCauHuyDon* QuanLyDonHang::timYeuCauHuy(const string& ma) const {
    auto viTri = lichSuHuy.find(ma);
    if (viTri == this->lichSuHuy.end()){
        return nullptr;
    }
    return &viTri->second;
}

bool QuanLyDonHang::xacNhanDon(const string& ma, bool daGiuKho){
    auto viTri = dsDon.find(ma);
    return viTri != dsDon.end() && viTri->second.xacNhan(daGiuKho);
}

KetQuaHuy QuanLyDonHang::xuLyYeuCauHuy(YeuCauHuyDon yc, Time luc){
    const YeuCauHuyDon* yeuCauCu = timYeuCauHuy(yc.maYeuCau);
    if (yeuCauCu){
        if (yeuCauCu->maDon == yc.maDon && yeuCauCu->maKhach == yc.maKhach
            && yeuCauCu->lyDo == yc.lyDo && yeuCauCu->thoiDiemGui == yc.thoiDiemGui){
            return yeuCauCu->ketQua;
        }
        return KetQuaHuy::TuChoi;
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
        DonHang& don = viTri->second;
        don.danhDauHuy();
        don.thanhToan->xuLyKhiHuy();
    }
    return ketQua;
}

bool QuanLyDonHang::capNhatTuVanHanh(const string& ma, TrangThaiDon moi){
    auto viTri = this->dsDon.find(ma);
    if (viTri == this->dsDon.end()){
        return false;
    }
    DonHang& don = viTri->second;
    // Chỉ đơn COD được giao khi chưa thu tiền. Báo đã giao đồng nghĩa đã thu đủ.
    if (don.trangThai == TrangThaiDon::DangGiao && moi == TrangThaiDon::DaGiao
        && don.thanhToan->gettrangthai() == TrangThaiTien::ChuaThu){
        KQThu phieuThu{ma, "COD-" + ma, "COD", "", don.tinhTongTien(), true, true};
        if (!this->ghiNhanThuTien(phieuThu)){
            return false;
        }
    }
    return don.chuyenTrangThai(moi);
}

bool QuanLyDonHang::ghiNhanThuTien(const KQThu& kq){
    auto viTri = dsDon.find(kq.maDon);
    if (viTri == dsDon.end()){
        return false;
    }

    DonHang& don = viTri->second;
    if (kq.kenh == "COD" && don.trangThai != TrangThaiDon::DangGiao
        && !(don.trangThai == TrangThaiDon::DaGiao
             && don.thanhToan->gettrangthai() == TrangThaiTien::DaThu)){
        return false;
    }

    auto khoa = make_tuple(kq.kenh, kq.kenh == "COD" ? string{} : kq.taiKhoanNhan, kq.maGiaoDich);
    auto daGhiNhan = maDonTheoGiaoDich.find(khoa);
    if (daGhiNhan != maDonTheoGiaoDich.end() && daGhiNhan->second != kq.maDon){
        return false;
    }
    TrangThaiTien trangThaiTienTruoc = don.thanhToan->gettrangthai();
    if (!don.thanhToan->ghiNhanThuTien(kq)){
        return false;
    }
    maDonTheoGiaoDich.try_emplace(move(khoa), kq.maDon);
    if (don.trangThai == TrangThaiDon::DaHuy && trangThaiTienTruoc == TrangThaiTien::DaHuy){
        don.thanhToan->xuLyKhiHuy();
    } else if (don.trangThai == TrangThaiDon::ChoXacNhan && trangThaiTienTruoc == TrangThaiTien::ChuaThu){
        // Nếu kho đã giữ hàng trước khi tiền về, đơn đủ điều kiện đóng gói.
        don.xacNhan(false);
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
        && !viTri->second.thanhToan->getmahoantien().empty()
        && viTri->second.thanhToan->xuLyKhiHuy();
}

bool QuanLyDonHang::ghiNhanHoanKho(const string& ma){
    auto viTri = dsDon.find(ma);
    if (viTri == dsDon.end()){
        return false;
    }
    DonHang& don = viTri->second;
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
    using NhipDongHo = make_unsigned_t<Time::duration::rep>;
    using Khoang = chrono::duration<NhipDongHo, Time::duration::period>;
    using Gio = chrono::duration<NhipDongHo, ratio<3600>>;
    Khoang khoang(static_cast<NhipDongHo>(luc.time_since_epoch().count())
                  - static_cast<NhipDongHo>(daXuLy.time_since_epoch().count()));
    Gio ky(static_cast<NhipDongHo>(soNgay) * 24);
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
            && trongKy(*yc.thoiDiemXuLy, luc, quyDinhHuy.getsongayxet())){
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
