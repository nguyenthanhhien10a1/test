#include "DongBoGioHang.h"

#include <stdexcept>

using namespace std;

// [OOP - ĐÓNG GÓI] Hàm lấy dữ liệu chi tiết qua getter để tạo bản sao cho đơn.
DuLieuDatHangTuGio DongBoGioHang::taoDuLieuDatHang(const string& maGio, const string& maKhach,
                                                  const DanhSachChiTietGioHang& danhSach,
                                                  double tongTien) const {
    DuLieuDatHangTuGio duLieu{maGio, maKhach, {}, tongTien};
    duLieu.chiTiet.reserve(danhSach.size());
    for (const auto& sp : danhSach) {
        duLieu.chiTiet.push_back({sp->getMaSanPham(), sp->getTenSanPham(),
                                 sp->getSoLuong(), sp->getDonGia()});
    }
    return duLieu;
}

void DongBoGioHang::guiSangModule4(const DuLieuDatHangTuGio& duLieu, const TaoDonTuGioHang& taoDon) {
    if (trangThaiDongBo == TrangThaiDongBo::DangGui) {
        throw logic_error("Giỏ hàng đang được chuyển sang mô-đun 4.");
    }
    trangThaiDongBo = TrangThaiDongBo::DangGui;
    try {
        if (!taoDon) throw invalid_argument("Chưa kết nối hàm tạo đơn hàng.");
        const bool daNhan = taoDon(duLieu);
        trangThaiDongBo = daNhan ? TrangThaiDongBo::ThanhCong : TrangThaiDongBo::ThatBai;
    // Ngoại lệ: lưu trạng thái thất bại, rồi ném lại lỗi để nơi gọi xử lý.
    } catch (...) {
        trangThaiDongBo = TrangThaiDongBo::ThatBai;
        throw;
    }
}

bool DongBoGioHang::kiemTraKetQua() const {
    return trangThaiDongBo == TrangThaiDongBo::ThanhCong;
}

TrangThaiDongBo DongBoGioHang::getTrangThaiDongBo() const {
    return trangThaiDongBo;
}
