#ifdef _WIN32
#include <windows.h>
#endif

#include "GioHangMuaNgay.h"

#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

// VS Code có thể biên dịch riêng main.cpp khi bấm Run trên tệp đang mở.
// Nạp phần triển khai tại điểm chạy thử. Khi ghép, dùng main của dự án chung.
#include "BaoMatGioHang.cpp"
#include "ChiTietGioHang.cpp"
#include "ChiTietGioHangThuong.cpp"
#include "ChiTietGioHangGioiHan.cpp"
#include "LichSuGioHang.cpp"
#include "KiemTraGioHang.cpp"
#include "DongBoGioHang.cpp"
#include "GioHang.cpp"
#include "GioHangCaNhan.cpp"
#include "GioHangMuaNgay.cpp"

using namespace std;

struct SanPhamChayThu {
    string ma;
    int loai; // 1 là điện tử, 2 là thời trang.
    ThongTinSanPhamGioHang thongTin;
};

bool docSo(const char* loiNhac, int& so) {
    cout << loiNhac;
    string dong;
    if (!getline(cin, dong)) return false;

    istringstream noiDung(dong);
    char kyTuThua;
    if (!(noiDung >> so) || noiDung >> kyTuThua) {
        cout << "Vui lòng nhập một số nguyên.\n";
        return false;
    }
    return true;
}

SanPhamChayThu* timSanPhamChayThu(vector<SanPhamChayThu>& danhMuc, const string& ma) {
    for (SanPhamChayThu& sanPham : danhMuc) {
        if (sanPham.ma == ma) return &sanPham;
    }
    return nullptr;
}

bool chonSanPham(const vector<SanPhamChayThu>& danhMuc, string& ma) {
    cout << "\n1. Điện tử\n2. Thời trang\n3. Tất cả sản phẩm\n"
         << "4. Sản phẩm giới hạn\n0. Quay lại\n";
    int loai;
    if (!docSo("Chọn loại sản phẩm: ", loai) || loai == 0) return false;
    if (loai < 1 || loai > 4) {
        cout << "Loại sản phẩm không hợp lệ.\n";
        return false;
    }

    vector<string> cacMa;
    for (const SanPhamChayThu& sanPham : danhMuc) {
        const int gioiHan = sanPham.thongTin.gioiHanMoiDon;
        if (loai == 4 && gioiHan == 0) continue;
        if (loai <= 2 && sanPham.loai != loai) continue;

        cacMa.push_back(sanPham.ma);
        cout << cacMa.size() << ". " << sanPham.ma << " | " << sanPham.thongTin.tenSanPham
             << " | " << fixed << setprecision(0) << sanPham.thongTin.donGia << " đồng"
             << " | Còn " << sanPham.thongTin.tonKho;
        if (gioiHan > 0) cout << " | Tối đa " << gioiHan << " mỗi đơn";
        cout << '\n';
    }
    if (cacMa.empty()) {
        cout << "Danh mục này chưa có sản phẩm.\n";
        return false;
    }

    int viTri;
    if (!docSo("Chọn số thứ tự sản phẩm (0 để quay lại): ", viTri) || viTri == 0) return false;
    if (viTri < 1 || viTri > static_cast<int>(cacMa.size())) {
        cout << "Số thứ tự sản phẩm không hợp lệ.\n";
        return false;
    }

    ma = cacMa[viTri - 1];
    return true;
}

struct DonHangChayThu {
    string maDonHang;
    DuLieuDatHangTuGio duLieu;
};

string nhanDonChayThu(vector<SanPhamChayThu>& danhMuc, vector<DonHangChayThu>& cacDon,
                      const DuLieuDatHangTuGio& don) {
    // Mô phỏng Module 4 giữ tồn kho. Kiểm tra đủ các dòng rồi mới trừ kho.
    vector<SanPhamChayThu*> cacSanPham;
    for (const DongDatHangTuGio& dong : don.chiTiet) {
        SanPhamChayThu* sanPham = timSanPhamChayThu(danhMuc, dong.maSanPham);
        if (sanPham == nullptr || sanPham->thongTin.tonKho < dong.soLuong) return "";
        cacSanPham.push_back(sanPham);
    }

    ostringstream ma;
    ma << "DH" << setw(4) << setfill('0') << (cacDon.size() + 1);
    string maDonHang = ma.str();
    cacDon.push_back({maDonHang, don});

    int viTri = 0;
    for (const DongDatHangTuGio& dong : don.chiTiet) {
        SanPhamChayThu* sanPham = cacSanPham[viTri++];
        sanPham->thongTin.tonKho -= dong.soLuong;
    }
    return maDonHang;
}

void hienThiDonCuaKhach(const vector<DonHangChayThu>& cacDon, const string& maKhachHang) {
    cout << "\n===== ĐƠN HÀNG CỦA " << maKhachHang << " =====\n";
    bool coDon = false;
    for (const DonHangChayThu& don : cacDon) {
        if (don.duLieu.maKhachHang != maKhachHang) continue;
        coDon = true;
        cout << "Mã đơn hàng: " << don.maDonHang << " | Tổng tiền: "
             << fixed << setprecision(0) << don.duLieu.tongTien << " đồng\n";
    }
    if (!coDon) cout << "Tài khoản chưa có đơn hàng.\n";
}

void chonVaThemSanPham(GioHang& gio, const QuyenGioHang& quyen,
                      const vector<SanPhamChayThu>& danhMuc) {
    string ma;
    int soLuong;
    if (chonSanPham(danhMuc, ma) && docSo("Nhập số lượng: ", soLuong)) {
        gio.themSanPham(quyen, ma, soLuong);
        cout << "Đã thêm sản phẩm vào giỏ.\n";
    }
}

bool hienThiKetQuaDatHang(const string& maDonHang) {
    if (maDonHang.empty()) {
        cout << "Đơn chạy thử bị từ chối.\n";
        return false;
    }
    cout << "Mã đơn hàng: " << maDonHang << '\n';
    return true;
}

void taoDonHangMoi(const QuyenGioHang& quyen, const vector<SanPhamChayThu>& danhMuc,
                   const TraCuuSanPhamGioHang& traCuu, const TaoDonTuGioHangCoMa& taoDon) {
    GioHangCaNhan gioMoi("GH-MOI", quyen.maKhachHang, traCuu);
    while (cin) {
        cout << "\n===== TẠO ĐƠN MỚI CHO " << quyen.maKhachHang << " =====\n"
             << "1. Thêm sản phẩm vào đơn mới\n"
             << "2. Xem giỏ của đơn mới\n"
             << "3. Xác nhận tạo đơn\n"
             << "0. Hủy và quay lại\n";
        int chon;
        if (!docSo("Chọn thao tác: ", chon)) continue;
        try {
            switch (chon) {
            case 0:
                return;
            case 1:
                chonVaThemSanPham(gioMoi, quyen, danhMuc);
                break;
            case 2:
                gioMoi.hienThiGioHang(quyen);
                break;
            case 3:
                if (hienThiKetQuaDatHang(gioMoi.datHangLayMa(quyen, taoDon))) return;
                break;
            default:
                cout << "Lựa chọn không hợp lệ.\n";
            }
        } catch (const exception& loi) {
            cout << "Lỗi: " << loi.what() << '\n';
        }
    }
}

void chayMenu(const QuyenGioHang& quyen, vector<SanPhamChayThu>& danhMuc) {
    // Bản chạy riêng dùng chính kiểu dữ liệu của Module 3 với danh mục mẫu.
    const TraCuuSanPhamGioHang traCuu = [&danhMuc](const string& ma, ThongTinSanPhamGioHang& ketQua) {
        const SanPhamChayThu* sanPham = timSanPhamChayThu(danhMuc, ma);
        if (sanPham == nullptr) return false;
        ketQua = sanPham->thongTin;
        return true;
    };
    vector<DonHangChayThu> cacDon;
    const TaoDonTuGioHangCoMa taoDonMau = [&danhMuc, &cacDon](const DuLieuDatHangTuGio& don) {
        return nhanDonChayThu(danhMuc, cacDon, don);
    };

    GioHangCaNhan gio("GH01", quyen.maKhachHang, traCuu);
    while (cin) {
        cout << "\n===== GIỎ HÀNG =====\n"
             << "1. Chọn sản phẩm để thêm vào giỏ\n"
             << "2. Hiển thị giỏ hàng\n"
             << "3. Cập nhật số lượng\n"
             << "4. Xóa sản phẩm khỏi giỏ\n"
             << "5. Xem lịch sử giỏ hàng\n"
             << "6. Đặt hàng thử\n"
             << "7. Mua ngay thử\n"
             << "8. Tạo thêm đơn hàng mới\n"
             << "9. Xem mã đơn hàng của tôi\n"
             << "0. Thoát\n";
        int chon;
        if (!docSo("Chọn thao tác: ", chon)) continue;
        if (chon == 0) return;

        string ma;
        int soLuong;
        try {
            switch (chon) {
            case 1:
                chonVaThemSanPham(gio, quyen, danhMuc);
                break;
            case 2:
                gio.hienThiGioHang(quyen);
                break;
            case 3:
                cout << "Nhập mã sản phẩm cần cập nhật: ";
                if (getline(cin, ma) && docSo("Nhập số lượng mới: ", soLuong)) {
                    gio.capNhatSoLuong(quyen, ma, soLuong);
                    cout << "Đã cập nhật số lượng.\n";
                }
                break;
            case 4:
                cout << "Nhập mã sản phẩm cần xóa: ";
                if (getline(cin, ma)) {
                    gio.xoaSanPham(quyen, ma);
                    cout << "Đã xóa sản phẩm khỏi giỏ.\n";
                }
                break;
            case 5:
                gio.hienThiLichSu(quyen);
                break;
            case 6:
                hienThiKetQuaDatHang(gio.datHangLayMa(quyen, taoDonMau));
                break;
            case 7:
                if (chonSanPham(danhMuc, ma) && docSo("Nhập số lượng: ", soLuong)) {
                    GioHangMuaNgay gioMuaNgay("MN01", quyen.maKhachHang, traCuu);
                    gioMuaNgay.themSanPham(quyen, ma, soLuong);
                    hienThiKetQuaDatHang(gioMuaNgay.xacNhanMuaNgayLayMa(quyen, taoDonMau));
                }
                break;
            case 8:
                taoDonHangMoi(quyen, danhMuc, traCuu, taoDonMau);
                break;
            case 9:
                hienThiDonCuaKhach(cacDon, quyen.maKhachHang);
                break;
            default:
                cout << "Lựa chọn không hợp lệ.\n";
            }
        } catch (const exception& loi) {
            cout << "Lỗi: " << loi.what() << '\n';
        }
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    const QuyenGioHang quyen = {"KH01", true};
    vector<SanPhamChayThu> danhMuc = {
        {"DT01", 1, {"Tai nghe", 350000, 8, 0}},
        {"DT02", 1, {"Bàn phím", 480000, 4, 0}},
        {"TT01", 2, {"Áo thun", 150000, 12, 0}},
        {"TT02", 2, {"Áo khoác", 420000, 6, 0}},
        {"DT03", 1, {"Tai nghe phiên bản giới hạn", 650000, 10, 2}},
        {"TT03", 2, {"Áo khoác phiên bản giới hạn", 580000, 8, 1}}
    };

    cout << "Chạy thử Module 3 với khách hàng mẫu " << quyen.maKhachHang << ".\n";
    chayMenu(quyen, danhMuc);
    cout << "Đã thoát chương trình.\n";
    return 0;
}
