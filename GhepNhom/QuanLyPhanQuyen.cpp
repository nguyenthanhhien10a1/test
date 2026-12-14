#include "QuanLyPhanQuyen.h"
#include "NhapLieu.h"
#include <cstring>
#include <iomanip>
#include <vector>

// Người 1 khai báo lớp trong .cpp. Chỉ nạp ở đây và tách NhanVien khỏi lớp cùng tên của người 5.
namespace taikhoan {
#include "../Module_1/KhachHang.cpp"
#include "../Module_1/NhanVien.cpp"

class Admin : public NguoiDung {
public:
    Admin() : NguoiDung("ND01", "admin", "admin123", "Quản trị viên", "admin@example.com", "ADMIN"){}

    bool KiemTraQuyenHan(const char* quyen) const override{
        return quyen && (strcmp(quyen, QUYEN_XEMHOSO) == 0 || strcmp(quyen, "QUAN_LY_TAI_KHOAN") == 0);
    }
};
}

using namespace std;

namespace ghepnhom {
namespace {

struct ChucVu {
    VaiTro vaiTro;
    string tenDN;
    string ten;
};

const vector<ChucVu> dsChucVu = {
    {VaiTro::SanPham, "sanpham", "Quản lý sản phẩm"},
    {VaiTro::Kho, "kho", "Quản lý kho"},
    {VaiTro::DongGoi, "donggoi", "Đóng gói"},
    {VaiTro::GiaoHang, "giaohang", "Giao hàng"},
    {VaiTro::ThongKe, "thongke", "Thống kê"}
};

string tenVaiTro(VaiTro vt){
    if (vt == VaiTro::Admin) return "Quản trị viên";
    if (vt == VaiTro::KhachHang) return "Khách hàng";
    for (const auto& cv : dsChucVu){
        if (cv.vaiTro == vt) return cv.ten;
    }
    throw invalid_argument("Chức vụ không hợp lệ.");
}

VaiTro chonChucVu(){
    for (size_t i = 0; i < dsChucVu.size(); ++i){
        cout << i + 1 << ". " << dsChucVu[i].ten << '\n';
    }
    int so = docSo("Chọn chức vụ: ");
    if (so < 1 || so > static_cast<int>(dsChucVu.size())){
        throw invalid_argument("Chức vụ không hợp lệ.");
    }
    return dsChucVu[so - 1].vaiTro;
}

string taoMa(const string& dau, size_t so){
    ostringstream ma;
    ma << dau << setfill('0') << setw(2) << so;
    return ma.str();
}

string nhapBatBuoc(const string& loiNhac){
    while (true){
        string dong = docDong(loiNhac);
        size_t dau = dong.find_first_not_of(" \t\r\n");
        if (dau != string::npos) return dong.substr(dau, dong.find_last_not_of(" \t\r\n") - dau + 1);
        cout << "Không được để trống.\n";
    }
}

string nhapEmail(){
    while (true){
        string email = nhapBatBuoc("Email: ");
        auto a = email.find('@');
        if (a != string::npos && a > 0 && a == email.rfind('@')
            && email.find_first_of(" \t") == string::npos){
            auto cham = email.find('.', a + 1);
            if (cham != string::npos && cham > a + 1 && cham + 1 < email.size()) return email;
        }
        cout << "Email không hợp lệ.\n";
    }
}

string nhapMatKhau(){
    while (true){
        string matKhau = docDong("Mật khẩu: ");
        int soKyTu = 0;
        for (unsigned char c : matKhau){
            if ((c & 0xc0) != 0x80) ++soKyTu;
        }
        if (soKyTu < 6){
            cout << "Mật khẩu tối thiểu 6 ký tự\n";
            continue;
        }
        while (docDong("Nhập lại mật khẩu: ") != matKhau){
            cout << "Mật khẩu nhập lại không khớp\n";
        }
        return matKhau;
    }
}

}

QuanLyPhanQuyen::QuanLyPhanQuyen(){
    auto admin = make_unique<taikhoan::Admin>();
    admin->DangKy();
    this->danhSach.emplace("admin", TaiKhoan{move(admin), VaiTro::Admin, ""});
    for (const ChucVu& cv : dsChucVu){
        this->themNhanVien(cv.tenDN, "123456", cv.ten, cv.tenDN + "@example.com", cv.vaiTro);
    }
}

QuanLyPhanQuyen::~QuanLyPhanQuyen() = default;

void QuanLyPhanQuyen::themNhanVien(const string& tenDN, const string& matKhau,
                                    const string& hoTen, const string& email, VaiTro chucVu){
    string ma = taoMa("ND", this->danhSach.size() + 1);
    string ten = tenVaiTro(chucVu);
    auto nv = make_unique<taikhoan::NhanVien>(ma.c_str(), tenDN.c_str(), matKhau.c_str(),
        hoTen.c_str(), email.c_str(), ten.c_str(), ten.c_str(), 0);
    if (!nv->DangKy()) throw invalid_argument("Không thể tạo tài khoản nhân viên.");
    this->danhSach.emplace(tenDN, TaiKhoan{move(nv), chucVu, ""});
}

void QuanLyPhanQuyen::nhapTaiKhoan(bool nhanVien){
    if (nhanVien && !this->coQuyen(VaiTro::Admin)) return;
    string ten = nhapBatBuoc("Họ và tên: ");
    string email = nhapEmail();
    string tenDN = nhapBatBuoc("Tên đăng nhập: ");
    while (this->danhSach.count(tenDN)){
        cout << "Tên đăng nhập đã tồn tại\n";
        tenDN = nhapBatBuoc("Tên đăng nhập: ");
    }
    string mk = nhapMatKhau();
    if (nhanVien){
        this->themNhanVien(tenDN, mk, ten, email, chonChucVu());
        cout << "Đã tạo tài khoản nhân viên.\n";
        return;
    }
    string ma = taoMa("ND", this->danhSach.size() + 1);
    auto kh = make_unique<taikhoan::KhachHang>(ma.c_str(), tenDN.c_str(), mk.c_str(),
                                              ten.c_str(), email.c_str(), "", "");
    if (!kh->DangKy()) throw invalid_argument("Không thể kích hoạt tài khoản.");
    string maKH = taoMa("KH", ++this->soKhach);
    this->danhSach.emplace(tenDN, TaiKhoan{move(kh), VaiTro::KhachHang, maKH});
    cout << "Đăng ký thành công\nMã khách hàng: " << maKH << '\n';
}

void QuanLyPhanQuyen::dangKy(){
    if (!this->hienTai) this->nhapTaiKhoan(false);
}

bool QuanLyPhanQuyen::dangNhap(){
    this->dangXuat();
    for (int lan = 1; lan <= 3; ++lan){
        string tenDN = docDong("Tên đăng nhập: ");
        string mk = docDong("Mật khẩu: ");
        auto it = this->danhSach.find(tenDN);
        if (it != this->danhSach.end()){
            auto& nguoi = *it->second.nguoi;
            if (!nguoi.DaKichHoat()){
                cout << "Tài khoản đã bị khóa\n";
                return false;
            }
            if (nguoi.DangNhap(tenDN.c_str(), mk.c_str())){
                this->hienTai = &it->second;
                cout << "Đăng nhập thành công. Xin chào " << nguoi.GetHoTen() << "!\n";
                return true;
            }
        }
        cout << "Sai tên đăng nhập hoặc mật khẩu\n";
    }
    return false;
}

void QuanLyPhanQuyen::dangXuat(){
    if (this->hienTai) this->hienTai->nguoi->DangXuat();
    this->hienTai = nullptr;
}

bool QuanLyPhanQuyen::coQuyen(VaiTro vaiTro) const{
    if (!this->hienTai || this->hienTai->vaiTro != vaiTro) return false;
    const auto& nguoi = *this->hienTai->nguoi;
    return nguoi.DaKichHoat() && nguoi.DaDangNhap()
        && nguoi.KiemTraQuyenHan(vaiTro == VaiTro::Admin ? "QUAN_LY_TAI_KHOAN" : taikhoan::QUYEN_XEMHOSO);
}

string QuanLyPhanQuyen::maKhach() const{
    if (!this->coQuyen(VaiTro::KhachHang)) return "";
    return this->hienTai->maKhach;
}

string QuanLyPhanQuyen::maNguoiDung() const{
    return this->hienTai ? this->hienTai->nguoi->GetMa() : "";
}

string QuanLyPhanQuyen::hoTen() const{
    return this->hienTai ? this->hienTai->nguoi->GetHoTen() : "";
}

void QuanLyPhanQuyen::hienThi(const TaiKhoan& tk) const{
    const auto& nd = *tk.nguoi;
    cout << nd.GetMa() << " | " << nd.GetTenDangNhap() << " | " << nd.GetHoTen()
         << " | " << nd.GetEmail() << " | " << tenVaiTro(tk.vaiTro);
    if (!tk.maKhach.empty()) cout << " | " << tk.maKhach;
    cout << (nd.DaKichHoat() ? " | Hoạt động\n" : " | Bị khóa\n");
}

void QuanLyPhanQuyen::thongTin() const{
    if (this->hienTai && this->coQuyen(this->hienTai->vaiTro)) this->hienThi(*this->hienTai);
}

void QuanLyPhanQuyen::suaTaiKhoan(int chon){
    if (!this->coQuyen(VaiTro::Admin)) return;
    auto it = this->danhSach.find(docDong("Tên đăng nhập cần quản lý: "));
    if (it == this->danhSach.end()) throw invalid_argument("Không tìm thấy tài khoản.");
    auto& tk = it->second;
    if (chon == 5){
        string ten = nhapBatBuoc("Họ và tên mới: ");
        string email = nhapEmail();
        if (tk.nguoi->CapNhatThongTin(ten.c_str(), email.c_str())) cout << "Đã cập nhật thông tin.\n";
    } else if (chon == 6){
        if (tk.vaiTro == VaiTro::Admin) throw logic_error("Chỉ khóa tài khoản khách hàng hoặc nhân viên.");
        if (tk.nguoi->DaKichHoat()){
            tk.nguoi->KhoaTaiKhoan();
            cout << "Đã khóa tài khoản.\n";
        } else if (tk.nguoi->DangKy()){
            cout << "Đã mở khóa tài khoản.\n";
        }
    } else if (chon == 7){
        auto* nv = dynamic_cast<taikhoan::NhanVien*>(tk.nguoi.get());
        if (!nv) throw logic_error("Chỉ phân quyền cho nhân viên.");
        tk.vaiTro = chonChucVu();
        string ten = tenVaiTro(tk.vaiTro);
        nv->GetHoSo().SetChucVu(ten.c_str());
        nv->GetHoSo().SetPhongBan(ten.c_str());
        cout << "Đã cập nhật chức vụ và quyền truy cập.\n";
    }
}

void QuanLyPhanQuyen::menuAdmin(){
    while (cin && this->coQuyen(VaiTro::Admin)){
        cout << "\n===== QUẢN TRỊ VIÊN =====\n1. Danh sách người dùng\n2. Tài khoản khách hàng\n"
             << "3. Tài khoản nhân viên\n4. Tạo nhân viên\n5. Sửa thông tin tài khoản\n"
             << "6. Khóa hoặc mở khóa tài khoản\n7. Phân quyền và đổi chức vụ\n0. Đăng xuất\n";
        try {
            int chon = docSo("Chọn: ");
            if (chon == 0) return;
            if (chon >= 1 && chon <= 3){
                for (const auto& muc : this->danhSach){
                    const auto& tk = muc.second;
                    if (chon == 2 && tk.vaiTro != VaiTro::KhachHang) continue;
                    if (chon == 3 && (tk.vaiTro == VaiTro::KhachHang || tk.vaiTro == VaiTro::Admin)) continue;
                    this->hienThi(tk);
                }
            } else if (chon == 4){
                this->nhapTaiKhoan(true);
            } else if (chon >= 5 && chon <= 7){
                this->suaTaiKhoan(chon);
            } else {
                cout << "Lựa chọn không hợp lệ.\n";
            }
        } catch (const exception& loi){
            if (!cin) throw;
            cout << loi.what() << '\n';
        }
    }
}

}
