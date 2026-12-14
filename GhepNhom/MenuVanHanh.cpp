#include "MenuVanHanh.h"
#include "NhapLieu.h"
#include "donggoi/DongGoiTieuChuan.h"
#include "donggoi/DongGoiHangThoiTrang.h"
#include "donggoi/DongGoiHangDeVo.h"
#include "donggoi/DongGoiHangCongKenh.h"
#include "vanchuyen/ShipperHoaToc.h"
#include "vanchuyen/ShipperTietKiem.h"
#include "vanchuyen/GiaoHangNgoaiThanh.h"
#include "vanchuyen/GiaoHangLienTinh.h"
#include "thongke/ThongKeDoanhThu.h"
#include "thongke/ThongKeChiPhi.h"
#include "thongke/ThongKeSanPham.h"
#include "thongke/ThongKeHieuSuatGiaoHang.h"

using namespace std;

namespace ghepnhom {

MenuVanHanh::MenuVanHanh(QuanLyPhanQuyen& quyen, IDonHangService& dv)
    : phanQuyen(quyen), dichVu(dv){}

bool MenuVanHanh::lietKe(TrangThaiDonHang trangThai){
    cout << "\n--- " << moTa(trangThai) << " ---\n";
    bool coDon = false;
    for (const auto* don : this->dichVu.layDonTheoTrangThai(trangThai)){
        if (trangThai == TrangThaiDonHang::DANG_GIAO){
            auto it = this->nguoiGiao.find(don->getMaDon());
            if (it == this->nguoiGiao.end() || it->second->getMaNV() != this->phanQuyen.maNguoiDung()) continue;
        }
        coDon = true;
        cout << don->getMaDon() << " | Hẹn giao " << don->getNgayHenGiao().chuoi()
             << " | " << don->getTongTien() << " đồng\n";
        for (const auto& ct : don->getChiTiet()){
            cout << "  " << ct.getMaSP() << " | " << ct.getTenSP() << " x " << ct.getSoLuong() << '\n';
        }
    }
    if (!coDon) cout << "Chưa có đơn.\n";
    return coDon;
}

DonHang* MenuVanHanh::chonDon(TrangThaiDonHang trangThai){
    string ma = docDong("Mã đơn (0 để quay lại): ");
    if (ma == "0") return nullptr;
    auto* don = this->dichVu.layDon(ma);
    if (don->getTrangThai() != trangThai) throw logic_error("Đơn không thuộc danh sách này.");
    if (trangThai == TrangThaiDonHang::DANG_GIAO){
        auto it = this->nguoiGiao.find(ma);
        if (it == this->nguoiGiao.end() || it->second->getMaNV() != this->phanQuyen.maNguoiDung()){
            throw logic_error("Bạn không phụ trách giao đơn này.");
        }
    }
    return don;
}

namespace {
Ngay nhapNgay(const string& loiNhac, bool chiThang = false){
    istringstream dong(docDong(loiNhac));
    int ngay = 1, thang, nam;
    char dau1 = '/', dau2, thua;
    if (!chiThang) dong >> ngay >> dau1;
    if (!(dong >> thang >> dau2 >> nam) || dong >> thua || dau1 != '/' || dau2 != '/'
        || nam < 1 || nam > 9999 || thang < 1 || thang > 12 || ngay < 1 || ngay > 31){
        throw invalid_argument("Ngày tháng không hợp lệ.");
    }
    Ngay n(nam, thang, ngay);
    if (Ngay::tuSerial(n.serial()).ngay != ngay) throw invalid_argument("Ngày không tồn tại.");
    return n;
}
}

void MenuVanHanh::baoCao(Ngay tu, Ngay den){
    if (tu > den) throw invalid_argument("Ngày kết thúc phải từ ngày bắt đầu trở đi.");
    string ma = this->phanQuyen.maNguoiDung();
    string ten = this->phanQuyen.hoTen();
    ThongKeDoanhThu dt(ma, ten, &this->dichVu, tu, den);
    ThongKeChiPhi cp(ma, ten, &this->dichVu, tu, den);
    ThongKeSanPham sp(ma, ten, &this->dichVu, tu, den);
    ThongKeHieuSuatGiaoHang hs(ma, ten, &this->dichVu, tu, den);
    cout << dt.layChiTietThongKe() << '\n' << cp.layChiTietThongKe() << '\n'
         << hs.layChiTietThongKe() << "\nSố đơn hủy: " << hs.demDonTheoTrangThai(TrangThaiDonHang::DA_HUY) << '\n';
    sp.xuatBaoCaoSoLuong();
    for (const auto& tenSP : sp.topSanPhamBanChay(3)) cout << "  " << tenSP << '\n';
}

void MenuVanHanh::thongKe(){
    while (cin && this->phanQuyen.coQuyen(VaiTro::ThongKe)){
        cout << "\n===== THỐNG KÊ THEO NGÀY ĐẶT =====\n1. Theo ngày\n2. Theo tháng\n"
             << "3. Theo khoảng thời gian\n4. Thông tin tài khoản\n0. Đăng xuất\n";
        try {
            int chon = docSo("Chọn: ");
            if (chon == 0) return;
            if (chon == 1){
                Ngay ngay = nhapNgay("Ngày (ngày/tháng/năm): ");
                this->baoCao(ngay, ngay);
            } else if (chon == 2){
                Ngay tu = nhapNgay("Tháng (tháng/năm): ", true);
                Ngay sau = tu.thang == 12 ? Ngay(tu.nam + 1, 1, 1) : Ngay(tu.nam, tu.thang + 1, 1);
                this->baoCao(tu, sau.congNgay(-1));
            } else if (chon == 3){
                Ngay tu = nhapNgay("Từ ngày (ngày/tháng/năm): ");
                Ngay den = nhapNgay("Đến ngày (ngày/tháng/năm): ");
                this->baoCao(tu, den);
            } else if (chon == 4) this->phanQuyen.thongTin();
            else cout << "Lựa chọn không hợp lệ.\n";
        } catch (const exception& loi){
            if (!cin) throw;
            cout << loi.what() << '\n';
        }
    }
}

void MenuVanHanh::dongGoi(){
    string ma = this->phanQuyen.maNguoiDung(), ten = this->phanQuyen.hoTen();
    DongGoiTieuChuan thuong(ma, ten, &this->dichVu);
    DongGoiHangThoiTrang thoiTrang(ma, ten, &this->dichVu);
    DongGoiHangDeVo deVo(ma, ten, &this->dichVu);
    DongGoiHangCongKenh congKenh(ma, ten, &this->dichVu);
    while (cin && this->phanQuyen.coQuyen(VaiTro::DongGoi)){
        bool coDon = this->lietKe(TrangThaiDonHang::CHO_DONG_GOI);
        cout << "1. Chọn đơn đóng gói\n2. Thông tin tài khoản\n0. Đăng xuất\n";
        try {
            int chon = docSo("Chọn: ");
            if (!chon) return;
            if (chon == 2){
                this->phanQuyen.thongTin();
                continue;
            }
            if (chon != 1) throw invalid_argument("Lựa chọn không hợp lệ.");
            if (!coDon) continue;
            auto* don = this->chonDon(TrangThaiDonHang::CHO_DONG_GOI);
            if (!don) continue;
            cout << "1. Tiêu chuẩn\n2. Thời trang\n3. Dễ vỡ\n4. Cồng kềnh\n0. Quay lại\n";
            switch (docSo("Chọn cách đóng gói: ")){
            case 1: thuong.dongGoiNhanh(*don); break;
            case 2: thoiTrang.dongGoiTuiChongAm(*don); break;
            case 3: deVo.chongSocKyCang(*don); break;
            case 4: congKenh.dongGoiKhoLon(*don); break;
            case 0: break;
            default: cout << "Lựa chọn không hợp lệ.\n";
            }
        } catch (const exception& loi){
            if (!cin) throw;
            cout << loi.what() << '\n';
        }
    }
}

void MenuVanHanh::nhanGiao(DonHang& don){
    cout << "1. Nội thành\n2. Hỏa tốc\n3. Tiết kiệm\n4. Ngoại thành\n5. Liên tỉnh\n0. Quay lại\n";
    int loai = docSo("Chọn loại giao hàng: ");
    if (loai == 0) return;
    if (loai < 1 || loai > 5) throw invalid_argument("Loại giao hàng không hợp lệ.");

    string ma = this->phanQuyen.maNguoiDung(), ten = this->phanQuyen.hoTen();
    string xe = docDong("Biển số xe: ");
    auto* dv = &this->dichVu;
    unique_ptr<NhanVienGiaoHang> nv;
    if (loai <= 3){
        string kv = docDong("Khu vực giao: ");
        if (loai == 1) nv = make_unique<GiaoHangNoiThanh>(ma, ten, xe, kv, dv);
        if (loai == 2) nv = make_unique<ShipperHoaToc>(ma, ten, xe, kv, dv);
        if (loai == 3) nv = make_unique<ShipperTietKiem>(ma, ten, xe, kv, dv);
    } else {
        double km = docSoThuc("Quãng đường (km): ");
        if (km < 0 || !isfinite(50000 + km * 4000)) throw invalid_argument("Quãng đường không hợp lệ.");
        if (loai == 4) nv = make_unique<GiaoHangNgoaiThanh>(ma, ten, xe, km, dv);
        else nv = make_unique<GiaoHangLienTinh>(ma, ten, xe, km, dv);
    }
    nv->nhanDonGiao(don);
    this->nguoiGiao[don.getMaDon()] = move(nv);
}

void MenuVanHanh::giaoHang(){
    while (cin && this->phanQuyen.coQuyen(VaiTro::GiaoHang)){
        cout << "\n===== GIAO HÀNG =====\n1. Nhận đơn đã đóng gói\n2. Xác nhận đã giao\n"
             << "3. Thông tin tài khoản\n0. Đăng xuất\n";
        try {
            int chon = docSo("Chọn: ");
            if (!chon) return;
            if (chon == 3){
                this->phanQuyen.thongTin();
                continue;
            }
            if (chon != 1 && chon != 2) throw invalid_argument("Lựa chọn không hợp lệ.");
            auto trangThai = chon == 1 ? TrangThaiDonHang::DA_DONG_GOI : TrangThaiDonHang::DANG_GIAO;
            if (!this->lietKe(trangThai)) continue;
            auto* don = this->chonDon(trangThai);
            if (!don) continue;
            if (chon == 1) this->nhanGiao(*don);
            else {
                this->nguoiGiao.at(don->getMaDon())->xacNhanDaGiao(*don);
                this->nguoiGiao.erase(don->getMaDon());
            }
        } catch (const exception& loi){
            if (!cin) throw;
            cout << loi.what() << '\n';
        }
    }
}

}
