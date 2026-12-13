# Module_4 — Đơn hàng và thanh toán

Thư viện C++17 của người 4 gồm 10 lớp nghiệp vụ trong namespace `banhang`. Thư viện lưu dữ liệu trong bộ nhớ đến khi kết thúc chương trình. Mọi giao dịch và hoàn tiền đều phục vụ mô phỏng trong đồ án.

## Ghép vào chương trình chung

Thêm `#include "Module_4/TaoDonHang.h"` ở nơi tạo đơn và biên dịch các tệp `Module_4/*.cpp` cùng chương trình chung. Tạo một `QuanLyDonHang` trước vòng lặp đăng nhập để người mua và nhân viên cùng làm việc trên một danh sách đơn.

1. Khi khách chọn **Thanh toán**, chuyển các dòng giỏ hàng sang `DSCT` gồm mã, tên, số lượng và đơn giá nguyên đồng. Gọi `taoDonHang()` với mã khách đã đăng nhập, người nhận, các dòng hàng, phương thức và cấu hình cửa hàng. Chỉ xóa giỏ sau khi tạo đơn thành công.
2. Gọi `xacNhanDon(maDon, daGiuKho)` với kết quả từ kho. Hàm trả về `true` khi đơn vừa chuyển sang đóng gói. Nếu kho đã giữ hàng mà đơn online chưa thu tiền, đơn ghi nhớ kết quả giữ hàng và tiếp tục chờ.
3. Với ví điện tử và chuyển khoản, gọi `ghiNhanThuTien(kq)` khi có kết quả thanh toán. Đơn tự chuyển sang đóng gói khi đã thu đủ và kho đã giữ hàng, theo cả hai thứ tự. Kênh mô phỏng dùng `VI_DIEN_TU:<nhaCungCap>` hoặc `CHUYEN_KHOAN:<maNganHang>`, kèm tài khoản nhận tương ứng.
4. Dùng `xuatDonCuaKhach(maKhach)` để liệt kê đơn và `timDonCuaKhach(maDon, maKhach)` để xem chi tiết hoặc thanh toán tiếp. Hai hàm lấy mã khách từ phiên đăng nhập.
5. Nhân viên lấy đơn bằng `timDon(maDon)`, kiểm tra đơn đã sẵn sàng rồi đọc `getchitiet()`. Người 5 gửi lại mã đơn và trạng thái mới qua `capNhatTuVanHanh(maDon, trangThai)`.

## Giao hàng và COD

Luồng xử lý đi từ **Chờ xác nhận → Đang đóng gói → Đóng gói xong → Chờ người giao hàng → Đang giao → Đã giao**.

Với COD, khi nhân viên báo **Đã giao** cho đơn đang giao, phần 4 tự ghi nhận đủ số tiền và hiển thị **Đã giao | Đã thu**. Người 5 chỉ cần gửi mã đơn và trạng thái. Báo lặp không thu tiền lần hai. Báo giao sớm hoặc báo giao đơn đã hủy bị từ chối.

## Hủy và hoàn

`QuyDinhHuyDon` nhận giới hạn, số ngày xét và danh sách lý do khi khởi tạo. `xuLyYeuCauHuy()` kiểm tra chủ đơn, lý do, ngưỡng hủy và trạng thái. Khách có thể hủy đến hết bước chờ người giao hàng.

- Nếu đã giữ hàng, kiểm tra `canHoanKho()` rồi gọi `ghiNhanHoanKho()` sau khi kho trả hàng thành công.
- Khi hủy đơn online đã thu hoặc nhận tiền sau hủy, hệ thống gửi yêu cầu hoàn. Nếu gửi thất bại, gọi `thuLaiYeuCauHoan()`. Chỉ kết quả hợp lệ qua `ghiNhanHoanTien()` mới chuyển tiền sang **Đã hoàn**.

## Các lớp và bốn tính chất OOP

- **Đóng gói.** `QuanLyDonHang` kiểm tra điều kiện trước khi thay đổi trạng thái. Chỉ `DonHang` và `YeuCauHuyDon` khai báo lớp quản lý là `friend`. Mỗi đơn sở hữu danh sách `ChiTietDonHang` và một đối tượng thanh toán.
- **Kế thừa.** `ThanhToanCOD` và `ThanhToanOnline` kế thừa `ThanhToan`. Hai lớp `ThanhToanChuyenKhoan` và `ThanhToanViDienTu` kế thừa `ThanhToanOnline`.
- **Đa hình.** Qua `unique_ptr<ThanhToan>`, hệ thống gọi đúng hàm thu, hủy và hoàn tiền theo phương thức khách chọn.
- **Trừu tượng.** `ThanhToan` và `ThanhToanOnline` khai báo các hàm thuần ảo. Hai lớp thanh toán trực tuyến tự xác minh giao dịch và gửi yêu cầu hoàn theo từng kênh.

## Kiểm tra biên dịch

Thư viện chưa có `main()` chung. Có thể kiểm tra từ thư mục gốc trong Linux hoặc MSYS2 UCRT64 bằng lệnh sau.

```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic -fsyntax-only Module_4/*.cpp
```
