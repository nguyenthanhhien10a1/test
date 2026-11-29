#pragma once

#include "DonHang.h"
#include "QuyDinhHuyDon.h"
#include "YeuCauHuyDon.h"
#include <map>
#include <tuple>

namespace banhang {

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
