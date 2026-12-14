#include "MenuSanPham.h"
#include "NhapLieu.h"
#include <cmath>
#include <iomanip>
#include <limits>

using namespace std;

namespace ghepnhom {

MenuSanPham::MenuSanPham(QuanLyPhanQuyen& quyen, KhoHang& kho) : phanQuyen(quyen), kho(kho){
    this->tenDanhMuc = {{"DT", "Điện tử"}, {"TT", "Thời trang"}};
    for (const auto& muc : this->tenDanhMuc){
        this->danhMuc.them(DanhMuc(muc.first, muc.second, ""));
    }
    // Dữ liệu chạy thử của người 3. Kho này dùng chung cho cả giỏ hàng và đặt hàng.
    kho.them(make_unique<SanPhamDienTu>("DT01", "Tai nghe", 350000, 8, 0, "Chưa cập nhật"));
    kho.them(make_unique<SanPhamDienTu>("DT02", "Bàn phím", 480000, 4, 0, "Chưa cập nhật"));
    kho.them(make_unique<SanPhamThoiTrang>("TT01", "Áo thun", 150000, 12, "", ""));
    kho.them(make_unique<SanPhamThoiTrang>("TT02", "Áo khoác", 420000, 6, "", ""));
    kho.them(make_unique<SanPhamDienTu>("DT03", "Tai nghe phiên bản giới hạn", 650000, 10, 0, "Chưa cập nhật"));
    kho.them(make_unique<SanPhamThoiTrang>("TT03", "Áo khoác phiên bản giới hạn", 580000, 8, "", ""));
    for (auto sp : kho.layDanhSach()) this->nhom[sp->getMaSP()] = sp->getMaSP().substr(0, 2);
    this->gioiHan = {{"DT03", 2}, {"TT03", 1}};
}

bool MenuSanPham::dangBan(const string& ma) const{
    return !this->ngungBan.count(ma);
}

int MenuSanPham::gioiHanMoiDon(const string& ma) const{
    auto it = this->gioiHan.find(ma);
    return it == this->gioiHan.end() ? 0 : it->second;
}

double MenuSanPham::giaBan(const SanPham& sp) const{
    auto it = this->khuyenMai.find(sp.getMaSP());
    if (it == this->khuyenMai.end()) return sp.getDonGia();
    return round(sp.getDonGia() * (100 - it->second.getPhanTramGiam()) / 100);
}

void MenuSanPham::hienThi(const SanPham& sp) const{
    string ma = sp.getMaSP();
    sp.hienThiChiTiet();
    if (!this->dangBan(ma)) cout << "Đã ngừng bán.\n";
    cout << "Danh mục: " << this->tenDanhMuc.at(this->nhom.at(ma)) << '\n';
    if (this->gioiHanMoiDon(ma)) cout << "Tối đa " << this->gioiHanMoiDon(ma) << " mỗi đơn.\n";
    auto km = this->khuyenMai.find(ma);
    if (km != this->khuyenMai.end()){
        cout << "Giá gốc: " << sp.getDonGia() << " đồng | Giảm " << defaultfloat << setprecision(6)
             << km->second.getPhanTramGiam() << "% | Giá sau giảm: " << fixed << setprecision(0)
             << this->giaBan(sp) << " đồng\n";
    }
}

void MenuSanPham::xemDanhSach() const{
    bool xemKho = this->phanQuyen.coQuyen(VaiTro::Kho);
    bool coSP = false;
    for (const SanPham* sp : this->kho.layDanhSach()){
        if (!xemKho && !this->dangBan(sp->getMaSP())) continue;
        this->hienThi(*sp);
        coSP = true;
    }
    if (!coSP) cout << "Chưa có sản phẩm.\n";
}

void MenuSanPham::timKiem() const{
    bool nhanVien = this->phanQuyen.coQuyen(VaiTro::SanPham);
    if (!nhanVien && !this->phanQuyen.coQuyen(VaiTro::KhachHang)) return;
    cout << "1. Theo mã\n2. Theo tên\n";
    if (nhanVien) cout << "3. Theo danh mục\n";
    int chon = docSo("Tìm theo (0 để quay lại): ");
    if (chon == 0) return;
    if (chon < 1 || chon > (nhanVien ? 3 : 2)) throw invalid_argument("Lựa chọn không hợp lệ.");
    if (chon == 3) this->danhMuc.hienThi();
    string tim = docDong("Nhập từ khóa hoặc mã cần tìm: ");
    if (tim.empty()) throw invalid_argument("Vui lòng nhập từ khóa.");
    vector<SanPham*> ds;
    for (auto* sp : this->kho.layDanhSach()){
        if (!this->dangBan(sp->getMaSP())) continue;
        if (chon == 1 && sp->getMaSP() != tim) continue;
        if (chon == 3 && this->nhom.at(sp->getMaSP()) != tim) continue;
        ds.push_back(sp);
    }
    if (chon == 2){
        TimKiemSanPham timKiem;
        timKiem.timTheoTen(ds, tim);
        // Hàm tìm của người 2 chỉ in giá gốc. Bổ sung giá đang bán khi có khuyến mãi.
        for (const auto* sp : ds){
            if (this->khuyenMai.count(sp->getMaSP()) && sp->getTenSP().find(tim) != string::npos){
                cout << sp->getMaSP() << " | Giá sau giảm: " << this->giaBan(*sp) << " đồng\n";
            }
        }
    } else if (ds.empty()){
        this->thongBao.loi("Không tìm thấy sản phẩm.");
    } else {
        for (const auto* sp : ds) this->hienThi(*sp);
    }
}

SanPham& MenuSanPham::chonSanPham(){
    SanPham* sp = this->kho.timTheoMa(docDong("Mã sản phẩm: "));
    if (!sp || (!this->dangBan(sp->getMaSP()) && !this->phanQuyen.coQuyen(VaiTro::Kho))){
        throw invalid_argument("Không tìm thấy sản phẩm.");
    }
    return *sp;
}

void MenuSanPham::ghiNhan(const string& noiDung){
    this->lichSu.ghiNhan(noiDung);
    this->coLichSu = true;
    this->thongBao.thanhCong(noiDung);
}

void MenuSanPham::them(){
    int loai = docSo("1. Điện tử\n2. Thời trang\nChọn loại: ");
    if (loai != 1 && loai != 2) throw invalid_argument("Loại sản phẩm không hợp lệ.");
    string ma = docDong("Mã sản phẩm: ");
    if (!this->kiemTra.kiemTraMa(ma)) throw invalid_argument("Thiếu mã sản phẩm.");
    if (this->kho.timTheoMa(ma)) throw invalid_argument("Mã sản phẩm đã tồn tại.");
    string ten = docDong("Tên sản phẩm: ");
    int gia = docSo("Đơn giá (đồng): ");
    int sl = docSo("Tồn kho: ");
    if (!this->kiemTra.kiemTraTen(ten) || !this->kiemTra.kiemTraGia(gia)
        || !this->kiemTra.kiemTraSoLuong(sl)) throw invalid_argument("Thông tin sản phẩm không hợp lệ.");
    unique_ptr<SanPham> sp;
    if (loai == 1){
        int thang = docSo("Số tháng bảo hành: ");
        string cs = docDong("Công suất: ");
        sp = make_unique<SanPhamDienTu>(ma, ten, gia, sl, thang, cs);
    } else {
        string size = docDong("Kích thước: ");
        string chatLieu = docDong("Chất liệu: ");
        sp = make_unique<SanPhamThoiTrang>(ma, ten, gia, sl, size, chatLieu);
    }
    if (this->kho.them(move(sp))){
        this->nhom[ma] = loai == 1 ? "DT" : "TT";
        this->ghiNhan("Đã thêm sản phẩm " + ma);
    }
}

void MenuSanPham::sua(){
    auto& sp = this->chonSanPham();
    string ten = docDong("Tên mới: ");
    int gia = docSo("Đơn giá mới (đồng): ");
    int sl = docSo("Tồn kho mới: ");
    if (!this->kiemTra.kiemTraTen(ten) || !this->kiemTra.kiemTraGia(gia)
        || !this->kiemTra.kiemTraSoLuong(sl)) throw invalid_argument("Dữ liệu cập nhật không hợp lệ.");
    sp.setTenSP(ten);
    sp.setDonGia(gia);
    sp.setSoLuongTon(sl);
    this->ghiNhan("Đã cập nhật sản phẩm " + sp.getMaSP());
}

void MenuSanPham::quanLyDanhMuc(){
    this->danhMuc.hienThi();
    int chon = docSo("1. Thêm danh mục\n2. Gán danh mục cho sản phẩm\n0. Quay lại\nChọn: ");
    if (!chon) return;
    string ma = docDong("Mã danh mục: ");
    if (chon == 1){
        string ten = docDong("Tên danh mục: ");
        string moTa = docDong("Mô tả: ");
        if (ma.empty() || ten.empty() || !this->danhMuc.them(DanhMuc(ma, ten, moTa))){
            throw invalid_argument("Thiếu thông tin hoặc trùng mã danh mục.");
        }
        this->tenDanhMuc[ma] = ten;
        this->ghiNhan("Đã thêm danh mục " + ma);
    } else if (chon == 2){
        if (!this->tenDanhMuc.count(ma)) throw invalid_argument("Danh mục không tồn tại.");
        string maSP = this->chonSanPham().getMaSP();
        this->nhom[maSP] = ma;
        this->ghiNhan("Đã gán danh mục " + ma + " cho " + maSP);
    } else throw invalid_argument("Lựa chọn không hợp lệ.");
}

void MenuSanPham::giamGia(){
    const auto& sp = this->chonSanPham();
    string ten = docDong("Tên chương trình: ");
    double giam = docSoThuc("Phần trăm giảm: ");
    string ma = sp.getMaSP();
    this->khuyenMai.insert_or_assign(ma, KhuyenMai("KM-" + ma, ten, giam));
    this->hienThi(sp);
}

void MenuSanPham::baoCao() const{
    auto ds = this->kho.layDanhSach();
    long long tong = 0;
    for (const auto* sp : ds) tong += sp->getSoLuongTon();
    if (tong > numeric_limits<int>::max()) throw overflow_error("Tồn kho vượt giới hạn báo cáo.");
    BaoCaoSanPham baoCao(ds);
    const IBaoCao& bc = baoCao;
    bc.lapBaoCao();
}

void MenuSanPham::menuSanPham(const function<bool(const string&)>& dangGiuHang){
    if (!this->phanQuyen.coQuyen(VaiTro::SanPham)) return;
    this->xemDanhSach();
    while (cin && this->phanQuyen.coQuyen(VaiTro::SanPham)){
        cout << "\n===== QUẢN LÝ SẢN PHẨM =====\n1. Danh sách sản phẩm\n2. Thêm sản phẩm\n"
             << "3. Sửa sản phẩm\n4. Xóa sản phẩm\n5. Tìm kiếm\n6. Quản lý danh mục\n"
             << "7. Khuyến mãi\n8. Lịch sử hoạt động\n9. Báo cáo tồn kho\n10. Thông tin tài khoản\n0. Đăng xuất\n";
        try {
            switch (docSo("Chọn: ")){
            case 1: this->xemDanhSach(); break;
            case 2: this->them(); break;
            case 3: this->sua(); break;
            case 4: {
                string ma = this->chonSanPham().getMaSP();
                // Đơn đã tạo giữ nguyên chi tiết. Kho vẫn cần mã này nếu khách hủy.
                if (dangGiuHang(ma)){
                    this->ngungBan.insert(ma);
                    this->ghiNhan("Đã ẩn sản phẩm " + ma + " khỏi danh mục. Kho vẫn nhận hàng hoàn.");
                } else if (this->kho.xoa(ma)){
                    this->nhom.erase(ma);
                    this->gioiHan.erase(ma);
                    this->khuyenMai.erase(ma);
                    this->ghiNhan("Đã xóa sản phẩm " + ma);
                }
                break;
            }
            case 5: this->timKiem(); break;
            case 6: this->quanLyDanhMuc(); break;
            case 7: this->giamGia(); break;
            case 8:
                if (this->coLichSu) this->lichSu.hienThi();
                else cout << "Chưa có lịch sử sản phẩm.\n";
                break;
            case 9: this->baoCao(); break;
            case 10: this->phanQuyen.thongTin(); break;
            case 0: return;
            default: cout << "Lựa chọn không hợp lệ.\n";
            }
        } catch (const exception& loi){
            if (!cin) throw;
            this->thongBao.loi(loi.what());
        }
    }
}

void MenuSanPham::menuKho(){
    while (cin && this->phanQuyen.coQuyen(VaiTro::Kho)){
        cout << "\n===== QUẢN LÝ KHO =====\n1. Kiểm tra tồn kho\n2. Cập nhật số lượng\n"
             << "3. Thông tin tài khoản\n0. Đăng xuất\n";
        try {
            switch (docSo("Chọn: ")){
            case 1: this->xemDanhSach(); break;
            case 2: {
                auto& sp = this->chonSanPham();
                int sl = docSo("Số lượng tồn mới: ");
                if (!sp.setSoLuongTon(sl)) throw invalid_argument("Số lượng không hợp lệ.");
                this->ghiNhan("Đã cập nhật tồn kho " + sp.getMaSP());
                break;
            }
            case 3: this->phanQuyen.thongTin(); break;
            case 0: return;
            default: cout << "Lựa chọn không hợp lệ.\n";
            }
        } catch (const exception& loi){
            if (!cin) throw;
            this->thongBao.loi(loi.what());
        }
    }
}

}
