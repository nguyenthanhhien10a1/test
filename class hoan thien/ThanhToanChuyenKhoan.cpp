#include "ThanhToanChuyenKhoan.h"
#include <stdexcept>
#include <utility>

using namespace std;

namespace banhang {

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
    return !guiHoan || guiHoan(maHoan, getmagiaodich(), getsotien());
}

}
