#pragma once

#include <map>
#include <memory>
#include <string>

namespace taikhoan {
class NguoiDung;
}

namespace ghepnhom {

enum class VaiTro { KhachHang, Admin, SanPham, Kho, DongGoi, GiaoHang, ThongKe };

class QuanLyPhanQuyen {
private:
    struct TaiKhoan {
        std::unique_ptr<taikhoan::NguoiDung> nguoi;
        VaiTro vaiTro;
        std::string maKhach;
    };

    std::map<std::string, TaiKhoan> danhSach;
    TaiKhoan* hienTai = nullptr;
    int soKhach = 0;

    void themNhanVien(const std::string& tenDN, const std::string& matKhau,
                      const std::string& hoTen, const std::string& email, VaiTro chucVu);
    void nhapTaiKhoan(bool nhanVien);
    void suaTaiKhoan(int chon);
    void hienThi(const TaiKhoan& tk) const;

public:
    QuanLyPhanQuyen();
    ~QuanLyPhanQuyen();
    void dangKy();
    bool dangNhap();
    void dangXuat();
    bool coQuyen(VaiTro vaiTro) const;
    std::string maKhach() const;
    std::string maNguoiDung() const;
    std::string hoTen() const;
    void thongTin() const;
    void menuAdmin();
};

}
