#include "MenuGioHang.h"
#include "NhapLieu.h"

#include <iomanip>
#include <utility>

using namespace std;

namespace ghepnhom {

MenuGioHang::MenuGioHang(KhoHang& kho, TraCuuSanPhamGioHang traCuu,
                         function<QuyenGioHang()> layQuyen, TaoDonTuGioHangCoMa nhanDon,
                         function<void(const string&)> sauDatHang, function<void()> xemDon)
    : kho(kho), traCuu(move(traCuu)), layQuyen(move(layQuyen)), nhanDon(move(nhanDon)),
      sauDatHang(move(sauDatHang)), xemDon(move(xemDon)){}

bool MenuGioHang::chonVaThem(GioHang& gio){
    cout << "\n1. Điện tử\n2. Thời trang\n3. Tất cả sản phẩm\n"
         << "4. Sản phẩm giới hạn\n0. Quay lại\n";
    int loai = docSo("Chọn loại sản phẩm: ");
    if (loai == 0) return false;
    if (loai < 1 || loai > 4) throw invalid_argument("Loại sản phẩm không hợp lệ.");

    vector<string> cacMa;
    for (const SanPham* sp : this->kho.layDanhSach()){
        if (loai == 1 && sp->getLoai() != "Dien tu") continue;
        if (loai == 2 && sp->getLoai() != "Thoi trang") continue;
        ThongTinSanPhamGioHang tin{};
        if (!this->traCuu(sp->getMaSP(), tin)) continue;
        if (loai == 4 && tin.gioiHanMoiDon == 0) continue;

        cacMa.push_back(sp->getMaSP());
        cout << cacMa.size() << ". " << sp->getMaSP() << " | " << tin.tenSanPham
             << " | " << fixed << setprecision(0) << tin.donGia << " đồng | Còn " << tin.tonKho;
        if (tin.gioiHanMoiDon > 0) cout << " | Tối đa " << tin.gioiHanMoiDon << " mỗi đơn";
        cout << '\n';
    }
    if (cacMa.empty()){
        cout << "Danh mục này chưa có sản phẩm.\n";
        return false;
    }
    int stt = docSo("Chọn số thứ tự sản phẩm (0 để quay lại): ");
    if (stt == 0) return false;
    if (stt < 1 || stt > static_cast<int>(cacMa.size())){
        throw invalid_argument("Số thứ tự sản phẩm không hợp lệ.");
    }
    int soLuong = docSo("Nhập số lượng: ");
    gio.themSanPham(this->layQuyen(), cacMa[stt - 1], soLuong);
    cout << "Đã thêm sản phẩm vào giỏ.\n";
    return true;
}

bool MenuGioHang::hienThiKetQua(const string& maDon){
    if (maDon.empty()) return false;
    cout << "Mã đơn hàng: " << maDon << '\n';
    this->sauDatHang(maDon);
    return true;
}

bool MenuGioHang::datHang(GioHangCaNhan& gio){
    return this->hienThiKetQua(gio.datHangLayMa(this->layQuyen(), this->nhanDon));
}

void MenuGioHang::muaNgay(){
    GioHangMuaNgay gio("MN01", this->layQuyen().maKhachHang, this->traCuu);
    if (this->chonVaThem(gio)){
        this->hienThiKetQua(gio.xacNhanMuaNgayLayMa(this->layQuyen(), this->nhanDon));
    }
}

void MenuGioHang::taoDonMoi(){
    GioHangCaNhan gio("GH-MOI", this->layQuyen().maKhachHang, this->traCuu);
    while (cin && this->layQuyen().duocSuDungGioHang){
        cout << "\n===== TẠO ĐƠN MỚI =====\n1. Thêm sản phẩm vào đơn mới\n"
             << "2. Xem giỏ của đơn mới\n3. Xác nhận tạo đơn\n0. Hủy và quay lại\n";
        try {
            switch (docSo("Chọn thao tác: ")){
            case 1: this->chonVaThem(gio); break;
            case 2: gio.hienThiGioHang(this->layQuyen()); break;
            case 3: if (this->datHang(gio)) return; break;
            case 0: return;
            default: cout << "Lựa chọn không hợp lệ.\n";
            }
        } catch (const exception& loi){
            if (!cin) throw;
            cout << loi.what() << '\n';
        }
    }
}

void MenuGioHang::chay(GioHangCaNhan& gio){
    while (cin && this->layQuyen().duocSuDungGioHang){
        cout << "\n===== GIỎ HÀNG =====\n1. Chọn sản phẩm để thêm vào giỏ\n"
             << "2. Hiển thị giỏ hàng\n3. Cập nhật số lượng\n4. Xóa sản phẩm khỏi giỏ\n"
             << "5. Xem lịch sử giỏ hàng\n6. Đặt hàng và thanh toán\n7. Mua ngay\n"
             << "8. Tạo thêm đơn hàng mới\n9. Xem mã đơn hàng của tôi\n0. Quay lại\n";
        try {
            string ma;
            switch (docSo("Chọn thao tác: ")){
            case 1: this->chonVaThem(gio); break;
            case 2: gio.hienThiGioHang(this->layQuyen()); break;
            case 3: {
                ma = docDong("Nhập mã sản phẩm cần cập nhật: ");
                int soLuong = docSo("Nhập số lượng mới: ");
                gio.capNhatSoLuong(this->layQuyen(), ma, soLuong);
                cout << "Đã cập nhật số lượng.\n";
                break;
            }
            case 4:
                ma = docDong("Nhập mã sản phẩm cần xóa: ");
                gio.xoaSanPham(this->layQuyen(), ma);
                cout << "Đã xóa sản phẩm khỏi giỏ.\n";
                break;
            case 5: gio.hienThiLichSu(this->layQuyen()); break;
            case 6: this->datHang(gio); break;
            case 7: this->muaNgay(); break;
            case 8: this->taoDonMoi(); break;
            case 9: this->xemDon(); break;
            case 0: return;
            default: cout << "Lựa chọn không hợp lệ.\n";
            }
        } catch (const exception& loi){
            if (!cin) throw;
            cout << loi.what() << '\n';
        }
    }
}

}
