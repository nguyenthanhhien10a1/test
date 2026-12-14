# Hệ thống bán hàng C++17

Chương trình chung bắt đầu ở [main.cpp](main.cpp). Thư mục [GhepNhom](GhepNhom) chứa phần nối tài khoản, sản phẩm, giỏ, đơn hàng và vận hành. Có sáu sản phẩm mẫu của người 3. Khách tự đăng ký và đặt đơn. Đăng xuất giữ nguyên dữ liệu trong lần chạy hiện tại. Thoát chương trình sẽ xóa dữ liệu trong bộ nhớ.

## Chạy chương trình

Trong VS Code, mở tệp `BanHang.code-workspace` rồi nhấn **Ctrl+Shift+B**. Cấu hình Windows dùng MSYS2 UCRT64 cài ở `C:\msys64`. Cần có Bash và g++ hỗ trợ C++17.

Trong terminal MSYS2 UCRT64 hoặc Linux, tại thư mục chứa `main.cpp`, chạy

```bash
bash build.sh && ./banhang.exe
```

Lệnh này biên dịch các lớp và một `main()` chung. Nút chạy riêng tệp C++ đang mở sẽ thiếu các tệp triển khai. Các chương trình thử trong thư mục của từng người vẫn chạy riêng như trước.

| Tài khoản | Mật khẩu mẫu | Chức năng |
|---|---|---|
| `admin` | `admin123` | Quản lý tài khoản, khóa, mở khóa và phân quyền |
| `sanpham` | `123456` | Quản lý sản phẩm, danh mục, khuyến mãi, lịch sử và báo cáo kho |
| `kho` | `123456` | Kiểm tra và cập nhật số lượng tồn |
| `donggoi` | `123456` | Chọn đơn và cách đóng gói |
| `giaohang` | `123456` | Nhận đơn, chọn cách giao và xác nhận đã giao |
| `thongke` | `123456` | Xem báo cáo theo ngày đặt, tháng hoặc khoảng ngày |

## Chạy thử một đơn

1. Chọn **2** để đăng ký khách hàng. Sau khi đăng ký, nhập tên đăng nhập và mật khẩu vừa tạo. Mục **1** xem sản phẩm, **2** tìm kiếm, **3** quản lý giỏ hàng.
2. Vào **3 → 1 → 3** để xem tất cả sản phẩm và thêm theo số thứ tự. Chọn **0** về menu khách, sau đó **4** để đặt từ giỏ hiện tại. Nhập phương thức và thông tin nhận hàng. Giữ lại mã đơn, ví dụ `DH-1`.
3. Với COD, đăng xuất rồi đăng nhập `donggoi`. Chọn **1**, nhập mã đơn và chọn cách đóng. Các lớp của người 5 bắt đầu và hoàn tất đóng gói trong cùng thao tác.
4. Đăng nhập `giaohang`. Chọn **1** nhận đơn, nhập loại giao và thông tin chuyến. Chọn **2** xác nhận giao xong. Đăng nhập lại bằng tài khoản khách, chọn **5** để xem toàn bộ đơn và trạng thái tiền. Đơn COD đã giao sẽ hiện **Đã giao | Đã thu**.
5. Với ví điện tử hoặc chuyển khoản, chọn **Xác nhận thanh toán** ngay hoặc chọn **Thanh toán sau**. Để trả sau, vào **5**, nhập mã đơn và chọn **Thanh toán tiếp**. Các giao dịch đều là mô phỏng.

## Quy tắc khi ghép nhóm

- Mỗi khách có giỏ riêng. Mua ngay và tạo đơn mới dùng giỏ tạm. Mức giảm được làm tròn đến đồng cho sản phẩm mới thêm. Món đã trong giỏ và đơn cũ giữ giá lúc thêm.
- Đặt thành công mới trừ tồn kho. Sản phẩm ngừng bán biến mất khỏi danh mục. Khi còn đơn có thể hủy, kho vẫn giữ mã để hoàn hàng. Đơn đã đặt giữ nguyên chi tiết.
- Ngày hẹn bằng ngày đặt cộng 3 ngày. COD đủ hàng vào danh sách chờ đóng gói ngay. Đơn online chưa trả tiền chỉ ở phần 4, khi trả xong mới chuyển cho người 5. Nếu hủy trước lúc trả tiền, người 5 vẫn đếm một đơn hủy.
- Báo cáo tính doanh thu từ đơn đã giao. Phí vận chuyển, số lượng và sản phẩm bán chạy tính trên các đơn người 5 đã nhận và chưa hủy. Phí vận chuyển được ghi riêng trong chi phí.
- Khách hủy trước khi bắt đầu giao, tối đa 2 lần được chấp nhận trong 7 ngày, với lý do **Đặt nhầm** hoặc **Thay đổi nhu cầu**. Nếu đã thu tiền online, chương trình hiển thị **Đang hoàn**, nhận kết quả mô phỏng rồi hiện **Đã hoàn**.
- Khi thiếu một thư mục thành viên, chạy lại lệnh biên dịch. Các chức năng phụ thuộc phần thiếu sẽ báo chưa sẵn sàng. Riêng đăng nhập và đăng ký cần Module_1.

## Module_4 — Đơn hàng và thanh toán

Thư viện C++17 của người 4 gồm 10 lớp nghiệp vụ trong namespace `banhang`. Thư viện lưu dữ liệu trong bộ nhớ đến khi kết thúc chương trình. Mọi giao dịch và hoàn tiền đều phục vụ mô phỏng trong đồ án.

### Ghép vào chương trình chung

Thêm `#include "Module_4/TaoDonHang.h"` ở nơi tạo đơn và biên dịch các tệp `Module_4/*.cpp` cùng chương trình chung. Tạo một `QuanLyDonHang` trước vòng lặp đăng nhập để người mua và nhân viên cùng làm việc trên một danh sách đơn.

1. Khi khách chọn **Thanh toán**, chuyển các dòng giỏ hàng sang `DSCT` gồm mã, tên, số lượng và đơn giá nguyên đồng. Gọi `taoDonHang()` với mã khách đã đăng nhập, người nhận, các dòng hàng, phương thức và cấu hình cửa hàng. Chỉ xóa giỏ sau khi tạo đơn thành công.
2. Gọi `xacNhanDon(maDon, daGiuKho)` với kết quả từ kho. Hàm trả về `true` khi đơn vừa chuyển sang chờ đóng gói. Nếu kho đã giữ hàng mà đơn online chưa thu tiền, đơn ghi nhớ kết quả giữ hàng và tiếp tục chờ.
3. Với ví điện tử và chuyển khoản, gọi `ghiNhanThuTien(kq)` khi có kết quả thanh toán. Đơn tự chuyển sang chờ đóng gói khi đã thu đủ và kho đã giữ hàng, theo cả hai thứ tự. Kênh mô phỏng dùng `VI_DIEN_TU:<nhaCungCap>` hoặc `CHUYEN_KHOAN:<maNganHang>`, kèm tài khoản nhận tương ứng.
4. Dùng `xuatDonCuaKhach(maKhach)` để liệt kê đơn và `timDonCuaKhach(maDon, maKhach)` để xem chi tiết hoặc thanh toán tiếp. Hai hàm lấy mã khách từ phiên đăng nhập.
5. Nhân viên lấy đơn bằng `timDon(maDon)`, kiểm tra đơn đã sẵn sàng rồi đọc `getchitiet()`. Người 5 gửi lại mã đơn và trạng thái mới qua `capNhatTuVanHanh(maDon, trangThai)`.

### Giao hàng và COD

Luồng xử lý đi từ **Chờ xác nhận → Chờ đóng gói → Đang đóng gói → Đóng gói xong → Chờ người giao hàng → Đang giao → Đã giao**.

Với COD, khi nhân viên báo **Đã giao** cho đơn đang giao, phần 4 tự ghi nhận đủ số tiền và hiển thị **Đã giao | Đã thu**. Người 5 chỉ cần gửi mã đơn và trạng thái. Báo lặp không thu tiền lần hai. Báo giao sớm hoặc báo giao đơn đã hủy bị từ chối.

### Hủy và hoàn

`QuyDinhHuyDon` nhận giới hạn, số ngày xét và danh sách lý do khi khởi tạo. `xuLyYeuCauHuy()` kiểm tra chủ đơn, lý do, ngưỡng hủy và trạng thái. Khách có thể hủy đến hết bước chờ người giao hàng.

- Nếu đã giữ hàng, kiểm tra `canHoanKho()` rồi gọi `ghiNhanHoanKho()` sau khi kho trả hàng thành công.
- Khi hủy đơn online đã thu hoặc nhận tiền sau hủy, hệ thống gửi yêu cầu hoàn. Nếu gửi thất bại, gọi `thuLaiYeuCauHoan()`. Chỉ kết quả hợp lệ qua `ghiNhanHoanTien()` mới chuyển tiền sang **Đã hoàn**.

### Các lớp và bốn tính chất OOP

- **Đóng gói.** `QuanLyDonHang` kiểm tra điều kiện trước khi thay đổi trạng thái. Chỉ `DonHang` và `YeuCauHuyDon` khai báo lớp quản lý là `friend`. Mỗi đơn sở hữu danh sách `ChiTietDonHang` và một đối tượng thanh toán.
- **Kế thừa.** `ThanhToanCOD` và `ThanhToanOnline` kế thừa `ThanhToan`. Hai lớp `ThanhToanChuyenKhoan` và `ThanhToanViDienTu` kế thừa `ThanhToanOnline`.
- **Đa hình.** Qua `unique_ptr<ThanhToan>`, hệ thống gọi đúng hàm thu, hủy và hoàn tiền theo phương thức khách chọn.
- **Trừu tượng.** `ThanhToan` và `ThanhToanOnline` khai báo các hàm thuần ảo. Hai lớp thanh toán trực tuyến tự xác minh giao dịch và gửi yêu cầu hoàn theo từng kênh.

### Kiểm tra biên dịch riêng Module_4

Từ thư mục gốc trong Linux hoặc MSYS2 UCRT64, chạy

```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic -fsyntax-only Module_4/*.cpp
```
