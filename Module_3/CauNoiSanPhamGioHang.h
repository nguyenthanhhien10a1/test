#ifndef CAU_NOI_SAN_PHAM_GIO_HANG_H
#define CAU_NOI_SAN_PHAM_GIO_HANG_H

#include "../Module2/KhoHang.h"
#include "KetNoiGioHang.h"

using namespace std;

// Đọc sản phẩm từ kho hiện tại của Module 2 theo mã.
inline bool traCuuSanPhamChoGio(KhoHang& kho, const string& ma,
                              ThongTinSanPhamGioHang& ketQua, int gioiHanMoiDon = 0) {
    const SanPham* sanPham = kho.timTheoMa(ma);
    if (sanPham == nullptr) return false;

    ketQua.tenSanPham = sanPham->getTenSP();
    ketQua.donGia = sanPham->getDonGia();
    ketQua.tonKho = sanPham->getSoLuongTon();
    // Điểm điều phối có thể truyền giới hạn theo mã. Số 0 chỉ kiểm tra tồn kho.
    ketQua.gioiHanMoiDon = gioiHanMoiDon;
    return true;
}

#endif
