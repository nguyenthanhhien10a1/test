#include "GioHang.h"

#include "ChiTietGioHangGioiHan.h"
#include "ChiTietGioHangThuong.h"

#include <climits>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <utility>

using namespace std;

// Constructor dùng danh sách khởi tạo. move chuyển hàm tra cứu vào thuộc tính của giỏ.
GioHang::GioHang(const string& maGio, const string& maKhach, TraCuuSanPhamGioHang traCuu)
    : maGioHang(maGio), maKhachHang(maKhach), traCuuSanPham(move(traCuu)) {
    if (maGio.empty() || maKhach.empty() || !traCuuSanPham) {
        throw invalid_argument("Giỏ hàng cần mã giỏ, mã khách hàng và nguồn dữ liệu sản phẩm.");
    }
}

const string& GioHang::getMaKhachHang() const { return maKhachHang; }

bool GioHang::laChuSoHuu(const QuyenGioHang& quyen) const {
    return baoMat.kiemTraChuSoHuu(maKhachHang, quyen);
}

bool GioHang::coQuyenTruyCap(const QuyenGioHang& quyen) const {
    return baoMat.kiemTraQuyenThaoTac(maKhachHang, quyen);
}

bool GioHang::dangGuiDon() const {
    return dongBo.getTrangThaiDongBo() == TrangThaiDongBo::DangGui;
}

// Ghi nhận thao tác bị từ chối trước khi dùng throw để báo lỗi quyền hoặc trạng thái.
void GioHang::tuChoiThaoTac(const char* lyDo) const {
    baoMat.ghiNhanTruyCapBiTuChoi();
    throw logic_error(lyDo);
}

void GioHang::kiemTraTruyCap(const QuyenGioHang& quyen) const {
    if (!coQuyenTruyCap(quyen) && !quyen.duocQuanLyGioHang) {
        tuChoiThaoTac("Bạn không có quyền truy cập giỏ hàng.");
    }
}

void GioHang::kiemTraTrangThaiChinhSua() const {
    if (dangGuiDon()) tuChoiThaoTac("Giỏ hàng đang được chuyển sang mô-đun 4.");
    const char* lyDo = lyDoKhongTheChinhSua();
    if (lyDo) tuChoiThaoTac(lyDo);
}

void GioHang::kiemTraThaoTac(const QuyenGioHang& quyen) const {
    if (!coQuyenTruyCap(quyen)) {
        tuChoiThaoTac("Chỉ chủ giỏ đã đăng nhập mới được sửa sản phẩm hoặc đặt hàng.");
    }
    kiemTraTrangThaiChinhSua();
}

// Định dạng thời điểm của thư viện <ctime> khi hiển thị.
string GioHang::dinhDangThoiGian(time_t thoiDiem) {
    if (thoiDiem == 0) return "Chưa kiểm tra";
    const tm* gioDiaPhuong = localtime(&thoiDiem);
    char ketQua[20];
    if (gioDiaPhuong && strftime(ketQua, sizeof(ketQua), "%Y-%m-%d %H:%M:%S", gioDiaPhuong)) {
        return ketQua;
    }
    return "Không xác định";
}

int GioHang::soDongSanPham() const {
    if (danhSachSanPham.size() > INT_MAX) return INT_MAX;
    return static_cast<int>(danhSachSanPham.size());
}

void GioHang::sauKhiDatHang() {
    danhSachSanPham.clear();
    sauKhiChinhSua();
}

DanhSachChiTietGioHang::iterator GioHang::timSanPham(const string& ma) {
    for (auto it = danhSachSanPham.begin(); it != danhSachSanPham.end(); ++it) {
        if ((*it)->getMaSanPham() == ma) return it;
    }
    return danhSachSanPham.end();
}

// [OOP - ĐA HÌNH] Con trỏ kiểu ChiTietGioHang có thể giữ chi tiết thường hoặc giới hạn.
unique_ptr<ChiTietGioHang> GioHang::taoChiTiet(const string& ma, int soLuong,
                                               const ChiTietGioHang* chiTietCu) const {
    ThongTinSanPhamGioHang sanPham{};
    if (ma.empty() || !traCuuSanPham(ma, sanPham)) {
        throw invalid_argument("Không tìm thấy sản phẩm trong danh mục.");
    }
    if (!KiemTraGioHang::kiemTraSoLuongHienTai(sanPham, soLuong)) {
        if (sanPham.gioiHanMoiDon > 0 && soLuong > sanPham.gioiHanMoiDon) {
            throw invalid_argument("Mỗi đơn chỉ được mua tối đa " + to_string(sanPham.gioiHanMoiDon)
                                   + " sản phẩm có mã " + ma + ".");
        }
        throw invalid_argument("Số lượng hoặc thông tin sản phẩm không hợp lệ. Hãy kiểm tra tồn kho và giới hạn mua.");
    }

    const string& ten = chiTietCu ? chiTietCu->getTenSanPham() : sanPham.tenSanPham;
    const double gia = chiTietCu ? chiTietCu->getDonGia() : sanPham.donGia;
    if (sanPham.gioiHanMoiDon > 0) {
        return unique_ptr<ChiTietGioHang>(
            new ChiTietGioHangGioiHan(ma, ten, soLuong, gia, sanPham.tonKho, sanPham.gioiHanMoiDon));
    }
    return unique_ptr<ChiTietGioHang>(new ChiTietGioHangThuong(ma, ten, soLuong, gia, sanPham.tonKho));
}

void GioHang::themSanPham(const QuyenGioHang& quyen, const string& ma, int soLuong) {
    kiemTraThaoTac(quyen);
    if (soLuong <= 0) throw invalid_argument("Số lượng thêm phải lớn hơn 0.");

    const auto it = timSanPham(ma);
    if (it == danhSachSanPham.end()) {
        danhSachSanPham.push_back(taoChiTiet(ma, soLuong, nullptr));
        try {
            lichSu.ghiNhanThem(ma, soLuong);
        // Nếu ghi lịch sử thất bại, bỏ mục vừa thêm rồi báo lại lỗi.
        } catch (...) {
            danhSachSanPham.pop_back();
            throw;
        }
    } else {
        const int soLuongCu = (*it)->getSoLuong();
        if (soLuong > numeric_limits<int>::max() - soLuongCu) {
            throw invalid_argument("Số lượng vượt phạm vi cho phép.");
        }
        auto chiTietMoi = taoChiTiet(ma, soLuongCu + soLuong, it->get());
        lichSu.ghiNhanThem(ma, soLuong);
        *it = move(chiTietMoi);
    }
    sauKhiChinhSua();
}

void GioHang::xoaSanPham(const QuyenGioHang& quyen, const string& ma) {
    kiemTraThaoTac(quyen);
    const auto it = timSanPham(ma);
    if (it == danhSachSanPham.end()) throw invalid_argument("Không tìm thấy sản phẩm trong giỏ.");
    lichSu.ghiNhanXoa(ma);
    danhSachSanPham.erase(it);
    sauKhiChinhSua();
}

void GioHang::capNhatSoLuong(const QuyenGioHang& quyen, const string& ma, int soLuong) {
    kiemTraThaoTac(quyen);
    const auto it = timSanPham(ma);
    if (it == danhSachSanPham.end()) throw invalid_argument("Không tìm thấy sản phẩm trong giỏ.");
    auto chiTietMoi = taoChiTiet(ma, soLuong, it->get());
    lichSu.ghiNhanCapNhat(ma, (*it)->getSoLuong(), soLuong);
    *it = move(chiTietMoi);
    sauKhiChinhSua();
}

double GioHang::congTien() const {
    double tong = 0;
    for (const auto& sp : danhSachSanPham) tong += sp->tinhThanhTien();
    return tong;
}

double GioHang::tinhTongTien(const QuyenGioHang& quyen) const {
    kiemTraTruyCap(quyen);
    const double tong = congTien();
    if (!kiemTra.kiemTraTongTien(tong)) throw overflow_error("Tổng tiền vượt phạm vi cho phép.");
    return tong;
}

void GioHang::hienThiGioHang(const QuyenGioHang& quyen) const {
    hienThiGioHang(quyen, cout);
}

void GioHang::hienThiGioHang(const QuyenGioHang& quyen, ostream& dauRa) const {
    const double tong = tinhTongTien(quyen);
    ostringstream noiDung;
    noiDung << "\nGiỏ " << maGioHang << " | Khách hàng " << maKhachHang << '\n';
    if (kiemTra.kiemTraGioRong(danhSachSanPham)) noiDung << "Giỏ hàng đang trống.\n";
    noiDung << fixed << setprecision(2);
    for (const auto& sp : danhSachSanPham) {
        noiDung << sp->getMaSanPham() << " | " << sp->getTenSanPham()
                << " | " << sp->getSoLuong() << " x " << sp->getDonGia()
                << " = " << sp->tinhThanhTien() << " đồng\n";
    }
    noiDung << "Tổng tiền: " << tong << " đồng\n";
    dauRa << noiDung.str() << flush;
}

bool GioHang::kiemTraGioHang(const QuyenGioHang& quyen) const {
    kiemTraTruyCap(quyen);
    return kiemTra.kiemTraTruocDatHang(danhSachSanPham, traCuuSanPham, congTien());
}

void GioHang::xoaToanBoGioHang(const QuyenGioHang& quyen) {
    kiemTraThaoTac(quyen);
    if (kiemTra.kiemTraGioRong(danhSachSanPham)) return;
    lichSu.ghiNhanXoa("toàn bộ sản phẩm");
    danhSachSanPham.clear();
    sauKhiChinhSua();
}

// Kiểm tra, tạo bản sao chuyển đơn và cập nhật giỏ sau khi bên nhận xác nhận.
// [OOP - ĐA HÌNH] sauKhiDatHang() chọn cách xử lý theo kiểu giỏ thực tế.
bool GioHang::datHang(const QuyenGioHang& quyen, const TaoDonTuGioHang& taoDon) {
    kiemTraThaoTac(quyen);
    kiemTraLoaiGioTruocDatHang(quyen);
    const double tong = congTien();
    if (!kiemTra.kiemTraTruocDatHang(danhSachSanPham, traCuuSanPham, tong)) {
        throw logic_error("Giỏ trống hoặc sản phẩm không còn đủ điều kiện đặt hàng.");
    }

    const auto duLieu = dongBo.taoDuLieuDatHang(maGioHang, maKhachHang, danhSachSanPham, tong);
    hienThiGioHang(quyen);
    dongBo.guiSangModule4(duLieu, taoDon);
    if (!dongBo.kiemTraKetQua()) return false;
    sauKhiDatHang();
    return true;
}

string GioHang::datHangLayMa(const QuyenGioHang& quyen, const TaoDonTuGioHangCoMa& taoDon) {
    string maDonHang;
    TaoDonTuGioHang guiDon;
    if (taoDon) {
        guiDon = [&taoDon, &maDonHang](const DuLieuDatHangTuGio& duLieu) {
            maDonHang = taoDon(duLieu);
            return !maDonHang.empty();
        };
    }

    // Dùng chung quy trình kiểm tra giỏ, gửi đơn và cập nhật trạng thái sau khi nhận mã.
    datHang(quyen, guiDon);
    return maDonHang;
}

void GioHang::hienThiLichSu(const QuyenGioHang& quyen) const {
    kiemTraTruyCap(quyen);
    lichSu.hienThiLichSu();
}

int GioHang::getSoLanTruyCapBiTuChoi(const QuyenGioHang& quyen) const {
    kiemTraTruyCap(quyen);
    return baoMat.getSoLanTruyCapBiTuChoi();
}

string GioHang::getLanKiemTraCuoi(const QuyenGioHang& quyen) const {
    kiemTraTruyCap(quyen);
    return dinhDangThoiGian(kiemTra.getLanKiemTraCuoi());
}

TrangThaiDongBo GioHang::getTrangThaiDongBo(const QuyenGioHang& quyen) const {
    kiemTraTruyCap(quyen);
    return dongBo.getTrangThaiDongBo();
}
