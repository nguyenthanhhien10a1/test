#pragma once
#include "NguoiDung.cpp"        // Kế thừa từ NguoiDung
#include "ThongTinLienHeKH.cpp" // Khách hàng "có một" thông tin liên hệ

// Mục đích: Đại diện cho khách hàng. KẾ THỪA phần tài khoản từ NguoiDung,
// thêm thông tin liên hệ (COMPOSITION) và quyền riêng của khách hàng.
class KhachHang : public NguoiDung {
    private:
    // Mục đích: Thông tin liên hệ là thuộc tính, tạo và mất cùng lúc với KhachHang.
    ThongTinLienHeKH LienHe;

    public:
    // Mục đích: Gọi constructor của cha (có sẵn vai trò KHACH_HANG) và constructor của thông tin liên hệ.
    KhachHang(const char *ma, const char *tenDN, const char *mk,
              const char *ten, const char *mail,
              const char *sdt, const char *dc)
        : NguoiDung(ma, tenDN, mk, ten, mail, VAITRO_KHACHHANG), LienHe(sdt, dc) {
    }

    // Mục đích: Truy cập thông tin liên hệ qua tham chiếu (lớp này cấm sao chép),
    // mọi thay đổi vẫn phải qua Set... có kiểm tra.
    ThongTinLienHeKH &GetLienHe() { return LienHe; }

    // ---- TRỪU TƯỢNG -> đã viết ----
    // Mục đích: Khách hàng CHỈ được xem hồ sơ, không được sửa. Khác với NhanVien.
    bool KiemTraQuyenHan(const char *quyen) const {
        if (quyen == NULL) return false;
        if (strcmp(quyen, QUYEN_XEMHOSO) == 0) return true;
        return false;
    }

    // ---- ĐA HÌNH LÚC CHẠY: ghi đè ----
    // Mục đích: In phần chung (của cha) rồi in thêm thông tin liên hệ.
    void XuatThongTin() const {
        NguoiDung::XuatThongTin();
        LienHe.Xuat();
    }

    // Mục đích: Nhập phần chung (của cha) rồi nhập thêm thông tin liên hệ.
    void NhapThongTin() {
        NguoiDung::NhapThongTin();
        char sdt[100], dc[100];
        cout << "So dien thoai: ";
        cin.getline(sdt, 100);
        cout << "Dia chi: ";
        cin.getline(dc, 100);
        if (LienHe.SetSoDienThoai(sdt) == false) cout << "SDT khong hop le, giu nguyen." << endl;
        if (LienHe.SetDiaChi(dc) == false) cout << "Dia chi khong hop le, giu nguyen." << endl;
    }
};