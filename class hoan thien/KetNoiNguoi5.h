#pragma once

#include "QuanLyDonHang.h"
#include "TrangThaiDonHang.h"

namespace banhang {

// Người 5 đọc các dòng hàng đã lưu trong đơn. Mã đơn sai trả về nullptr.
const DSCT* layChiTietChoNguoi5(const QuanLyDonHang& quanLy, const std::string& maDon);

// Người 5 gửi lại mã đơn và trạng thái sau khi đóng gói hoặc giao hàng.
bool nhanTrangThaiNguoi5(QuanLyDonHang& quanLy, const std::string& maDon,
                        TrangThaiDonHang trangThai);

}
