#include "KetNoiNguoi5.h"

using namespace std;

namespace banhang {

const DSCT* layChiTietChoNguoi5(const QuanLyDonHang& quanLy, const string& maDon){
    const DonHang* don = quanLy.timDon(maDon);
    if (!don){
        return nullptr;
    }
    return &don->getchitiet();
}

bool nhanTrangThaiNguoi5(QuanLyDonHang& quanLy, const string& maDon, TrangThaiDonHang trangThai){
    switch (trangThai){
    case TrangThaiDonHang::DANG_DONG_GOI:
        return quanLy.capNhatTuVanHanh(maDon, TrangThaiDon::DangDongGoi);
    case TrangThaiDonHang::DA_DONG_GOI:
        return quanLy.capNhatTuVanHanh(maDon, TrangThaiDon::DongGoiXong);
    case TrangThaiDonHang::DANG_GIAO: {
        const DonHang* don = quanLy.timDon(maDon);
        // Người 5 nhận giao ngay sau đóng gói. Phần 4 có thêm bước chờ shipper.
        if (don && don->gettrangthai() == TrangThaiDon::DongGoiXong){
            if (!quanLy.capNhatTuVanHanh(maDon, TrangThaiDon::ChoShipper)){
                return false;
            }
        }
        return quanLy.capNhatTuVanHanh(maDon, TrangThaiDon::DangGiao);
    }
    case TrangThaiDonHang::DA_GIAO:
        return quanLy.capNhatTuVanHanh(maDon, TrangThaiDon::DaGiao);
    default:
        return false;
    }
}

}
