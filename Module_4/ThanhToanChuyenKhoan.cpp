#include "ThanhToanChuyenKhoan.h"
#include <stdexcept>
#include <utility>

using namespace std;

namespace banhang {

ThanhToanChuyenKhoan::ThanhToanChuyenKhoan(string ma, Tien tien, string nganHang,
                                          string taiKhoan, GuiYeuCauHoan guiHoan)
    : ThanhToanOnline(move(ma), tien), maNganHang(move(nganHang)),
      taiKhoanNhan(move(taiKhoan)), guiHoan(move(guiHoan)){
    if (!coNoiDung(this->maNganHang) || !coNoiDung(this->taiKhoanNhan)){
        throw invalid_argument("Thiếu cấu hình tài khoản chuyển khoản");
    }
}

bool ThanhToanChuyenKhoan::xacMinhGiaoDich(const KQThu& kq) const {
    string kenh = "CHUYEN_KHOAN:" + this->maNganHang;
    return kq.kenh == kenh && kq.taiKhoanNhan == this->taiKhoanNhan;
}

bool ThanhToanChuyenKhoan::yeuCauHoanTien(const string& maHoan){
    if (!this->guiHoan){
        return true;
    }
    return this->guiHoan(maHoan, getmagiaodich(), getsotien());
}

}
