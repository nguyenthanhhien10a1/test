#pragma once

#include "../Module_2/KhoHang.h"
#include "../Module_3/GioHangMuaNgay.h"

namespace ghepnhom {

// Mỗi lần thao tác đều lấy lại quyền từ phiên đăng nhập.
class MenuGioHang {
private:
    KhoHang& kho;
    TraCuuSanPhamGioHang traCuu;
    std::function<QuyenGioHang()> layQuyen;
    TaoDonTuGioHangCoMa nhanDon;
    std::function<void(const std::string&)> sauDatHang;
    std::function<void()> xemDon;

    bool chonVaThem(GioHang& gio);
    void muaNgay();
    void taoDonMoi();
    bool hienThiKetQua(const std::string& maDon);

public:
    MenuGioHang(KhoHang& kho, TraCuuSanPhamGioHang traCuu,
                std::function<QuyenGioHang()> layQuyen, TaoDonTuGioHangCoMa nhanDon,
                std::function<void(const std::string&)> sauDatHang, std::function<void()> xemDon);
    bool datHang(GioHangCaNhan& gio);
    void chay(GioHangCaNhan& gio);
};

}
