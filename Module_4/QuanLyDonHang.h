#pragma once

#include "DonHang.h"
#include "QuyDinhHuyDon.h"
#include "YeuCauHuyDon.h"
#include <map>
#include <tuple>

namespace banhang {

using namespace std;

using DSDon = map<string, DonHang>;
using DSHuy = map<string, YeuCauHuyDon>;

class QuanLyDonHang {
private:
    DSDon dsDon;
    QuyDinhHuyDon quyDinhHuy;
    DSHuy lichSuHuy;
    // Một phiếu thu hoặc giao dịch đã xác thực chỉ gắn với một đơn.
    map<tuple<string, string, string>, string> maDonTheoGiaoDich;
    uint64_t soThuTuDon = 0;

public:
    explicit QuanLyDonHang(QuyDinhHuyDon qd);
    string taoMaDon();
    bool taoDon(DonHang don);
    const DonHang* timDon(const string& ma) const;
    const YeuCauHuyDon* timYeuCauHuy(const string& ma) const;
    bool xacNhanDon(const string& ma, bool daGiuKho);
    KetQuaHuy xuLyYeuCauHuy(YeuCauHuyDon yc, Time luc);
    bool capNhatTuVanHanh(const string& ma, TrangThaiDon moi);
    bool ghiNhanThuTien(const KQThu& kq);
    bool ghiNhanHoanTien(const KQHoan& kq);
    bool thuLaiYeuCauHoan(const string& ma);
    bool ghiNhanHoanKho(const string& ma);
    int demLanHuyTrongKy(const string& kh, Time luc) const;
    bool canhBaoNguongHuy(const string& kh, Time luc) const;

    const DonHang* timDonCuaKhach(const string& maDon, const string& maKhach) const{
        const DonHang* don = this->timDon(maDon);
        if (!don || don->getmakhach() != maKhach){
            return nullptr;
        }
        return don;
    }

    void xuatDonCuaKhach(const string& maKhach) const{
        batTiengViet();
        cout << "Đơn hàng của tôi\n";
        int soThuTu = 0;
        for (const auto& muc : this->dsDon){
            const DonHang& don = muc.second;
            if (don.getmakhach() == maKhach){
                cout << ++soThuTu << ". " << don.getmadon() << " | " << don.tinhTongTien()
                     << " đồng | " << don.gettentrangthai() << " | "
                     << don.getthanhtoan().gettentrangthai() << '\n';
            }
        }
        if (soThuTu == 0){
            cout << "Bạn chưa có đơn hàng nào.\n";
        }
    }

    void Xuat() const{
        if (this->dsDon.empty()){
            batTiengViet();
            cout << "Chưa có đơn hàng.\n";
            return;
        }
        for (const auto& muc : this->dsDon){
            muc.second.Xuat();
        }
    }
};

}
