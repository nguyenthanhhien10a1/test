#include "ThanhToanViDienTu.h"
#include <stdexcept>
#include <utility>

using namespace std;

namespace banhang {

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
