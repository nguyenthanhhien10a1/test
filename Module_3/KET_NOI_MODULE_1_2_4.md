# Dữ liệu trao đổi với Module 1, Module 2 và Module 4

Trong chương trình chung, dùng `main` của nhóm và biên dịch 10 tệp `.cpp` của các lớp trong bản bàn giao. Các cấu trúc dữ liệu truyền vào và trả ra nằm trong [KetNoiGioHang.h](KetNoiGioHang.h).

## Module 1 cung cấp phiên đăng nhập

Dùng [CauNoiNguoiDungGioHang.h](CauNoiNguoiDungGioHang.h) trong tệp điều phối có `main` của nhóm. Gọi `TaoQuyenGioHang(nguoiDung)` trước mỗi thao tác để lấy quyền từ phiên hiện tại. Tài khoản cần được kích hoạt và đang đăng nhập.

| Tài khoản | Quyền trong Module 3 |
| --- | --- |
| Khách hàng (`VAITRO_KHACHHANG`) | Mã khách lấy từ `GetMa()`. Khách xem, cập nhật, khóa và đặt hàng từ giỏ của chính mình theo trạng thái giỏ. |
| Nhân viên được Module 1 cấp `QUYEN_QL_GIOHANG` | Xem giỏ, xem lịch sử và khóa giỏ đã chọn. Các thao tác thêm, sửa, xóa sản phẩm và đặt hàng thuộc quyền chủ giỏ. |
| Nhân viên thường, nhân viên sản phẩm, nhân viên kho | Quyền theo bộ phận được Module 1 xử lý. Trong Module 3, các tài khoản này bị từ chối khi truy cập giỏ khách hàng. |

Module 3 lấy quyền quản lý qua `KiemTraQuyenHan(QUYEN_QL_GIOHANG)`. Hiện Module 1 cấp quyền này cho `VAITRO_NV_GIOHANG`. Khi làm menu nhân viên, dùng giỏ tương ứng với khách hàng được chọn, truyền quyền của chính phiên nhân viên vào `hienThiGioHang()`, `hienThiLichSu()` hoặc `khoaGioHang()`. [NhanVien.cpp](../Module1/NhanVien.cpp) · [Quyen.cpp](../Module1/Quyen.cpp)

Module 1 khai báo lớp trong các tệp `.cpp`. `Quyen.cpp` còn định nghĩa biến vai trò dùng chung. Vì vậy chương trình ghép dùng các tệp người dùng qua `#include` trong tệp điều phối, theo cấu trúc hiện tại của Module 1. Danh sách tệp biên dịch của chương trình ghép chỉ cần tệp điều phối và các tệp triển khai độc lập. [NguoiDung.cpp](../Module1/NguoiDung.cpp)

## Module 2 cung cấp kho và loại sản phẩm

[CauNoiSanPhamGioHang.h](CauNoiSanPhamGioHang.h) dùng `KhoHang::timTheoMa()` và các getter `getTenSP()`, `getDonGia()`, `getSoLuongTon()` để điền dữ liệu giỏ. Giỏ dùng giá từ `getDonGia()`, giữ giá của sản phẩm từ lần đầu thêm vào giỏ và tra lại tồn kho trước khi đặt. Bản Module 2 hiện tại chưa lưu giới hạn mỗi đơn. Điểm điều phối có thể truyền giới hạn theo mã sản phẩm ở tham số thứ tư của `traCuuSanPhamChoGio()`. Giá trị mặc định `0` chỉ kiểm tra tồn kho. [KhoHang.h](../Module2/KhoHang.h) · [SanPham.h](../Module2/SanPham.h)

Khi cần hiển thị danh sách từ Module 2, lấy danh sách bằng `KhoHang::layDanhSach()`. Có thể lọc danh sách theo giá trị `getLoai()` của hai lớp sản phẩm. [SanPhamDienTu.h](../Module2/SanPhamDienTu.h) · [SanPhamThoiTrang.h](../Module2/SanPhamThoiTrang.h)

Khi ghép, truyền cùng một đối tượng `KhoHang` cho các thao tác quản lý sản phẩm và giỏ hàng để giá và tồn kho đến từ cùng nguồn. `QuanLySanPham` hiện có một kho riêng và chỉ cung cấp các hàm hiển thị hoặc xử lý, nên chưa thể lấy kho đó từ bên ngoài. Nếu nhóm dùng kho riêng của `QuanLySanPham` trong chương trình chung, phía Module 2 cần cung cấp giao diện công khai để tra mã và lấy danh sách từ kho ấy. Phần tích hợp này gọi các API đang có. [QuanLySanPham.h](../Module2/QuanLySanPham.h)

Ví dụ tại điểm điều phối, với `kho` là kho dùng chung và `nguoiDung` là phiên hiện tại.

```cpp
TraCuuSanPhamGioHang traCuu = [&kho](const string& ma, ThongTinSanPhamGioHang& ketQua) {
    const int gioiHan = ma == "MA_SP_GIOI_HAN" ? 2 : 0;
    return traCuuSanPhamChoGio(kho, ma, ketQua, gioiHan);
};
QuyenGioHang quyen = TaoQuyenGioHang(nguoiDung);
if (quyen.duocSuDungGioHang) {
    GioHangCaNhan gio("GH01", quyen.maKhachHang, traCuu);
    gio.themSanPham(quyen, maSanPham, soLuong);
    gio.hienThiGioHang(quyen);
}
```

## Module 4 nhận dữ liệu đặt hàng và trả mã đơn

Module 4 nhận `DuLieuDatHangTuGio`. Danh sách nằm trong `duLieu.chiTiet`. Mỗi dòng có mã, tên sản phẩm, số lượng và đơn giá. Dữ liệu còn có `maGioHang`, `maKhachHang` và `tongTien`. [KetNoiGioHang.h](KetNoiGioHang.h)

Dùng `datHangLayMa(quyen, taoDon)` cho giỏ cá nhân hoặc `xacNhanMuaNgayLayMa(quyen, taoDon)` cho mua ngay. Hàm `taoDon` kiểm tra và giữ tồn kho, lưu đơn trong Module 4, rồi trả mã của đơn đã lưu qua `getMaDon()`. Nếu Module 4 trả chuỗi rỗng, giỏ giữ các sản phẩm đã chọn. Các lời gọi `datHang()` và `xacNhanMuaNgay()` trả `bool` vẫn dùng được.

Ví dụ tại `main` chung với lớp `QuanLyDonHang` trong dự án tổng.

```cpp
const TaoDonTuGioHangCoMa taoDon = [&](const DuLieuDatHangTuGio& duLieu) -> string {
    const DonHang* don = quanLyDonHang.taoDon(
        duLieu, khach, nguoiNhan, giaoHang, hinhThuc, time(nullptr));
    if (don == nullptr) return "";
    return don->getMaDon();
};

const string maDonHang = gio.datHangLayMa(quyen, taoDon);
```

Một khách hàng có thể đặt nhiều đơn. Dùng chung đối tượng quản lý đơn trong chương trình để mỗi lần lưu thành công có mã riêng và thanh toán tra được các đơn đã lưu theo mã đó.

Giữ `maDonHang` (ví dụ `DH0001`) để tra lại đơn. Khi có mã giao dịch thanh toán trực tuyến, truyền cả hai giá trị vào `quanLyDonHang.thanhToanOnline(khach, maDonHang, maGiaoDich, time(nullptr))`. Mã đơn dùng để tìm đơn đã lưu. Mã giao dịch dùng để ghi nhận lần thanh toán. [DonHang.cpp](../QuanLyBanHang_OOP/DonHang.cpp)
