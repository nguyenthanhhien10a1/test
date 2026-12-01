#include "GioHang.h"
#include "ChiTietGioHangGioiHan.h"
#include "ChiTietGioHangThuong.h"

#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <utility>

using namespace std;

namespace {
bool thongTinHopLe(const ThongTinSanPhamGioHang& sanPham, int soLuong) {
    return !sanPham.tenSanPham.empty() && isfinite(sanPham.donGia) &&
           sanPham.donGia >= 0 && soLuong > 0 && soLuong <= sanPham.tonKho &&
           sanPham.gioiHanMoiDon >= 0 &&
           (sanPham.gioiHanMoiDon == 0 || soLuong <= sanPham.gioiHanMoiDon);
}
}

GioHang::GioHang(const string& maGio, const string& maKhach,
                 TraCuuSanPhamGioHang traCuu)
    : maGioHang(maGio), maKhachHang(maKhach), traCuuSanPham(move(traCuu)) {
    if (maGio.empty() || maKhach.empty() || !traCuuSanPham) {
        throw invalid_argument("Giỏ hàng cần mã giỏ, mã khách hàng và nguồn dữ liệu sản phẩm.");
    }
}

GioHang::~GioHang() = default;

const string& GioHang::getMaKhachHang() const {
    return maKhachHang;
}

bool GioHang::laChuSoHuu(const QuyenGioHang& quyen) const {
    return quyen.duocSuDungGioHang && quyen.maKhachHang == maKhachHang;
}

void GioHang::kiemTraTruyCap(const QuyenGioHang& quyen) const {
    if (!laChuSoHuu(quyen)) {
        throw logic_error("Bạn không có quyền truy cập giỏ hàng.");
    }
}

string GioHang::dinhDangThoiGian(time_t thoiDiem) {
    const tm* gioDiaPhuong = localtime(&thoiDiem);
    if (gioDiaPhuong == nullptr) {
        return "";
    }
    char ketQua[20];
    if (strftime(ketQua, sizeof(ketQua), "%Y-%m-%d %H:%M:%S", gioDiaPhuong) == 0) {
        return "";
    }
    return ketQua;
}

std::size_t GioHang::soDongSanPham() const {
    return danhSachSanPham.size();
}

void GioHang::sauKhiChinhSua() noexcept {}

void GioHang::kiemTraTruocDatHang(const QuyenGioHang&) const {}

void GioHang::sauKhiDatHang() noexcept {
    danhSachSanPham.clear();
    sauKhiChinhSua();
}

vector<unique_ptr<ChiTietGioHang>>::iterator GioHang::timSanPham(const string& ma) {
    for (auto it = danhSachSanPham.begin(); it != danhSachSanPham.end(); ++it) {
        if ((*it)->getMaSanPham() == ma) {
            return it;
        }
    }
    return danhSachSanPham.end();
}

unique_ptr<ChiTietGioHang> GioHang::taoChiTiet(const string& ma, int soLuong,
                                              const ChiTietGioHang* chiTietCu) const {
    ThongTinSanPhamGioHang sanPham{};
    if (ma.empty() || !traCuuSanPham(ma, sanPham)) {
        throw invalid_argument("Không tìm thấy sản phẩm trong danh mục.");
    }
    if (!thongTinHopLe(sanPham, soLuong)) {
        throw invalid_argument("Thông tin sản phẩm hoặc số lượng không hợp lệ. Hãy kiểm tra tồn kho và giới hạn mua.");
    }

    // Giu ten va gia da hien thi tu luc san pham duoc them vao gio.
    const string& ten = chiTietCu ? chiTietCu->getTenSanPham() : sanPham.tenSanPham;
    double gia = chiTietCu ? chiTietCu->getDonGia() : sanPham.donGia;
    if (sanPham.gioiHanMoiDon > 0) {
        return unique_ptr<ChiTietGioHang>(
            new ChiTietGioHangGioiHan(ma, ten, soLuong, gia, sanPham.gioiHanMoiDon));
    }
    return unique_ptr<ChiTietGioHang>(
        new ChiTietGioHangThuong(ma, ten, soLuong, gia, sanPham.tonKho));
}

void GioHang::themSanPham(const QuyenGioHang& quyen, const string& ma, int soLuong) {
    kiemTraTruyCap(quyen);
    kiemTraChinhSua();
    if (soLuong <= 0) {
        throw invalid_argument("Số lượng thêm phải lớn hơn 0.");
    }

    auto it = timSanPham(ma);
    if (it == danhSachSanPham.end()) {
        danhSachSanPham.push_back(taoChiTiet(ma, soLuong, nullptr));
    } else {
        int soLuongCu = (*it)->getSoLuong();
        if (soLuong > numeric_limits<int>::max() - soLuongCu) {
            throw invalid_argument("Số lượng vượt phạm vi cho phép.");
        }
        *it = taoChiTiet(ma, soLuongCu + soLuong, it->get());
    }
    sauKhiChinhSua();
}

void GioHang::xoaSanPham(const QuyenGioHang& quyen, const string& ma) {
    kiemTraTruyCap(quyen);
    kiemTraChinhSua();
    auto it = timSanPham(ma);
    if (it == danhSachSanPham.end()) {
        throw invalid_argument("Không tìm thấy sản phẩm trong giỏ.");
    }
    danhSachSanPham.erase(it);
    sauKhiChinhSua();
}

void GioHang::capNhatSoLuong(const QuyenGioHang& quyen, const string& ma, int soLuong) {
    kiemTraTruyCap(quyen);
    kiemTraChinhSua();
    auto it = timSanPham(ma);
    if (it == danhSachSanPham.end()) {
        throw invalid_argument("Không tìm thấy sản phẩm trong giỏ.");
    }
    *it = taoChiTiet(ma, soLuong, it->get());
    sauKhiChinhSua();
}

double GioHang::tinhTongTien(const QuyenGioHang& quyen) const {
    kiemTraTruyCap(quyen);
    double tong = 0;
    for (const auto& sanPham : danhSachSanPham) {
        tong += sanPham->tinhThanhTien();
    }
    if (!isfinite(tong)) {
        throw overflow_error("Tổng tiền vượt phạm vi cho phép.");
    }
    return tong;
}

void GioHang::hienThiGioHang(const QuyenGioHang& quyen) const {
    kiemTraTruyCap(quyen);
    ostringstream noiDung;
    noiDung << "\nGiỏ " << maGioHang << " | Khách hàng " << maKhachHang << '\n';
    if (danhSachSanPham.empty()) {
        noiDung << "Giỏ hàng đang trống.\n";
    }
    noiDung << fixed << setprecision(2);
    for (const auto& sanPham : danhSachSanPham) {
        noiDung << sanPham->getMaSanPham() << " | " << sanPham->getTenSanPham()
                << " | " << sanPham->getSoLuong() << " x " << sanPham->getDonGia()
                << " = " << sanPham->tinhThanhTien() << " đồng\n";
    }
    noiDung << "Tổng tiền: " << tinhTongTien(quyen) << " đồng\n";
    cout << noiDung.str() << flush;
}

bool GioHang::kiemTraGioHang(const QuyenGioHang& quyen) const {
    kiemTraTruyCap(quyen);
    if (danhSachSanPham.empty()) {
        return false;
    }
    for (const auto& chiTiet : danhSachSanPham) {
        ThongTinSanPhamGioHang sanPham{};
        if (!traCuuSanPham(chiTiet->getMaSanPham(), sanPham) ||
            !thongTinHopLe(sanPham, chiTiet->getSoLuong())) {
            return false;
        }
    }
    return true;
}

void GioHang::xoaToanBoGioHang(const QuyenGioHang& quyen) {
    kiemTraTruyCap(quyen);
    kiemTraChinhSua();
    danhSachSanPham.clear();
    sauKhiChinhSua();
}

bool GioHang::datHang(const QuyenGioHang& quyen, const TaoDonTuGioHang& taoDon) {
    kiemTraTruyCap(quyen);
    kiemTraChinhSua();
    kiemTraTruocDatHang(quyen);
    if (!taoDon) {
        throw invalid_argument("Chưa kết nối hàm tạo đơn hàng.");
    }
    if (!kiemTraGioHang(quyen)) {
        throw logic_error("Giỏ trống hoặc sản phẩm không còn đủ điều kiện đặt hàng.");
    }

    DuLieuDatHangTuGio duLieu{maGioHang, maKhachHang, {}, tinhTongTien(quyen)};
    duLieu.chiTiet.reserve(danhSachSanPham.size());
    for (const auto& sanPham : danhSachSanPham) {
        duLieu.chiTiet.push_back({sanPham->getMaSanPham(), sanPham->getTenSanPham(),
                                 sanPham->getSoLuong(), sanPham->getDonGia()});
    }

    hienThiGioHang(quyen);
    if (!taoDon(duLieu)) {
        return false;
    }
    sauKhiDatHang();
    return true;
}
