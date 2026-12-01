#ifndef KET_NOI_GIO_HANG_H
#define KET_NOI_GIO_HANG_H

#include <functional>
#include <string>
#include <vector>

// Module 1 lấy mã khách và quyền giỏ từ phiên đăng nhập hiện tại.
struct QuyenGioHang {
    std::string maKhachHang;
    bool duocSuDungGioHang;
};

// Module 2 lấy giá bán, tồn kho và giới hạn mua từ danh mục đang dùng.
struct ThongTinSanPhamGioHang {
    std::string tenSanPham;
    double donGia;
    int tonKho;
    int gioiHanMoiDon; // 0 nếu sản phẩm không giới hạn số lượng mỗi đơn.
};

using TraCuuSanPhamGioHang =
    std::function<bool(const std::string& maSanPham, ThongTinSanPhamGioHang& ketQua)>;

struct DongDatHangTuGio {
    std::string maSanPham;
    std::string tenSanPham;
    int soLuong;
    double donGia;
};

struct DuLieuDatHangTuGio {
    std::string maGioHang;
    std::string maKhachHang;
    std::vector<DongDatHangTuGio> chiTiet;
    double tongTien;
};

// Module 4 nhận danh sách từ duLieu.chiTiet và trả true khi đã chấp nhận đơn.
using TaoDonTuGioHang = std::function<bool(const DuLieuDatHangTuGio& duLieu)>;

#endif
