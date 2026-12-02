#include "KetNoiMoPhong.h"

using namespace std;
using namespace banhang;

namespace mo_phong {

bool capNhatTuNguoi5(QuanLyDonHang& quanLy, const DuLieuVanHanhNguoi5& nguon){
    const string& maDon = nguon.getmadon();
    TrangThaiDon moi = nguon.gettrangthaimoi();
    const auto& kqCOD = nguon.getketquathucod();
    if (kqCOD){
        if (kqCOD->maDon != maDon || kqCOD->kenh != "COD"
            || (moi != TrangThaiDon::DangGiao && moi != TrangThaiDon::DaGiao)
            || !quanLy.ghiNhanThuTien(*kqCOD)){
            return false;
        }
    }
    return quanLy.capNhatTuVanHanh(maDon, moi);
}

}
