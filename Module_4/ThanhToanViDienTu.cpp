#include "ThanhToanViDienTu.h"
#include <stdexcept>
#include <utility>

using namespace std;

namespace banhang {

ThanhToanViDienTu::ThanhToanViDienTu(string ma, Tien tien, string nhaCC, string vi,
                                    GuiYeuCauHoan guiHoan)
    : ThanhToanOnline(move(ma), tien), nhaCungCap(move(nhaCC)),
      maViNhan(move(vi)), guiHoan(move(guiHoan)){
    if (!coNoiDung(this->nhaCungCap) || !coNoiDung(this->maViNhan)){
        throw invalid_argument("Thiếu cấu hình ví điện tử");
    }
}

bool ThanhToanViDienTu::xacMinhGiaoDich(const KQThu& kq) const {
    string kenh = "VI_DIEN_TU:" + this->nhaCungCap;
    return kq.kenh == kenh && kq.taiKhoanNhan == this->maViNhan;
}

bool ThanhToanViDienTu::yeuCauHoanTien(const string& maHoan){
    if (!this->guiHoan){
        return true;
    }
    return this->guiHoan(maHoan, getmagiaodich(), getsotien());
}

}
