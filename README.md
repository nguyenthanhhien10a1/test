# Quản lý bán hàng trực tuyến — Đơn hàng và thanh toán

Phần 4 là chương trình console C++17 quản lý đơn hàng, thanh toán COD/chuyển khoản/ví điện tử, hủy tự động, theo dõi ngưỡng hủy và hoàn tiền trực tuyến.

## Biên dịch và chạy

Mở thư mục gốc của kho trong VS Code. Trên Windows, dùng terminal MSYS2 UCRT64 hoặc đặt `C:\msys64\ucrt64\bin` trong `PATH` của terminal VS Code. Lệnh dưới đây chạy được trong terminal UCRT64 và PowerShell khi `g++` đã có trong `PATH`.

```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude -Igio_hang src/main.cpp src/ChiTietDonHang.cpp src/DonHang.cpp src/QuanLyDonHang.cpp src/QuyDinhHuyDon.cpp src/YeuCauHuyDon.cpp src/ThanhToan.cpp src/ThanhToanCOD.cpp src/ThanhToanOnline.cpp src/ThanhToanChuyenKhoan.cpp src/ThanhToanViDienTu.cpp src/KetNoiMoPhong.cpp src/DocDuLieuNhom.cpp src/NhanDonTuGioHang.cpp gio_hang/ChiTietGioHang.cpp gio_hang/ChiTietGioHangGioiHan.cpp gio_hang/ChiTietGioHangThuong.cpp gio_hang/GioHang.cpp gio_hang/GioHangCaNhan.cpp gio_hang/GioHangMuaNgay.cpp -o quan_ly_don_hang.exe
./quan_ly_don_hang.exe
```

Trong VS Code, dùng **Ctrl+Shift+B** để build. Để chạy bằng **F5**, cài extension C/C++ và GDB của MSYS2 UCRT64. Cấu hình dựa trên thư mục cài MSYS2 mặc định `C:/msys64`. Nếu cài ở vị trí khác, sửa đường dẫn g++ trong `.vscode/tasks.json` và đường dẫn GDB trong `.vscode/launch.json`. Trên Linux cũng có thể dùng hai lệnh trên với g++ và chạy tệp vừa tạo.

Mở cả thư mục chứa `.vscode`, `include`, `src` và `tests` bằng **File → Open Folder**. Tác vụ `C/C++: g++.exe build active file` của extension chỉ gửi tệp đang mở cho g++. Tác vụ **Build quản lý đơn hàng** biên dịch đầy đủ các tệp cần cho chương trình.

## Chạy thử với menu

- **Đặt hàng**. Chọn **11** để thêm sản phẩm vào giỏ cá nhân. Nhập mã sản phẩm và số lượng. Có thể lặp lại để thêm dòng hàng. Chọn **1**, chọn phương thức thanh toán rồi nhập họ tên, số điện thoại và địa chỉ người nhận. Sau khi đặt thành công, giỏ trống và chương trình hiển thị mã đơn.
- **COD**. Chọn COD ở bước đặt hàng. Chọn **3** để ghi nhận kho đã giữ hàng và xác nhận đơn. Dùng mục **5** để gửi lần lượt *Đóng gói xong → Chờ người giao hàng → Đang giao → Đã giao*. Lần cập nhật cuối kèm phiếu thu mẫu. Xem trạng thái đơn và tiền ở mục **2**.
- **Thanh toán trực tuyến**. Tạo đơn chuyển khoản hoặc ví điện tử. Có thể chọn **3** trước để ghi nhớ kết quả giữ kho. Chọn **4** để nhận bản tin thu đã xác thực từ bộ mô phỏng, sau đó chọn **3** để xác nhận. Thử hủy ở mục **6** trước khi giao. Mục **2** hiển thị *Đang hoàn* và việc chờ kho xác nhận hoàn hàng nếu đã giữ kho. Gửi kết quả hoàn tại **7** và xác nhận hoàn kho tại **9**.
- **Thu muộn**. Tạo đơn thanh toán trực tuyến rồi hủy trước khi thu. Chọn **4** cho đơn đã hủy để mô phỏng tiền đến muộn. Đơn vẫn ở *Đã hủy* và khoản thu được chuyển sang luồng hoàn.
- **Chính sách thử**. Bản chạy thử dùng ngưỡng **2 lần hủy được chấp nhận trong 7 ngày**, tính theo thời điểm xử lý. Mục **10** hiển thị số lần hủy trong kỳ. Thay giới hạn, số ngày và lý do bằng cấu hình khi tạo `QuyDinhHuyDon`.

## Chạy với dữ liệu của nhóm

Sau khi build, chạy trong terminal VS Code từ thư mục gốc của kho.

```sh
./quan_ly_don_hang.exe --du-lieu data/ban_tin_nhom.txt
```

Với tùy chọn `--du-lieu`, bạn đặt hàng trên menu trước. Khi chọn **0** hoặc kết thúc đầu vào, chương trình đọc bản tin cho các mã đơn đã có và in kết quả. Tệp mẫu có 15 bản tin về kho, giao hàng, hủy và thanh toán. Để tái hiện ví dụ, dùng mục **11** và **1** lần lượt tạo ba đơn trong cùng phiên.

| Đơn | Sản phẩm trong giỏ | Phương thức | Kết quả sau khi đọc tệp |
| --- | --- | --- | --- |
| DH-1 | 2 vở `SP-01` và 1 bút `SP-02` | COD | Đã giao, đã thu 40.000 đồng |
| DH-2 | 1 vở `SP-01` | Chuyển khoản | Đã hủy, đã hoàn 15.000 đồng |
| DH-3 | 1 bút `SP-02` | Ví điện tử | Đã hủy, đang hoàn 10.000 đồng |

Bạn có thể sao chép và sửa file mẫu rồi truyền đường dẫn của file mới. Lưu bằng UTF-8, dùng một bản tin mỗi dòng và ngăn cách các cột bằng `|`. Dòng trống và dòng bắt đầu bằng `#` được bỏ qua. Các trường văn bản có thể chứa khoảng trắng và tiếng Việt có dấu. Cờ thành công/xác thực dùng `1` hoặc `0`. Số tiền là số nguyên VND.

| Bản tin | Các cột sau tên bản tin |
| --- | --- |
| `KHO` | `maDon\|daGiuKho` |
| `NGUOI5` | `maDon\|trangThai`. Có thể nối thêm `\|maPhieuThu\|soTien\|thanhCong\|daXacThuc` cho bản tin COD. |
| `THU_ONLINE` | `maDon\|maGiaoDich\|kenh\|taiKhoanNhan\|soTien\|thanhCong\|daXacThuc` |
| `HUY` | `maDon\|maYeuCau\|maKhach\|lyDo` |
| `HOAN_TIEN` | `maDon\|maGiaoDich\|maHoanTien\|soTien\|thanhCong\|daXacThuc` |
| `HOAN_KHO` | `maDon` |

Cột `maDon` phải trùng mã đơn đã được tạo trong phiên. Bản tin người 5 dùng lần lượt `DongGoiXong`, `ChoShipper`, `DangGiao`, `DaGiao` sau khi đơn đã xác nhận. Mã hoàn phải trùng mã do hệ thống phát, ví dụ `HT-DH-2` trong tệp mẫu.

Mỗi lượt chạy bắt đầu với danh sách đơn mới và dùng chung một mốc thời gian cho các yêu cầu hủy trong file. Khi một dòng sai, chương trình in số dòng và xử lý tiếp các dòng sau. Mã thoát `1` báo có dòng bị từ chối hoặc lỗi đọc file. Các cờ xác thực trong file chỉ phục vụ mô phỏng.

## Ghép các phần của nhóm

Mỗi lớp nghiệp vụ có một file khai báo trong `include/` và một file phần thân trong `src/`, cùng tên với lớp. Khi ghép nhóm, lấy các cặp file sau và header dùng chung `include/KieuChung.h`.

| Nhóm | Tên lớp và tên cặp file `.h` / `.cpp` |
| --- | --- |
| Đơn hàng | `ChiTietDonHang`, `DonHang`, `QuanLyDonHang` |
| Hủy đơn | `QuyDinhHuyDon`, `YeuCauHuyDon` |
| Thanh toán | `ThanhToan`, `ThanhToanCOD`, `ThanhToanOnline`, `ThanhToanChuyenKhoan`, `ThanhToanViDienTu` |

Trong bản ghép, dùng `main.cpp` của nhóm. Ghép phần giỏ hàng qua `NhanDonTuGioHang.h/.cpp`; phần vận hành hiện dùng `KetNoiMoPhong.h/.cpp`. `DocDuLieuNhom.h/.cpp` và file trong `data/` dùng để chạy thử với dữ liệu mẫu. Thư mục `tests/` chứa chương trình kiểm thử riêng.

### Nhận dữ liệu từ giỏ hàng của thành viên 3

Phần 3 nằm trong `gio_hang/`. Hai phần dùng chung `KetNoiGioHang.h` của thành viên 3. Phần 4 khai báo hàm nhận đơn trong `NhanDonTuGioHang.h`. Nếu dự án nhóm đã có các tệp của phần 3, trỏ đường dẫn include đến thư mục đó và biên dịch mỗi tệp nguồn một lần.

Trong chương trình chung, `gio` là giỏ đang dùng, `quyen` lấy từ phiên đăng nhập. Màn hình đặt hàng cung cấp `nguoiNhan` và `phuongThuc`. Có thể nối hai phần như sau.

```cpp
#include "GioHang.h"
#include "NhanDonTuGioHang.h"

// Trong hàm xử lý đặt hàng:
string maDon;
bool daDat = gio.datHang(quyen, [&](const DuLieuDatHangTuGio& duLieu){
    maDon = banhang::taoDonTuNguoi3(quanLy, duLieu, nguoiNhan, phuongThuc, cauHinh);
    return true;
});
```

`datHang()` kiểm tra quyền và tồn kho, rồi gửi `maGioHang`, `maKhachHang`, `chiTiet` và `tongTien`. Mỗi `DongDatHangTuGio` có `maSanPham`, `tenSanPham`, `soLuong` và `donGia`. Phần 4 lưu mã giỏ vào đơn và sao chép các dòng sản phẩm. Giá và tổng tiền từ giỏ phải là số nguyên đồng trong phạm vi `int64_t`. Phần 4 đối chiếu tổng tiền với tổng các dòng trước khi tạo đơn.

Hàm nhận trả mã đơn sau khi lưu thành công. Dữ liệu sai gây ngoại lệ để màn hình đặt hàng hiển thị lý do và giỏ giữ lại sản phẩm. Giỏ mua ngay cũng dùng hàm nhận này qua `xacNhanMuaNgay()`. Mục **1** trong menu sử dụng `GioHangCaNhan` thật của phiên hiện tại. Người dùng chọn sản phẩm và nhập thông tin người nhận khi đặt hàng. Phiên khách và danh mục hai sản phẩm là dữ liệu chạy thử cho đến khi ghép phần đăng nhập và danh mục của nhóm.

- **Kho**. Truyền kết quả giữ hàng từ luồng kho vào `xacNhanDon()`. Nếu `canHoanKho()` trả về `true` sau khi hủy, luồng kho cần hoàn hàng và gọi `ghiNhanHoanKho()` sau khi thành công. Việc gọi lại xác nhận chỉ trả kết quả đã ghi nhận.
- **Người 5 – Vận hành**. `capNhatTuNguoi5()` gọi `getmadon()`, `gettrangthaimoi()`, `getketquathucod()`. Nếu bản tin có phiếu thu, bộ chuyển tiếp kiểm tra mã đơn và ghi nhận tiền trước khi cập nhật trạng thái giao. Khi ghép nguồn thật, đổi phần ánh xạ trong bộ chuyển tiếp. Mô-đun này kiểm tra thứ tự trạng thái và lưu kết quả nhận được.
- **Thanh toán**. `KieuChung.h` định nghĩa `KQThu` và `KQHoan` dùng chung. Kênh mẫu là `COD`, `CHUYEN_KHOAN:<maNganHang>` hoặc `VI_DIEN_TU:<nhaCungCap>`. Luồng tin cậy cần xác thực bản tin trước khi chuyển vào mô-đun. Các mã tài khoản, ví và giao dịch trong bản chạy thử là dữ liệu mẫu. Hàm `GuiYeuCauHoan` có thể mô phỏng việc tiếp nhận yêu cầu thất bại bằng cách trả `false`. Mặc định, kênh mô phỏng tiếp nhận yêu cầu và chờ bản tin hoàn tiền riêng.
- **Gửi lại**. Nếu gửi yêu cầu hoàn thất bại, đơn vẫn đã hủy và tiền vẫn ở *Đã thu*. Gọi `thuLaiYeuCauHoan(maDon)` để gửi lại với cùng mã hoàn. Kết quả hoàn lỗi giữ tiền ở *Đang hoàn* để đối soát. Với yêu cầu hủy gửi lặp, giữ nguyên mã yêu cầu, mã đơn, mã khách, lý do và thời điểm gửi. Cùng mã với nội dung khác trả `TuChoi`; lịch sử của yêu cầu gốc vẫn tra cứu được bằng `timYeuCauHuy()`.

Dữ liệu lưu trong bộ nhớ và mất khi thoát. Chương trình xử lý từng bản tin theo thứ tự. Khi chuyển sang lưu trữ thật hoặc đa luồng, cần lưu mã yêu cầu/giao dịch, trạng thái và kết quả bền vững cùng cơ chế cập nhật nguyên tử để chống xử lý trùng.

## Phong cách mã C++

Dùng `using namespace std;` như trong các bài mẫu. Đặt tên lớp, hàm và biến bằng tiếng Việt không dấu, chẳng hạn `DonHang`, `inThongTinDon()` và `maDon`. Getter viết ngay trong lớp như bài mẫu, dùng tên chữ thường và trả dữ liệu chuỗi bằng giá trị, chẳng hạn `string getmadon() const { return this->maDon; }`. Các getter đọc dữ liệu có `const`. Các thao tác cập nhật trạng thái đi qua hàm nghiệp vụ kiểm tra điều kiện. Viết lời nhắc, thông báo và chú thích bằng tiếng Việt có dấu. Trong file `.h`, đặt dòng này trong namespace của mô-đun để giới hạn phạm vi khi ghép nhóm.

## Mô hình lớp và bốn tính chất OOP

```mermaid
classDiagram
    QuanLyDonHang "1" *-- "*" DonHang
    QuanLyDonHang "1" *-- "1" QuyDinhHuyDon
    QuanLyDonHang "1" *-- "*" YeuCauHuyDon
    DonHang "1" *-- "1..*" ChiTietDonHang
    DonHang "1" *-- "1" ThanhToan
    ThanhToan <|-- ThanhToanCOD
    ThanhToan <|-- ThanhToanOnline
    ThanhToanOnline <|-- ThanhToanChuyenKhoan
    ThanhToanOnline <|-- ThanhToanViDienTu
```

- **Đóng gói**. Các thuộc tính nghiệp vụ là `private`, dữ liệu đọc qua getter `const` và chuyển trạng thái qua hàm nghiệp vụ. Chỉ `DonHang` và `YeuCauHuyDon` khai báo `friend class QuanLyDonHang`.
- **Kế thừa**. `ThanhToanCOD` và `ThanhToanOnline` kế thừa `ThanhToan`. `ThanhToanChuyenKhoan` và `ThanhToanViDienTu` kế thừa `ThanhToanOnline`.
- **Đa hình**. `DonHang` giữ một `unique_ptr<ThanhToan>` và gọi đúng cách xác nhận, thu hoặc xử lý hủy theo đối tượng cụ thể.
- **Trừu tượng**. `ThanhToan` khai báo các hàm thuần ảo của luồng thanh toán. `ThanhToanOnline` vẫn trừu tượng vì để các lớp con xác minh giao dịch và tiếp nhận yêu cầu hoàn theo kênh.

## Kiểm thử

Trong VS Code, nhấn **Ctrl+Shift+P**, chọn **Tasks: Run Task** rồi chọn **Chạy kiểm thử đơn hàng**. Tác vụ này biên dịch bộ kiểm thử với `-Iinclude`, liên kết các tệp nghiệp vụ và chạy từ thư mục gốc để đọc được dữ liệu mẫu.

```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude -Igio_hang src/ChiTietDonHang.cpp src/DonHang.cpp src/QuanLyDonHang.cpp src/QuyDinhHuyDon.cpp src/YeuCauHuyDon.cpp src/ThanhToan.cpp src/ThanhToanCOD.cpp src/ThanhToanOnline.cpp src/ThanhToanChuyenKhoan.cpp src/ThanhToanViDienTu.cpp src/KetNoiMoPhong.cpp src/DocDuLieuNhom.cpp src/NhanDonTuGioHang.cpp gio_hang/ChiTietGioHang.cpp gio_hang/ChiTietGioHangGioiHan.cpp gio_hang/ChiTietGioHangThuong.cpp gio_hang/GioHang.cpp gio_hang/GioHangCaNhan.cpp gio_hang/GioHangMuaNgay.cpp tests/kiem_thu.cpp -o kiem_thu_don_hang.exe
./kiem_thu_don_hang.exe
```

Bộ kiểm thử bao gồm cả hai loại giỏ thật và bước đối chiếu tiền trước khi tạo đơn. Ngoài luồng đặt đơn, xác nhận, thu tiền, hủy và hoàn, bộ kiểm thử đối chiếu trạng thái từ file mẫu, kiểm tra việc tiếp tục sau dòng sai, ngăn dùng cùng giao dịch cho hai đơn và xử lý 1.000 đơn với 6.000 bản tin sau đặt hàng.
