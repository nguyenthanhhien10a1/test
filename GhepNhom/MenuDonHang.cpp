#include "MenuDonHang.h"
#include "NhapLieu.h"

using namespace std;

namespace ghepnhom {

MenuDonHang::MenuDonHang(QuanLyPhanQuyen& quyen, KhoHang& kho, banhang::QuanLyDonHang& quanLy,
                         const vector<string>& lyDo, function<void(const string&)> baoVanHanh)
    : phanQuyen(quyen), kho(kho), quanLy(quanLy), lyDoHuy(lyDo), baoVanHanh(move(baoVanHanh)){}

const banhang::DonHang& MenuDonHang::donCuaToi(const string& ma) const{
    auto* don = this->quanLy.timDonCuaKhach(ma, this->phanQuyen.maKhach());
    if (!don) throw invalid_argument("Không tìm thấy đơn hàng của bạn.");
    return *don;
}

bool MenuDonHang::dangGiuHang(const string& maSP) const{
    for (const auto& muc : this->cachTra){
        auto* don = this->quanLy.timDon(muc.first);
        if (!don->coTheHuy() && !don->canHoanKho()) continue;
        for (const auto& dong : don->getchitiet()){
            if (dong.getmasp() == maSP) return true;
        }
    }
    return false;
}

string MenuDonHang::datHang(const DuLieuDatHangTuGio& gio){
    string maKH = this->phanQuyen.maKhach();
    if (maKH.empty() || gio.maKhachHang != maKH) throw logic_error("Bạn không có quyền đặt giỏ này.");
    cout << "\n===== PHƯƠNG THỨC THANH TOÁN =====\n1. Khi nhận hàng (COD)\n"
         << "2. Chuyển khoản\n3. Ví điện tử\n0. Quay lại\n";
    PhuongThuc cach;
    switch (docSo("Chọn: ")){
    case 1: cach = PhuongThuc::COD; break;
    case 2: cach = PhuongThuc::ChuyenKhoan; break;
    case 3: cach = PhuongThuc::ViDienTu; break;
    case 0: return "";
    default: throw invalid_argument("Phương thức thanh toán không hợp lệ.");
    }
    banhang::NguoiNhan nhan;
    nhan.hoTen = docDong("Họ tên người nhận hàng: ");
    nhan.soDienThoai = docDong("Số điện thoại: ");
    nhan.diaChi = docDong("Địa chỉ giao hàng: ");
    string ma = nhanDonTuGio(this->kho, this->quanLy, {maKH, true}, gio, nhan, cach, this->cuaHang);
    if (ma.empty()) throw logic_error("Chưa thể tạo đơn. Vui lòng kiểm tra lại giỏ.");
    this->cachTra.emplace(ma, cach);
    return ma;
}

void MenuDonHang::sauDatHang(const string& ma){
    const auto& don = this->donCuaToi(ma);
    this->baoVanHanh(ma);
    if (this->cachTra.at(ma) == PhuongThuc::COD){
        cout << "Thanh toán " << don.tinhTongTien() << " đồng khi nhận hàng.\n";
    } else {
        this->thanhToan(ma);
    }
    cout << don.gettentrangthai() << " | " << don.getthanhtoan().gettentrangthai() << '\n';
}

void MenuDonHang::thanhToan(const string& ma){
    const auto& don = this->donCuaToi(ma);
    PhuongThuc cach = this->cachTra.at(ma);
    if (cach == PhuongThuc::COD || don.gettrangthai() != banhang::TrangThaiDon::ChoXacNhan
        || don.getthanhtoan().gettrangthai() != banhang::TrangThaiTien::ChuaThu) return;

    bool vi = cach == PhuongThuc::ViDienTu;
    string kenh = vi ? "VI_DIEN_TU:" + this->cuaHang.nhaCungCap : "CHUYEN_KHOAN:" + this->cuaHang.maNganHang;
    string noiNhan = vi ? this->cuaHang.maViNhan : this->cuaHang.taiKhoanNhan;
    cout << (vi ? "Ví điện tử" : "Chuyển khoản") << " (mô phỏng) | Đơn " << ma
         << " | Số tiền: " << don.tinhTongTien() << " đồng\n"
         << "1. Xác nhận thanh toán\n0. Thanh toán sau\n";
    int chon = docSo("Chọn: ");
    if (chon == 0){
        cout << "Bạn có thể thanh toán tiếp trong lịch sử đơn hàng.\n";
        return;
    }
    if (chon != 1) throw invalid_argument("Chưa thanh toán. Vui lòng vào lịch sử đơn hàng để thử lại.");
    banhang::KQThu kq{ma, "GD-" + ma, kenh, noiNhan, don.tinhTongTien(), true, true};
    if (!this->quanLy.ghiNhanThuTien(kq)) throw logic_error("Thanh toán chưa thành công.");
    this->baoVanHanh(ma);
    cout << "Thanh toán thành công.\n";
}

void MenuDonHang::huyDon(const string& ma){
    const auto& don = this->donCuaToi(ma);
    for (size_t i = 0; i < this->lyDoHuy.size(); ++i) cout << i + 1 << ". " << this->lyDoHuy[i] << '\n';
    int chon = docSo("Lý do hủy (0 để quay lại): ");
    if (!chon) return;
    if (chon < 1 || chon > static_cast<int>(this->lyDoHuy.size())) throw invalid_argument("Lý do không hợp lệ.");
    string maYC = "YC-" + to_string(++this->soYeuCau);
    string kh = this->phanQuyen.maKhach();
    auto luc = chrono::system_clock::now();
    auto kq = this->quanLy.xuLyYeuCauHuy({maYC, ma, kh, this->lyDoHuy[chon - 1], luc}, luc);
    this->quanLy.timYeuCauHuy(maYC)->Xuat();
    if (kq != banhang::KetQuaHuy::ChapNhan) return;
    this->baoVanHanh(ma);
    if (hoanKho(this->kho, this->quanLy, ma)) cout << "Đã hoàn kho.\n";
    if (this->quanLy.canhBaoNguongHuy(kh, luc)) cout << "Bạn đã đạt ngưỡng hủy trong kỳ.\n";
    const auto& tien = don.getthanhtoan();
    if (tien.gettrangthai() == banhang::TrangThaiTien::DangHoan){
        tien.Xuat();
        banhang::KQHoan hoan{ma, "GD-" + ma, tien.getmahoantien(), don.tinhTongTien(), true, true};
        if (this->quanLy.ghiNhanHoanTien(hoan)) tien.Xuat();
    }
}

void MenuDonHang::xemDon(){
    string kh = this->phanQuyen.maKhach();
    if (kh.empty()) return;
    this->quanLy.xuatDonCuaKhach(kh);
    bool coDon = false;
    for (const auto& muc : this->cachTra){
        if (this->quanLy.timDonCuaKhach(muc.first, kh)){
            coDon = true;
            break;
        }
    }
    if (!coDon) return;
    string ma = docDong("Nhập mã đơn xem chi tiết (0 để quay lại): ");
    if (ma == "0") return;
    const auto& don = this->donCuaToi(ma);
    don.Xuat();
    if (!don.coTheHuy()) return;
    bool choThu = this->cachTra.at(ma) != PhuongThuc::COD
        && don.getthanhtoan().gettrangthai() == banhang::TrangThaiTien::ChuaThu;
    if (choThu) cout << "1. Thanh toán tiếp\n";
    cout << "2. Hủy đơn hàng\n0. Quay lại\n";
    int chon = docSo("Chọn: ");
    if (chon == 0) return;
    if (chon == 1 && choThu) this->thanhToan(ma);
    else if (chon == 2) this->huyDon(ma);
    else throw invalid_argument("Lựa chọn không hợp lệ.");
    cout << don.gettentrangthai() << " | " << don.getthanhtoan().gettentrangthai() << '\n';
}

}
