#pragma once
#include "NguoiDung.cpp"      // Kế thừa từ NguoiDung
#include "HoSoLamViecNV.cpp"  // Nhân viên "có một" hồ sơ làm việc

// Mục đích: Đại diện cho nhân viên. KẾ THỪA phần tài khoản từ NguoiDung,
// thêm hồ sơ làm việc (COMPOSITION) và quyền riêng theo từng loại nhân viên.
class NhanVien : public NguoiDung {
    private:
    // Mục đích: Hồ sơ là thuộc tính, tạo cùng lúc với NhanVien và mất cùng lúc với NhanVien.
    HoSoLamViecNV HoSo;

    public:
    // Mục đích: Gọi constructor của cha (nhận vai trò nhân viên cụ thể) và constructor của hồ sơ.
    NhanVien(const char *ma, const char *tenDN, const char *mk,
             const char *ten, const char *mail,
             const char *cv, const char *pb, double luong,
             const char *vt = VAITRO_NHANVIEN)
        : NguoiDung(ma, tenDN, mk, ten, mail, LaVaiTroNhanVienHopLe(vt) ? vt : VAITRO_NHANVIEN),
          HoSo(cv, pb, luong) {
    }

    // Mục đích: Kiểm tra mật khẩu xác nhận trước khi tạo tài khoản nhân viên.
    static bool KiemTraMatKhauTaoTK(const char *mk) {
        if (mk == NULL) return false;
        return strcmp(mk, MATKHAU_TAO_NV) == 0;
    }

    // Mục đích: Kiểm tra vai trò có thuộc một trong các vai trò nhân viên hợp lệ không.
    static bool LaVaiTroNhanVienHopLe(const char *vt) {
        if (vt == NULL) return false;
        return strcmp(vt, VAITRO_NHANVIEN) == 0 ||
               strcmp(vt, VAITRO_NV_GIOHANG) == 0 ||
               strcmp(vt, VAITRO_NV_SANPHAM) == 0 ||
               strcmp(vt, VAITRO_NV_KHO) == 0;
    }

    // Mục đích: Cho bên ngoài truy cập hồ sơ, nhưng vẫn phải đi qua Set... có kiểm tra của HoSoLamViecNV.
    HoSoLamViecNV &GetHoSo() { return HoSo; }

    // ---- TRỪU TƯỢNG -> đã viết: lớp cha BẮT BUỘC lớp con tự quyết định quyền ----
    // Mục đích: Nhân viên có quyền xem/sửa hồ sơ và quyền riêng theo bộ phận (giỏ hàng, sản phẩm, kho).
    bool KiemTraQuyenHan(const char *quyen) const {
        if (quyen == NULL) return false;
        if (strcmp(quyen, QUYEN_XEMHOSO) == 0) return true;
        if (strcmp(quyen, QUYEN_SUAHOSO) == 0) return true;
        if (strcmp(GetVaiTro(), VAITRO_NV_GIOHANG) == 0 && strcmp(quyen, QUYEN_QL_GIOHANG) == 0) return true;
        if (strcmp(GetVaiTro(), VAITRO_NV_SANPHAM) == 0 && strcmp(quyen, QUYEN_QL_SANPHAM) == 0) return true;
        if (strcmp(GetVaiTro(), VAITRO_NV_KHO) == 0 && strcmp(quyen, QUYEN_QL_KHO) == 0) return true;
        return false;
    }

    // ---- ĐA HÌNH LÚC CHẠY: ghi đè ----
    // Mục đích: In phần chung (của cha) rồi in thêm hồ sơ làm việc.
    void XuatThongTin() const {
        NguoiDung::XuatThongTin();
        HoSo.Xuat();
    }

    // Mục đích: Nhập phần chung (của cha) rồi nhập thêm hồ sơ làm việc.
    void NhapThongTin() {
        NguoiDung::NhapThongTin();
        char cv[100], pb[100];
        double l;
        cout << "Chuc vu: ";
        cin.getline(cv, 100);
        cout << "Phong ban: ";
        cin.getline(pb, 100);
        cout << "Luong: ";
        while (!(cin >> l)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Luong khong hop le, vui long nhap so: ";
        }
        cin.ignore(1000, '\n');   // Bỏ ký tự Enter còn sót lại sau khi nhập số
        if (HoSo.SetChucVu(cv) == false) cout << "Chuc vu khong hop le, giu nguyen." << endl;
        if (HoSo.SetPhongBan(pb) == false) cout << "Phong ban khong hop le, giu nguyen." << endl;
        if (HoSo.SetLuong(l) == false) cout << "Luong khong hop le, giu nguyen." << endl;
    }
};