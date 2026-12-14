#ifndef KET_NOI_GIO_HANG_H
#define KET_NOI_GIO_HANG_H

#include <functional>
#include <string>
#include <vector>

using namespace std;

// Module 1 cung cấp quyền giỏ từ phiên đăng nhập hiện tại.
struct QuyenGioHang {
    string maKhachHang;
    bool duocSuDungGioHang;
    bool duocQuanLyGioHang;

    // Constructor giữ cách tạo quyền khách hàng với mã khách và quyền sử dụng.
    QuyenGioHang(const string& maKhach = "", bool duocSuDung = false, bool duocQuanLy = false)
        : maKhachHang(maKhach), duocSuDungGioHang(duocSuDung), duocQuanLyGioHang(duocQuanLy) {}
};

// Module 2 lấy giá bán, tồn kho và giới hạn mua từ danh mục đang dùng.
struct ThongTinSanPhamGioHang {
    string tenSanPham;
    double donGia;
    int tonKho;
    int gioiHanMoiDon; // 0 nếu sản phẩm không giới hạn số lượng mỗi đơn.
};

// Bí danh cho hàm tra cứu. Tham chiếu ketQua cho phép hàm điền thông tin sản phẩm.
using TraCuuSanPhamGioHang =
    function<bool(const string& maSanPham, ThongTinSanPhamGioHang& ketQua)>;

struct DongDatHangTuGio {
    string maSanPham;
    string tenSanPham;
    int soLuong;
    double donGia;
};

// struct gom các dữ liệu chuyển đi. Các thành viên của struct mặc định là public.
struct DuLieuDatHangTuGio {
    string maGioHang;
    string maKhachHang;
    vector<DongDatHangTuGio> chiTiet;
    double tongTien;
};

// Module 4 đọc duLieu.chiTiet và trả true khi đã chấp nhận đơn.
using TaoDonTuGioHang = function<bool(const DuLieuDatHangTuGio& duLieu)>;

// Module 4 trả mã của đơn đã lưu. Chuỗi rỗng nghĩa là yêu cầu bị từ chối.
using TaoDonTuGioHangCoMa = function<string(const DuLieuDatHangTuGio& duLieu)>;

#endif
