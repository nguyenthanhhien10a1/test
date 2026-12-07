#include "DocDuLieuNhom.h"
#include "GioHangCaNhan.h"
#include "NhanDonTuGioHang.h"

#ifdef _WIN32
#include <windows.h>
#endif

#include <charconv>
#include <fstream>
#include <iostream>
#include <stdexcept>

using namespace std;
using namespace banhang;
using namespace mo_phong;

namespace {

const string MA_KHACH_MAU = "KH-01";
const vector<string> LY_DO_MAU = {"Đặt nhầm", "Thay đổi nhu cầu"};
const CauHinhCuaHang CUA_HANG_MAU{"NH_MAU", "TK_MAU", "VI_MAU", "TAI_KHOAN_VI_MAU"};

bool traCuuSanPhamMau(const string& maSanPham, ThongTinSanPhamGioHang& sanPham){
    if (maSanPham == "SP-01"){
        sanPham = {"Vở", 15000, 10, 0};
        return true;
    }
    if (maSanPham == "SP-02"){
        sanPham = {"Bút", 10000, 5, 2};
        return true;
    }
    return false;
}

const char* tenTrangThai(TrangThaiDon tt){
    switch (tt){
    case TrangThaiDon::ChoXacNhan: return "Chờ xác nhận";
    case TrangThaiDon::DangDongGoi: return "Đang đóng gói";
    case TrangThaiDon::DongGoiXong: return "Đóng gói xong";
    case TrangThaiDon::ChoShipper: return "Chờ người giao hàng";
    case TrangThaiDon::DangGiao: return "Đang giao";
    case TrangThaiDon::DaGiao: return "Đã giao";
    case TrangThaiDon::DaHuy: return "Đã hủy";
    }
    return "";
}

const char* tenTrangThai(TrangThaiTien tt){
    switch (tt){
    case TrangThaiTien::ChuaThu: return "Chưa thu";
    case TrangThaiTien::DaThu: return "Đã thu";
    case TrangThaiTien::DangHoan: return "Đang hoàn";
    case TrangThaiTien::DaHoan: return "Đã hoàn";
    case TrangThaiTien::DaHuy: return "Đã đóng khoản chưa thu";
    }
    return "";
}

void inThongTinDon(const DonHang& don){
    const auto& nhan = don.getnguoinhan();
    cout << "Mã đơn: " << don.getmadon() << " | Mã khách: " << don.getmakhach() << '\n';
    cout << "Trạng thái đơn hàng: " << tenTrangThai(don.gettrangthai()) << '\n';
    cout << "Người nhận: " << nhan.hoTen << " | " << nhan.soDienThoai
         << " | " << nhan.diaChi << '\n';
    cout << "Mã giỏ hàng: " << don.getmagiohang() << '\n';
    for (const auto& ct : don.getchitiet()){
        cout << "  " << ct.getmasp() << " - " << ct.gettensp() << " | Số lượng: " << ct.getsoluong()
             << " | Đơn giá: " << ct.getdongia() << " đồng\n";
    }
    const auto& tt = don.getthanhtoan();
    cout << "Tổng tiền: " << don.tinhTongTien() << " đồng\n";
    cout << "Trạng thái thanh toán: " << tenTrangThai(tt.gettrangthai()) << '\n';
    if (!tt.getmahoantien().empty()){
        cout << "Mã hoàn: " << tt.getmahoantien() << '\n';
    }
    if (don.canHoanKho()){
        cout << "Chờ kho xác nhận hoàn hàng.\n";
    }
}

int chayDuLieuNhom(istream& tep, QuanLyDonHang& quanLy,
                   const map<string, PhuongThucThanhToan>& dsMaDon){
    auto kq = docDuLieuNhom(tep, quanLy, chrono::system_clock::now(), cerr);
    cout << kq.soDongHopLe << " dòng xử lý thành công, " << kq.soDongLoi << " dòng bị từ chối.\n";
    for (const auto& muc : dsMaDon){
        inThongTinDon(*quanLy.timDon(muc.first));
    }
    return kq.soDongLoi == 0 && !kq.loiDoc ? 0 : 1;
}

bool docDong(const char* loiNhac, string& giaTri){
    cout << loiNhac;
    return static_cast<bool>(getline(cin, giaTri));
}

void inKetQua(bool thanhCong){
    cout << (thanhCong ? "Đã ghi nhận.\n" : "Không ghi nhận được ở trạng thái hiện tại hoặc dữ liệu không hợp lệ.\n");
}

KQThu taoBanTinThu(const DonHang& don, PhuongThucThanhToan phuongThuc){
    string kenh = "COD";
    string taiKhoan;
    if (phuongThuc == PhuongThucThanhToan::ChuyenKhoan){
        kenh = "CHUYEN_KHOAN:" + CUA_HANG_MAU.maNganHang;
        taiKhoan = CUA_HANG_MAU.taiKhoanNhan;
    } else if (phuongThuc == PhuongThucThanhToan::ViDienTu){
        kenh = "VI_DIEN_TU:" + CUA_HANG_MAU.nhaCungCap;
        taiKhoan = CUA_HANG_MAU.maViNhan;
    }
    return {don.getmadon(), "GD-" + don.getmadon(), kenh, taiKhoan, don.tinhTongTien(), true, true};
}

bool xuLyVanHanh(QuanLyDonHang& quanLy, const DonHang& don, PhuongThucThanhToan phuongThuc){
    string chon;
    if (!docDong("1. Đóng gói xong | 2. Chờ người giao hàng | 3. Đang giao | 4. Đã giao (kèm phiếu thu nếu thanh toán khi nhận hàng): ", chon)){
        return false;
    }
    TrangThaiDon moi;
    if (chon == "1"){
        moi = TrangThaiDon::DongGoiXong;
    } else if (chon == "2"){
        moi = TrangThaiDon::ChoShipper;
    } else if (chon == "3"){
        moi = TrangThaiDon::DangGiao;
    } else if (chon == "4"){
        moi = TrangThaiDon::DaGiao;
    } else {
        cout << "Lựa chọn vận hành không hợp lệ.\n";
        return true;
    }
    optional<KQThu> phieuThu;
    if (moi == TrangThaiDon::DaGiao && phuongThuc == PhuongThucThanhToan::COD){
        phieuThu = taoBanTinThu(don, phuongThuc);
    }
    inKetQua(capNhatTuNguoi5(quanLy, {don.getmadon(), moi, phieuThu}));
    return true;
}

bool guiHuy(QuanLyDonHang& quanLy, const string& maDon, uint64_t& thuTuYeuCau){
    string chon;
    if (!docDong("Chọn lý do 1. Đặt nhầm | 2. Thay đổi nhu cầu: ", chon)){
        return false;
    }
    if (chon != "1" && chon != "2"){
        cout << "Lựa chọn lý do không hợp lệ.\n";
        return true;
    }
    Time luc = chrono::system_clock::now();
    string maYeuCau = "YC-" + to_string(++thuTuYeuCau);
    const string& lyDo = LY_DO_MAU[chon == "1" ? 0 : 1];
    quanLy.xuLyYeuCauHuy({maYeuCau, maDon, MA_KHACH_MAU, lyDo, luc}, luc);
    const auto* yc = quanLy.timYeuCauHuy(maYeuCau);
    if (yc->getketqua() == KetQuaHuy::ChapNhan){
        cout << maYeuCau << ": Đã chấp nhận hủy.\n";
    } else {
        cout << maYeuCau << ": Từ chối. " << yc->getnguyennhantuchoi() << '\n';
    }
    if (quanLy.canhBaoNguongHuy(MA_KHACH_MAU, luc)){
        cout << "Cảnh báo: đã đạt ngưỡng hủy trong kỳ.\n";
    }
    return true;
}

bool nhanKetQuaHoan(QuanLyDonHang& quanLy, const DonHang& don){
    string chon;
    if (!docDong("Kết quả mô phỏng 1. Hoàn thành công | 2. Hoàn lỗi: ", chon)){
        return false;
    }
    if (chon != "1" && chon != "2"){
        cout << "Lựa chọn kết quả không hợp lệ.\n";
        return true;
    }
    inKetQua(quanLy.ghiNhanHoanTien({don.getmadon(), "GD-" + don.getmadon(),
        don.getthanhtoan().getmahoantien(), don.tinhTongTien(), chon == "1", true}));
    return true;
}

}

int main(int argc, char* argv[]){
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    ifstream tep;
    if (argc == 3 && string(argv[1]) == "--du-lieu"){
        tep.open(argv[2]);
        if (!tep){
            cerr << "Không mở được tệp dữ liệu: " << argv[2] << '\n';
            return 1;
        }
        cout << "Hãy đặt hàng từ giỏ. Khi kết thúc nhập, chương trình sẽ xử lý bản tin trong "
             << argv[2] << ".\n";
    } else if (argc != 1){
        cerr << "Cách dùng: quan_ly_don_hang.exe [--du-lieu <đường-dẫn-tệp>]\n";
        return 2;
    }
    QuanLyDonHang quanLy(QuyDinhHuyDon(2, 7, LY_DO_MAU));
    map<string, PhuongThucThanhToan> dsMaDon;
    uint64_t thuTuYeuCau = 0;
    QuyenGioHang quyen{MA_KHACH_MAU, true};
    GioHangCaNhan gio("GH-KH-01", quyen.maKhachHang, traCuuSanPhamMau);

    cout << "QUẢN LÝ ĐƠN HÀNG VÀ THANH TOÁN\n"
         << "Chạy thử với dữ liệu mẫu của kho, giao hàng và thanh toán. Ngưỡng hủy: 2 lần trong 7 ngày.\n";
    string chon;
    while (docDong("\n1. Đặt hàng từ giỏ hiện tại\n2. Xem đơn\n3. Xác nhận (kho mô phỏng đã giữ hàng)\n"
                   "4. Nhận kết quả thanh toán trực tuyến\n5. Nhận cập nhật đóng gói và giao hàng\n6. Yêu cầu hủy\n"
                   "7. Nhận kết quả hoàn tiền\n8. Thử gửi lại yêu cầu hoàn tiền\n"
                   "9. Xác nhận hoàn kho mô phỏng\n10. Xem ngưỡng hủy\n11. Thêm sản phẩm vào giỏ\n0. Kết thúc\nChọn: ", chon)){
        try {
            if (chon == "0"){
                break;
            }
            if (chon == "11"){
                string maSanPham, nhap;
                if (!docDong("Mã sản phẩm (SP-01: Vở, SP-02: Bút): ", maSanPham)
                    || !docDong("Số lượng thêm: ", nhap)){
                    break;
                }
                int soLuong = 0;
                const char* cuoi = nhap.data() + nhap.size();
                auto kq = from_chars(nhap.data(), cuoi, soLuong);
                if (kq.ec != errc{} || kq.ptr != cuoi){
                    cout << "Số lượng phải là số nguyên.\n";
                    continue;
                }
                gio.themSanPham(quyen, maSanPham, soLuong);
                gio.hienThiGioHang(quyen);
                continue;
            }
            if (chon == "1"){
                if (!gio.kiemTraGioHang(quyen)){
                    cout << "Giỏ chưa đủ điều kiện đặt hàng. Chọn 11 để thêm sản phẩm.\n";
                    continue;
                }
                cout << "\n1. Thanh toán khi nhận hàng\n2. Chuyển khoản\n3. Ví điện tử\n";
                string kenh;
                if (!docDong("Chọn cách thanh toán: ", kenh)){
                    break;
                }
                if (kenh != "1" && kenh != "2" && kenh != "3"){
                    cout << "Phương thức không hợp lệ.\n";
                    continue;
                }
                auto pt = kenh == "1" ? PhuongThucThanhToan::COD
                    : kenh == "2" ? PhuongThucThanhToan::ChuyenKhoan : PhuongThucThanhToan::ViDienTu;
                NguoiNhan nguoiNhan;
                if (!docDong("Họ tên người nhận: ", nguoiNhan.hoTen)
                    || !docDong("Số điện thoại: ", nguoiNhan.soDienThoai)
                    || !docDong("Địa chỉ nhận hàng: ", nguoiNhan.diaChi)){
                    break;
                }
                string ma;
                bool daDat = gio.datHang(quyen, [&](const DuLieuDatHangTuGio& duLieu){
                    ma = taoDonTuNguoi3(quanLy, duLieu, nguoiNhan, pt, CUA_HANG_MAU);
                    return true;
                });
                if (!daDat){
                    cout << "Giỏ hàng chưa được đặt.\n";
                    continue;
                }
                dsMaDon.emplace(ma, pt);
                cout << "Đã tạo " << ma << " từ giỏ hàng của khách.\n";
                continue;
            }
            if (chon == "10"){
                Time luc = chrono::system_clock::now();
                cout << MA_KHACH_MAU << " đã hủy " << quanLy.demLanHuyTrongKy(MA_KHACH_MAU, luc)
                     << "/2 đơn trong 7 ngày. "
                     << (quanLy.canhBaoNguongHuy(MA_KHACH_MAU, luc) ? "Đã đạt ngưỡng.\n" : "Còn dưới ngưỡng.\n");
                continue;
            }
            if (chon.size() != 1 || chon[0] < '2' || chon[0] > '9'){
                cout << "Lựa chọn không hợp lệ.\n";
                continue;
            }
            string ma;
            if (!docDong("Mã đơn: ", ma)){
                break;
            }
            const auto* don = quanLy.timDon(ma);
            if (chon == "6"){
                if (!guiHuy(quanLy, ma, thuTuYeuCau)){
                    break;
                }
                continue;
            }
            if (!don){
                cout << "Không tìm thấy đơn hàng.\n";
                continue;
            }
            auto pt = dsMaDon.at(ma);
            if (chon == "2"){
                inThongTinDon(*don);
            } else if (chon == "3"){
                inKetQua(quanLy.xacNhanDon(ma, true));
            } else if (chon == "4"){
                inKetQua(pt != PhuongThucThanhToan::COD && quanLy.ghiNhanThuTien(taoBanTinThu(*don, pt)));
            } else if (chon == "5"){
                if (!xuLyVanHanh(quanLy, *don, pt)){
                    break;
                }
            } else if (chon == "7"){
                if (!nhanKetQuaHoan(quanLy, *don)){
                    break;
                }
            } else if (chon == "8"){
                inKetQua(quanLy.thuLaiYeuCauHoan(ma));
            } else if (chon == "9"){
                inKetQua(quanLy.ghiNhanHoanKho(ma));
            }
        } catch (const exception& loi){
            cout << "Không thể xử lý: " << loi.what() << '\n';
        }
    }
    return tep.is_open() ? chayDuLieuNhom(tep, quanLy, dsMaDon) : 0;
}
