// Nạp Windows trước các thư viện dùng namespace std để tránh trùng tên byte.
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

#include "GhepNhom/NhapLieu.h"
#include <functional>
#include <iomanip>
#include <map>
#include <memory>

#if __has_include("Module_1/KhachHang.cpp")
#include "GhepNhom/QuanLyPhanQuyen.h"
#define CO_TAI_KHOAN
#endif
#if __has_include("Module_2/KhoHang.h")
#include "GhepNhom/MenuSanPham.h"
#define CO_SAN_PHAM
#endif
#if defined(CO_SAN_PHAM) && __has_include("Module_3/GioHang.h")
#include "GhepNhom/MenuGioHang.h"
#define CO_GIO_HANG
#endif
#if defined(CO_GIO_HANG) && __has_include("Module_4/TaoDonHang.h")
#include "GhepNhom/MenuDonHang.h"
#define CO_DON_HANG
#endif
#if defined(CO_DON_HANG) && __has_include("Module_5/OOP Do an module 5/donhang/DonHangService.h")
#include "GhepNhom/MenuVanHanh.h"
#define CO_VAN_HANH
#endif

using namespace std;
using namespace ghepnhom;

void chuaSanSang(){
    cout << "Chức năng chưa sẵn sàng.\n";
}

int menuChinh(){
    cout << "\n===== HỆ THỐNG BÁN HÀNG =====\n1. Đăng nhập\n2. Đăng ký tài khoản khách hàng\n0. Thoát chương trình\n";
    return docSo("Chọn: ");
}

#ifdef CO_TAI_KHOAN

// Các mục chưa ghép vẫn có thể hiện trong menu khi thiếu thư mục của một thành viên.
struct MenuKhachHang {
    function<void()> sanPham = chuaSanSang;
    function<void()> timKiem = chuaSanSang;
    function<void()> gioHang = chuaSanSang;
    function<void()> datHang = chuaSanSang;
    function<void()> lichSu = chuaSanSang;

    void chay(QuanLyPhanQuyen& taiKhoan){
        while (cin && taiKhoan.coQuyen(VaiTro::KhachHang)){
            cout << "\n===== KHÁCH HÀNG =====\n1. Xem danh sách sản phẩm\n2. Tìm kiếm sản phẩm\n"
                 << "3. Quản lý giỏ hàng\n4. Đặt hàng và thanh toán\n5. Xem lịch sử đơn hàng\n"
                 << "6. Xem thông tin tài khoản\n0. Đăng xuất\n";
            try {
                switch (docSo("Chọn: ")){
                case 1: this->sanPham(); break;
                case 2: this->timKiem(); break;
                case 3: this->gioHang(); break;
                case 4: this->datHang(); break;
                case 5: this->lichSu(); break;
                case 6: taiKhoan.thongTin(); break;
                case 0: return;
                default: cout << "Lựa chọn không hợp lệ.\n";
                }
            } catch (const exception& loi){
                if (!cin) throw;
                cout << loi.what() << '\n';
            }
        }
    }
};

void chayChuongTrinh(){
    QuanLyPhanQuyen taiKhoan;
    MenuKhachHang khach;
    map<VaiTro, function<void()>> menu;
    menu[VaiTro::Admin] = [&](){ taiKhoan.menuAdmin(); };
    menu[VaiTro::KhachHang] = [&](){ khach.chay(taiKhoan); };

#ifdef CO_SAN_PHAM
    KhoHang kho;
    MenuSanPham sanPham(taiKhoan, kho);
    function<bool(const string&)> dangGiuHang = [](const string&){ return false; };
    menu[VaiTro::SanPham] = [&](){ sanPham.menuSanPham(dangGiuHang); };
    menu[VaiTro::Kho] = [&](){ sanPham.menuKho(); };
    khach.sanPham = [&](){ sanPham.xemDanhSach(); };
    khach.timKiem = [&](){ sanPham.timKiem(); };
#endif

#ifdef CO_DON_HANG
    // Mọi phiên đăng nhập dùng chung một danh sách đơn.
    vector<string> lyDo = {"Đặt nhầm", "Thay đổi nhu cầu"};
    banhang::QuanLyDonHang quanLy(banhang::QuyDinhHuyDon(2, 7, lyDo));
    function<void(const string&)> baoVanHanh = [](const string&){};
#ifdef CO_VAN_HANH
    VanHanh vanHanh(quanLy);
    MenuVanHanh nhanVien(taiKhoan, vanHanh);
    menu[VaiTro::DongGoi] = [&](){ nhanVien.dongGoi(); };
    menu[VaiTro::GiaoHang] = [&](){ nhanVien.giaoHang(); };
    menu[VaiTro::ThongKe] = [&](){ nhanVien.thongKe(); };
    baoVanHanh = [&](const string& ma){
        Ngay ngayDat = Ngay::homNay();
        vanHanh.nhanDon(ma, ngayDat, ngayDat.congNgay(3));
    };
#endif
    MenuDonHang donHang(taiKhoan, kho, quanLy, lyDo, baoVanHanh);
    dangGiuHang = [&](const string& ma){ return donHang.dangGiuHang(ma); };
    khach.lichSu = [&](){ donHang.xemDon(); };
#endif

#ifdef CO_GIO_HANG
    // Giữ giỏ theo mã khách qua các lần đăng xuất. Luôn tra tồn từ cùng một kho.
    map<string, unique_ptr<GioHangCaNhan>> dsGio;
    auto traCuu = [&](const string& ma, ThongTinSanPhamGioHang& tin){
        const auto* sp = kho.timTheoMa(ma);
        if (!sp || !sanPham.dangBan(ma)) return false;
        tin = {sp->getTenSP(), sanPham.giaBan(*sp), sp->getSoLuongTon(), sanPham.gioiHanMoiDon(ma)};
        return true;
    };
    auto layQuyen = [&](){
        return QuyenGioHang(taiKhoan.maKhach(), taiKhoan.coQuyen(VaiTro::KhachHang));
    };
    auto gioCuaToi = [&]() -> GioHangCaNhan& {
        string kh = taiKhoan.maKhach();
        if (kh.empty()) throw logic_error("Cần đăng nhập bằng tài khoản khách hàng.");
        auto& gio = dsGio[kh];
        if (!gio) gio = make_unique<GioHangCaNhan>("GH" + kh.substr(2), kh, traCuu);
        return *gio;
    };
#ifdef CO_DON_HANG
    auto nhanDon = [&](const DuLieuDatHangTuGio& gio){ return donHang.datHang(gio); };
    auto sauDat = [&](const string& ma){ donHang.sauDatHang(ma); };
#else
    auto nhanDon = [](const DuLieuDatHangTuGio&){ chuaSanSang(); return string{}; };
    auto sauDat = [](const string&){};
#endif
    MenuGioHang gioHang(kho, traCuu, layQuyen, nhanDon, sauDat, khach.lichSu);
    khach.gioHang = [&](){ gioHang.chay(gioCuaToi()); };
#ifdef CO_DON_HANG
    khach.datHang = [&](){ gioHang.datHang(gioCuaToi()); };
#endif
#endif

    while (cin){
        try {
            int chon = menuChinh();
            if (chon == 0) return;
            if (chon == 2) taiKhoan.dangKy();
            else if (chon != 1){
                cout << "Lựa chọn không hợp lệ.\n";
                continue;
            }
            if (!taiKhoan.dangNhap()) continue;
            bool coMenu = false;
            for (const auto& muc : menu){
                if (taiKhoan.coQuyen(muc.first)){
                    muc.second();
                    coMenu = true;
                    break;
                }
            }
            if (!coMenu) chuaSanSang();
        } catch (const exception& loi){
            if (cin) cout << loi.what() << '\n';
        }
        taiKhoan.dangXuat();
    }
}
#endif

int main(){
#ifdef CO_DON_HANG
    banhang::batTiengViet();
#elif defined(_WIN32)
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    cout << fixed << setprecision(0) << "Chào mừng bạn đến với hệ thống bán hàng!\n";
#ifdef CO_TAI_KHOAN
    chayChuongTrinh();
#else
    cout << "Đăng nhập và đăng ký cần Module_1. ";
    chuaSanSang();
    while (cin){
        try {
            if (menuChinh() == 0) break;
            chuaSanSang();
        } catch (const exception& loi){
            if (cin) cout << loi.what() << '\n';
        }
    }
#endif
    cout << "Đã thoát chương trình.\n";
    return 0;
}
