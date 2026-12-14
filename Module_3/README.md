# Module 3 | Chạy thử riêng

Bản chạy thử dùng khách hàng mẫu `KH01` và sáu sản phẩm mẫu. Menu mở trực tiếp và hiển thị tiếng Việt có dấu trong Terminal.

1. Mở thư mục này hoặc workspace `D:\Code` trong VS Code.
2. Mở `main.cpp` rồi bấm **▶ Run Code** hoặc **Run C/C++ File**. Khi VS Code hỏi trình biên dịch, chọn `g++.exe`.
3. Chọn **8. Tạo thêm đơn hàng mới**. Trong menu đơn mới, chọn **1** để thêm sản phẩm và **3** để xác nhận. Lặp lại mục **8** để tạo đơn kế tiếp cho cùng tài khoản. Mỗi đơn có một mã riêng, ví dụ `DH0001` và `DH0002`.
4. Chọn **9. Xem mã đơn hàng của tôi** để xem các đơn đã tạo trong phiên chạy.

Trong danh mục chọn sản phẩm, mục **4. Sản phẩm giới hạn** hiển thị mặt hàng như `DT03` (tối đa 2 mỗi đơn) và `TT03` (tối đa 1 mỗi đơn). Giới hạn được kiểm tra cả khi thêm nhiều lần cùng mã, đổi số lượng và trước khi đặt hàng.

Mục **8** có giỏ tạm riêng. Giỏ hàng đang dùng ở menu chính vẫn được giữ khi tạo hoặc hủy đơn mới. **Đặt hàng thử**, **Mua ngay thử** và **Tạo thêm đơn hàng mới** dùng chung danh sách đơn và tồn kho mẫu trong bộ nhớ của phiên chạy.

`main.cpp` nạp các tệp triển khai của giỏ hàng để nút Run có thể biên dịch riêng tệp này. Dùng [Module3_10Lop_BanGiao](../Module3_10Lop_BanGiao) khi đưa mã cho nhóm.
