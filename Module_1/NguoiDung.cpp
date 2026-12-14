#pragma once
#include <iostream>
#include <cstring>
#include "Quyen.cpp"

using namespace std;

// Mục đích: Lớp CHA TRỪU TƯỢNG chứa mọi thứ chung của người dùng (tài khoản, đăng nhập, thông tin cơ bản).
// NhanVien và KhachHang sẽ KẾ THỪA lớp này.
class NguoiDung {
    private:
    // Mục đích của private: Mật khẩu và trạng thái đăng nhập không được sửa trực tiếp từ bên ngoài.
    // Muốn đổi phải đi qua DangKy / DangNhap / ... có kiểm tra.
    char *MaNguoiDung;
    char *TenDangNhap;
    char *MatKhau;      
    char *HoTen;
    char *Email;
    char *VaiTro;
    bool HoatDong;      // Đã đăng ký và đang được phép dùng tài khoản
    bool DangDangNhap;  // Phiên đăng nhập hiện tại

    // Mục đích: Sao chép chuỗi bằng new[] để hủy đúng cặp bằng delete[]. NULL thì coi như chuỗi rỗng.
    static char *SaoChep(const char *s) {
        if (s == NULL) s = "";
        char *kq = new char[strlen(s) + 1];
        strcpy(kq, s);
        return kq;
    }

    public:
    // Mục đích: Tạo người dùng mới. Mới tạo thì CHƯA kích hoạt, phải gọi DangKy().
    NguoiDung(const char *ma, const char *tenDN, const char *mk,
              const char *ten = "", const char *mail = "", const char *vt = "") {
        MaNguoiDung = SaoChep(ma);
        TenDangNhap = SaoChep(tenDN);
        MatKhau = SaoChep(mk);
        HoTen = SaoChep(ten);
        Email = SaoChep(mail);
        VaiTro = SaoChep(vt);
        HoatDong = false;
        DangDangNhap = false;
    }

    // Mục đích: Destructor VIRTUAL để delete qua con trỏ NguoiDung* vẫn dọn đúng phần của lớp con.
    virtual ~NguoiDung() {
        delete [] MaNguoiDung;
        delete [] TenDangNhap;
        delete [] MatKhau;
        delete [] HoTen;
        delete [] Email;
        delete [] VaiTro;
    }

    // Mục đích: Chặn sao chép, tránh 2 đối tượng cùng delete một vùng nhớ.
    NguoiDung(const NguoiDung &) = delete;
    NguoiDung &operator=(const NguoiDung &) = delete;

    // ---- Getter (ĐÓNG GÓI: cho đọc, không cho ghi). KHÔNG có getter cho MatKhau, có chủ ý ----
    const char *GetMa() const { return MaNguoiDung; }
    const char *GetTenDangNhap() const { return TenDangNhap; }
    const char *GetHoTen() const { return HoTen; }
    const char *GetEmail() const { return Email; }
    const char *GetVaiTro() const { return VaiTro; }
    bool DaKichHoat() const { return HoatDong; }
    bool DaDangNhap() const { return DangDangNhap; }

    // Mục đích: Đăng ký = kiểm tra điều kiện rồi mới kích hoạt tài khoản.
    bool DangKy() {
        if (strlen(MaNguoiDung) == 0 || strlen(TenDangNhap) == 0) return false;
        if (strlen(MatKhau) < 6) return false;
        HoatDong = true;
        return true;
    }

    // Mục đích: Đăng nhập. Tài khoản chưa kích hoạt hoặc bị khóa thì không vào được.
    bool DangNhap(const char *tenDN, const char *mk) {
        if (!HoatDong) return false;
        if (tenDN == NULL || mk == NULL) return false;
        if (strcmp(tenDN, TenDangNhap) != 0) return false;
        if (strcmp(mk, MatKhau) != 0) return false;
        DangDangNhap = true;
        return true;
    }

    void DangXuat() { DangDangNhap = false; }

    // Mục đích: Khóa tài khoản, đồng thời đăng xuất người dùng khỏi phiên hiện tại.
    void KhoaTaiKhoan() {
        HoatDong = false;
        DangDangNhap = false;
    }

    // ---- ĐA HÌNH LÚC BIÊN DỊCH: nạp chồng (cùng tên, khác tham số) ----
    // Mục đích: Cho phép cập nhật chỉ họ tên, hoặc cả họ tên lẫn email.
    bool CapNhatThongTin(const char *tenMoi) {
        if (tenMoi == NULL || strlen(tenMoi) == 0) return false;
        delete [] HoTen;
        HoTen = SaoChep(tenMoi);
        return true;
    }
    bool CapNhatThongTin(const char *tenMoi, const char *mailMoi) {
        // Kiểm tra CẢ HAI trước rồi mới ghi, để không bị "cập nhật nửa chừng".
        if (tenMoi == NULL || strlen(tenMoi) == 0) return false;
        if (mailMoi == NULL || strchr(mailMoi, '@') == NULL) return false;
        delete [] HoTen;
        delete [] Email;
        HoTen = SaoChep(tenMoi);
        Email = SaoChep(mailMoi);
        return true;
    }

    // ---- ĐA HÌNH LÚC CHẠY: virtual, lớp con sẽ ghi đè để thêm phần riêng ----
    // Mục đích: Nhập thông tin chung từ bàn phím. Lớp con gọi lại bản này rồi nhập thêm phần riêng.
    virtual void NhapThongTin() {
        char ten[100], mail[100];
        cout << "Ho ten: ";
        cin.getline(ten, 100);
        cout << "Email: ";
        cin.getline(mail, 100);
        if (CapNhatThongTin(ten, mail) == false)
            cout << "Thong tin khong hop le, giu nguyen du lieu cu." << endl;
    }

    // Mục đích: In thông tin chung. Lớp con gọi lại bản này rồi in thêm phần riêng.
    virtual void XuatThongTin() const {
        cout << "Ma: " << MaNguoiDung << ", Ten dang nhap: " << TenDangNhap
             << ", Ho ten: " << HoTen << ", Email: " << Email
             << ", Vai tro: " << VaiTro << endl;
    }

    // ---- TRỪU TƯỢNG: hàm thuần ảo, lớp con BẮT BUỘC tự viết ----
    // Mục đích: Mỗi loại người dùng có quyền khác nhau, lớp cha không thể quyết định thay.
    virtual bool KiemTraQuyenHan(const char *quyen) const = 0;
};