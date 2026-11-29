#pragma once

#include "DonHang.h"
#include <map>
#include <optional>
#include <tuple>

namespace banhang {

class QuyDinhHuyDon {
private:
    int soLanToiDa;
    int soNgayXet;
    std::vector<std::string> dsLyDo;

public:
    QuyDinhHuyDon(int toiDa, int soNgay, std::vector<std::string> lyDo);
    bool kiemTraNguong(int soLan) const;
    bool kiemTraLyDo(const std::string& lyDo) const;
    int getSoNgayXet() const;
};

class YeuCauHuyDon {
    friend class QuanLyDonHang;

private:
    std::string maYeuCau, maDon, maKhach, lyDo;
    Time thoiDiemGui;
    std::optional<Time> thoiDiemXuLy;
    KetQuaHuy ketQua = KetQuaHuy::ChoXuLy;
    std::string nguyenNhanTuChoi;

    void ghiNhanKetQua(KetQuaHuy kq, std::string lyDoTuChoi, Time luc);

public:
    YeuCauHuyDon(std::string maYC, std::string don, std::string kh,
                std::string lyDoHuy, Time luc);
    const std::string& getMaDon() const;
    const std::string& getMaKhach() const;
    KetQuaHuy getKetQua() const;
    const std::string& getNguyenNhanTuChoi() const;
};

using DSDon = std::map<std::string, DonHang>;
using DSHuy = std::map<std::string, YeuCauHuyDon>;

class QuanLyDonHang {
private:
    DSDon dsDon;
    QuyDinhHuyDon quyDinhHuy;
    DSHuy lichSuHuy;
    // Một phiếu thu hoặc giao dịch đã xác thực chỉ gắn với một đơn.
    std::map<std::tuple<std::string, std::string, std::string>, std::string> maDonTheoGiaoDich;
    std::uint64_t soThuTuDon = 0;

public:
    explicit QuanLyDonHang(QuyDinhHuyDon qd);
    std::string taoMaDon();
    bool taoDon(DonHang don);
    const DonHang* timDon(const std::string& ma) const;
    const YeuCauHuyDon* timYeuCauHuy(const std::string& ma) const;
    bool xacNhanDon(const std::string& ma, bool daGiuKho);
    KetQuaHuy xuLyYeuCauHuy(YeuCauHuyDon yc, Time luc);
    bool capNhatTuVanHanh(const std::string& ma, TrangThaiDon moi);
    bool ghiNhanThuTien(const KQThu& kq);
    bool ghiNhanHoanTien(const KQHoan& kq);
    bool thuLaiYeuCauHoan(const std::string& ma);
    bool ghiNhanHoanKho(const std::string& ma);
    int demLanHuyTrongKy(const std::string& kh, Time luc) const;
    bool canhBaoNguongHuy(const std::string& kh, Time luc) const;
};

}
