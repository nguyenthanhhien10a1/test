#pragma once

enum class TrangThaiDonHang {
    CHO_XAC_NHAN, CHO_DONG_GOI, DANG_DONG_GOI, DA_DONG_GOI, DANG_GIAO, DA_GIAO, DA_HUY
};

inline const char* moTa(TrangThaiDonHang tt) {
    switch (tt) {
        case TrangThaiDonHang::CHO_XAC_NHAN:  return "Chờ xác nhận";
        case TrangThaiDonHang::CHO_DONG_GOI:  return "Chờ đóng gói";
        case TrangThaiDonHang::DANG_DONG_GOI: return "Đang đóng gói";
        case TrangThaiDonHang::DA_DONG_GOI:   return "Đã đóng gói";
        case TrangThaiDonHang::DANG_GIAO:     return "Đang giao";
        case TrangThaiDonHang::DA_GIAO:       return "Đã giao";
        case TrangThaiDonHang::DA_HUY:        return "Đã hủy";
    }
    return "";
}