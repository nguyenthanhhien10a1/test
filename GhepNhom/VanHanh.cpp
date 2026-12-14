#include "VanHanh.h"

#include <cmath>
#include <stdexcept>

using namespace std;

namespace ghepnhom {

using TrangThai = banhang::TrangThaiDon;

VanHanh::VanHanh(banhang::QuanLyDonHang& quanLy) : quanLy(quanLy){}

const banhang::DonHang& VanHanh::donGoc(const string& maDon) const{
    const auto* don = this->quanLy.timDon(maDon);
    if (!don) throw invalid_argument("Không tìm thấy đơn " + maDon);
    return *don;
}

void VanHanh::nhanDon(const string& maDon, Ngay ngayDat, Ngay ngayHen){
    // Giữ ngày gốc nếu khách chọn thanh toán sau. Chưa đưa đơn này vào báo cáo.
    for (const auto* daNhan : this->layTatCa()){
        if (daNhan->getMaDon() == maDon){
            this->dongBo(maDon);
            return;
        }
    }
    this->ngayDatVaHen.try_emplace(maDon, ngayDat, ngayHen);
    this->dongBo(maDon);
}

void VanHanh::themDon(unique_ptr<DonHang> don){
    if (!don) throw invalid_argument("Thiếu đơn hàng.");
    this->nhanDon(don->getMaDon(), don->getNgayDat(), don->getNgayHenGiao());
}

void VanHanh::dongBo(const string& maDon){
    const auto& don = this->donGoc(maDon);
    if (don.gettrangthai() == TrangThai::ChoXacNhan) return;

    auto it = this->ngayDatVaHen.find(maDon);
    if (it != this->ngayDatVaHen.end()){
        vector<ChiTietDonHang> ds;
        for (const auto& dong : don.getchitiet()){
            ds.emplace_back(dong.getmasp(), dong.gettensp(), dong.getsoluong(), dong.getdongia());
        }
        auto [ngayDat, ngayHen] = it->second;
        DonHangService::themDon(make_unique<DonHang>(maDon, ngayDat, ngayHen, move(ds)));
        this->ngayDatVaHen.erase(it);
    }
    // Đơn hủy trước khi trả tiền vẫn được đếm trong số đơn hủy.
    if (don.gettrangthai() == TrangThai::DaHuy && this->layDon(maDon)->getTrangThai() != TrangThaiDonHang::DA_HUY){
        DonHangService::capNhatTrangThai(maDon, TrangThaiDonHang::DA_HUY);
    }
}

void VanHanh::capNhatTrangThai(const string& maDon, TrangThaiDonHang moi){
    this->dongBo(maDon);
    auto cu = this->layDon(maDon)->getTrangThai();
    if (cu == moi) return;
    bool hopLe = false;
    if (cu == TrangThaiDonHang::CHO_DONG_GOI && moi == TrangThaiDonHang::DANG_DONG_GOI){
        hopLe = this->quanLy.capNhatTuVanHanh(maDon, TrangThai::DangDongGoi);
    } else if (cu == TrangThaiDonHang::DANG_DONG_GOI && moi == TrangThaiDonHang::DA_DONG_GOI){
        hopLe = this->quanLy.capNhatTuVanHanh(maDon, TrangThai::DongGoiXong);
    } else if (cu == TrangThaiDonHang::DA_DONG_GOI && moi == TrangThaiDonHang::DANG_GIAO){
        // Người 5 nhận giao sau khi đóng gói. Phần 4 có thêm bước chờ người giao.
        hopLe = this->quanLy.capNhatTuVanHanh(maDon, TrangThai::ChoShipper)
             && this->quanLy.capNhatTuVanHanh(maDon, TrangThai::DangGiao);
    } else if (cu == TrangThaiDonHang::DANG_GIAO && moi == TrangThaiDonHang::DA_GIAO){
        this->ghiNhanGiaoXong(maDon, Ngay::homNay());
        return;
    }
    if (!hopLe) throw logic_error("Không thể chuyển trạng thái đơn " + maDon);
    DonHangService::capNhatTrangThai(maDon, moi);
}

void VanHanh::capNhatPhiVanChuyen(const string& maDon, double phi){
    if (!isfinite(phi) || phi < 0 || this->donGoc(maDon).gettrangthai() != TrangThai::DangGiao){
        throw logic_error("Không thể cập nhật phí vận chuyển.");
    }
    DonHangService::capNhatPhiVanChuyen(maDon, phi);
}

void VanHanh::ghiNhanGiaoXong(const string& maDon, const Ngay& ngayGiao){
    auto trangThai = this->layDon(maDon)->getTrangThai();
    if (trangThai == TrangThaiDonHang::DA_GIAO) return;
    if (trangThai != TrangThaiDonHang::DANG_GIAO
        || !this->quanLy.capNhatTuVanHanh(maDon, TrangThai::DaGiao)){
        throw logic_error("Đơn chưa được giao cho nhân viên vận chuyển.");
    }
    DonHangService::ghiNhanGiaoXong(maDon, ngayGiao);
}

}
