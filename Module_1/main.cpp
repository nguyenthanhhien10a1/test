#include "Quyen.cpp"
#include "NhanVien.cpp"
#include "KhachHang.cpp"

// Mục đích: Số lượng tối đa người dùng trong danh sách (mảng con trỏ cố định).
const int TOIDA = 50;

// Mục đích: Đọc số nguyên an toàn từ bàn phím, tránh lỗi trôi lệnh hoặc lặp vô hạn khi nhập sai.
int DocSoNguyen(const char *loiNhac) {
    int giaTri;
    cout << loiNhac;
    while (!(cin >> giaTri)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Gia tri khong hop le, vui long nhap so: ";
    }
    cin.ignore(1000, '\n');   // Bỏ ký tự Enter còn sót lại sau khi nhập số
    return giaTri;
}

// Mục đích: Tìm vị trí người dùng theo tên đăng nhập. Không thấy thì trả về -1.
int TimTheoTenDN(NguoiDung *ds[], int n, const char *tenDN) {
    for (int i = 0; i < n; i++) {
        if (strcmp(ds[i]->GetTenDangNhap(), tenDN) == 0) return i;
    }
    return -1;
}

// Mục đích: Đăng ký tài khoản mới (Khách hàng hoặc Nhân viên).
// Nhận vào NguoiDung *ds[] (con trỏ CHA) nên chứa được cả hai loại CON (KẾ THỪA + ĐA HÌNH).
// Sau khi đăng ký xong sẽ quay trở lại menu đầu tiên.
void DangKyTaiKhoan(NguoiDung *ds[], int &n) {
    if (n >= TOIDA) {
        cout << "Danh sach tai khoan da day." << endl;
        return;
    }

    cout << "\n--- DANG KY TAI KHOAN ---" << endl;
    cout << "Chon vai tro:" << endl;
    cout << "1. Khach hang" << endl;
    cout << "2. Nhan vien" << endl;
    int loai = DocSoNguyen("Chon (1 hoac 2): ");

    const char *vaiTroNV = VAITRO_NHANVIEN;
    const char *phongBanMacDinh = "Chua co";

    if (loai == 2) {
        // Mục đích: Yêu cầu mật khẩu xác nhận "666" trước khi cho phép tạo tài khoản nhân viên.
        char mkXacNhan[100];
        cout << "Nhap mat khau tao tai khoan nhan vien: ";
        cin.getline(mkXacNhan, 100);
        if (!NhanVien::KiemTraMatKhauTaoTK(mkXacNhan)) {
            cout << "Sai mat khau xac nhan! Khong the tao tai khoan nhan vien." << endl;
            return;
        }

        // Mục đích: Chia nhân viên thành 3 vai trò chuyên biệt.
        cout << "Chon loai nhan vien:" << endl;
        cout << "1. Nhan vien gio hang" << endl;
        cout << "2. Nhan vien san pham" << endl;
        cout << "3. Nhan vien kho" << endl;
        int loaiNV = DocSoNguyen("Chon (1-3): ");

        if (loaiNV == 1) {
            vaiTroNV = VAITRO_NV_GIOHANG;
            phongBanMacDinh = "Gio hang";
        } else if (loaiNV == 2) {
            vaiTroNV = VAITRO_NV_SANPHAM;
            phongBanMacDinh = "San pham";
        } else if (loaiNV == 3) {
            vaiTroNV = VAITRO_NV_KHO;
            phongBanMacDinh = "Kho";
        } else {
            cout << "Loai nhan vien khong hop le." << endl;
            return;
        }
    } else if (loai != 1) {
        cout << "Lua chon vai tro khong hop le." << endl;
        return;
    }

    char ma[100], tenDN[100], mk[100];
    cout << "Ma nguoi dung: ";
    cin.getline(ma, 100);
    cout << "Ten dang nhap: ";
    cin.getline(tenDN, 100);
    if (TimTheoTenDN(ds, n, tenDN) != -1) {
        cout << "Ten dang nhap da ton tai." << endl;
        return;
    }
    cout << "Mat khau (it nhat 6 ky tu): ";
    cin.getline(mk, 100);

    NguoiDung *moi = NULL;
    if (loai == 1) {
        // Giữ nguyên luồng đăng ký bình thường đối với khách hàng.
        moi = new KhachHang(ma, tenDN, mk, "", "", "000000000", "Chua co");
    } else {
        // Giá trị khởi tạo mặc định; NhapThongTin() sẽ nhập chi tiết ngay sau đó.
        moi = new NhanVien(ma, tenDN, mk, "", "", "Nhan vien", phongBanMacDinh, 0, vaiTroNV);
    }

    // Mục đích: DangKy() kiểm tra điều kiện; sai thì hủy ngay, không để rò rỉ bộ nhớ.
    if (moi->DangKy() == false) {
        cout << "Dang ky that bai (ma/ten rong hoac mat khau duoi 6 ky tu)." << endl;
        delete moi;
        return;
    }

    moi->NhapThongTin();   // ĐA HÌNH: NhanVien hỏi hồ sơ, KhachHang hỏi thông tin liên hệ
    ds[n] = moi;
    n++;
    cout << "Dang ky thanh cong (" << moi->GetVaiTro() << ")." << endl;
}

// Mục đích: Đăng nhập tài khoản, kết quả phụ thuộc vào DangNhap() của lớp cha.
void DangNhapTaiKhoan(NguoiDung *ds[], int n) {
    if (n == 0) {
        cout << "Chua co tai khoan nao. Vui long dang ky truoc." << endl;
        return;
    }

    char tenDN[100], mk[100];
    cout << "\n--- DANG NHAP ---" << endl;
    cout << "Ten dang nhap: ";
    cin.getline(tenDN, 100);
    cout << "Mat khau: ";
    cin.getline(mk, 100);

    int vt = TimTheoTenDN(ds, n, tenDN);
    if (vt == -1) {
        cout << "Khong tim thay tai khoan." << endl;
        return;
    }

    if (!ds[vt]->DangNhap(tenDN, mk)) {
        cout << "Sai mat khau hoac tai khoan bi khoa." << endl;
        return;
    }

    cout << "Dang nhap thanh cong (" << ds[vt]->GetVaiTro() << ")." << endl;

    int chon;
    do {
        cout << "\n--- PHIEN DANG NHAP (" << ds[vt]->GetTenDangNhap() << ") ---" << endl;
        cout << "1. Xem thong tin tai khoan" << endl;
        cout << "2. Kiem tra quyen han" << endl;
        cout << "0. Dang xuat" << endl;
        chon = DocSoNguyen("Chon: ");

        switch (chon) {
            case 1:
                ds[vt]->XuatThongTin();
                break;
            case 2:
                // ĐA HÌNH: cùng câu hỏi kiểm tra quyền, nhân viên và khách hàng trả lời khác nhau
                cout << "Quyen xem ho so: " << (ds[vt]->KiemTraQuyenHan(QUYEN_XEMHOSO) ? "CO" : "KHONG") << endl;
                cout << "Quyen sua ho so: " << (ds[vt]->KiemTraQuyenHan(QUYEN_SUAHOSO) ? "CO" : "KHONG") << endl;
                cout << "Quyen quan ly gio hang: " << (ds[vt]->KiemTraQuyenHan(QUYEN_QL_GIOHANG) ? "CO" : "KHONG") << endl;
                cout << "Quyen quan ly san pham: " << (ds[vt]->KiemTraQuyenHan(QUYEN_QL_SANPHAM) ? "CO" : "KHONG") << endl;
                cout << "Quyen quan ly kho: " << (ds[vt]->KiemTraQuyenHan(QUYEN_QL_KHO) ? "CO" : "KHONG") << endl;
                break;
            case 0:
                ds[vt]->DangXuat();
                cout << "Da dang xuat." << endl;
                break;
            default:
                cout << "Lua chon khong hop le." << endl;
        }
    } while (chon != 0);
}

int main() {
    NguoiDung *ds[TOIDA];
    int n = 0;
    int chon;

    do {
        // Mục đích: Hiển thị menu đầu tiên gồm 3 lựa chọn: Đăng nhập, Đăng ký và Thoát.
        cout << "\n===== HE THONG NGUOI DUNG =====" << endl;
        cout << "1. Dang nhap" << endl;
        cout << "2. Dang ky" << endl;
        cout << "0. Thoat" << endl;
        chon = DocSoNguyen("Chon: ");

        switch (chon) {
            case 1: DangNhapTaiKhoan(ds, n); break;
            case 2: DangKyTaiKhoan(ds, n); break;
            case 0: cout << "Tam biet." << endl; break;
            default: cout << "Lua chon khong hop le." << endl;
        }
    } while (chon != 0);

    // Dọn dẹp bộ nhớ (quan trọng): destructor virtual đảm bảo dọn đúng từng loại
    for (int i = 0; i < n; i++)
        delete ds[i];

    return 0;
}