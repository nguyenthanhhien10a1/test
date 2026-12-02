#include "DocDuLieuNhom.h"
#include "GioHangCaNhan.h"
#include "GioHangMuaNgay.h"
#include "NhanDonTuGioHang.h"
#include "ThanhToanCOD.h"

#include <cmath>

#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>

using namespace std;
using namespace banhang;
using namespace mo_phong;

namespace {

#define KIEM_TRA(dieuKien) do { \
    if (!(dieuKien)) throw runtime_error("Dòng " + to_string(__LINE__) + ": " #dieuKien); \
} while (false)

using PT = PhuongThucThanhToan;
using TD = TrangThaiDon;
using TT = TrangThaiTien;
using Huy = KetQuaHuy;

const NguoiNhan NGUOI_NHAN{"Nguyễn Văn A", "+84 912 345 678", "TP. Hồ Chí Minh"};
const Time MOC = Time{} + chrono::hours(24 * 30);
const string LY_DO = "Đặt nhầm";
const CauHinhCuaHang CUA_HANG{"NH_MAU", "TK_MAU", "VI_MAU", "TK_VI_MAU"};
constexpr Tien TONG = 40000;

template <typename LoaiLoi, typename PhepThu>
void phaiBaoLoi(PhepThu thu){
    try {
        thu();
    } catch (const LoaiLoi&){
        return;
    }
    throw runtime_error("Thiếu ngoại lệ mong đợi");
}

QuanLyDonHang quanLyMau(int gioiHan = 2, int soNgay = 7){
    return QuanLyDonHang(QuyDinhHuyDon(gioiHan, soNgay, {LY_DO}));
}

DuLieuDatHangTuGio nguonMau(){
    return {"GH", "KH", {{"SP1", "Vở", 2, 15000}, {"SP2", "Bút", 1, 10000}}, 40000};
}

string taoDonMau(QuanLyDonHang& ql, PT pt = PT::COD){
    return taoDonTuNguoi3(ql, nguonMau(), NGUOI_NHAN, pt, CUA_HANG);
}

KQThu thuMau(const string& ma, PT pt = PT::COD){
    if (pt == PT::ChuyenKhoan){
        return {ma, "GD-" + ma, "CHUYEN_KHOAN:NH_MAU", "TK_MAU", TONG, true, true};
    }
    if (pt == PT::ViDienTu){
        return {ma, "GD-" + ma, "VI_DIEN_TU:VI_MAU", "TK_VI_MAU", TONG, true, true};
    }
    return {ma, "PT-" + ma, "COD", "", TONG, true, true};
}

KQHoan hoanMau(const DonHang& don){
    return {don.getmadon(), "GD-" + don.getmadon(), don.getthanhtoan().getmahoantien(),
            TONG, true, true};
}

void duaDenDangGiao(QuanLyDonHang& ql, const string& ma){
    KIEM_TRA(ql.xacNhanDon(ma, true));
    for (auto tt : {TD::DongGoiXong, TD::ChoShipper, TD::DangGiao}){
        KIEM_TRA(capNhatTuNguoi5(ql, {ma, tt}));
        KIEM_TRA(ql.timDon(ma)->gettrangthai() == tt);
    }
}

void taoDonVaBanChup(){
    auto ql = quanLyMau();
    auto nguon = nguonMau();
    auto ma = taoDonTuNguoi3(ql, nguon, NGUOI_NHAN, PT::COD, CUA_HANG);
    auto maKhac = taoDonMau(ql, PT::ViDienTu);
    nguon = {"GH-MOI", "MOI", {{"SP1", "Tên mới", 1, 1}}, 1};
    const auto* don = ql.timDon(ma);
    KIEM_TRA(don && ma != maKhac);
    KIEM_TRA(don->getmakhach() == "KH" && don->getnguoinhan().hoTen == NGUOI_NHAN.hoTen);
    KIEM_TRA(don->getchitiet().size() == 2 && don->tinhTongTien() == TONG);
    const auto& ct = don->getchitiet().front();
    KIEM_TRA(ct.gettensp() == "Vở" && ct.getmasp() == "SP1" && ct.getsoluong() == 2);
    KIEM_TRA(ct.getdongia() == 15000 && ct.tinhThanhTien() == 30000);
    KIEM_TRA(don->getthanhtoan().getmadon() == ma && don->getthanhtoan().getsotien() == TONG);
}

void ketNoiHaiLoaiGioHang(){
    auto ql = quanLyMau();
    QuyenGioHang quyen{"KH-03", true};
    int tonKho = 10;
    auto danhMuc = [&](const string& maSanPham, ThongTinSanPhamGioHang& sanPham){
        if (maSanPham == "SP1"){
            sanPham = {"Vở", 15000, tonKho, 0};
        } else if (maSanPham == "SP2"){
            sanPham = {"Bút", 10000, tonKho, 1};
        } else {
            return false;
        }
        return true;
    };
    GioHangCaNhan gio("GH-CN", quyen.maKhachHang, danhMuc);
    gio.themSanPham(quyen, "SP1", 1);
    gio.themSanPham(quyen, "SP1", 1);
    gio.themSanPham(quyen, "SP2", 1);
    string maDon;
    NguoiNhan nguoiNhan = NGUOI_NHAN;
    TaoDonTuGioHang nhanDon = [&](const DuLieuDatHangTuGio& duLieu){
        maDon = taoDonTuNguoi3(ql, duLieu, nguoiNhan, PT::ChuyenKhoan, CUA_HANG);
        return true;
    };
    phaiBaoLoi<logic_error>([&]{ gio.datHang({"KH-KHAC", true}, nhanDon); });
    tonKho = 0;
    phaiBaoLoi<logic_error>([&]{ gio.datHang(quyen, nhanDon); });
    KIEM_TRA(maDon.empty() && !ql.timDon("DH-1"));
    tonKho = 10;
    nguoiNhan.diaChi.clear();
    phaiBaoLoi<invalid_argument>([&]{ gio.datHang(quyen, nhanDon); });
    KIEM_TRA(maDon.empty() && gio.tinhTongTien(quyen) == TONG);
    nguoiNhan = NGUOI_NHAN;
    KIEM_TRA(gio.datHang(quyen, nhanDon));
    const auto* don = ql.timDon(maDon);
    KIEM_TRA(don && don->getmagiohang() == "GH-CN" && don->getmakhach() == gio.getMaKhachHang());
    KIEM_TRA(gio.tinhTongTien(quyen) == 0 && don->tinhTongTien() == TONG);
    KIEM_TRA(don->getchitiet().size() == 2 && don->getchitiet()[0].getsoluong() == 2);
    KIEM_TRA(don->getchitiet()[1].getmasp() == "SP2" && don->getchitiet()[1].gettensp() == "Bút");
    KIEM_TRA(!ql.xacNhanDon(maDon, true) && ql.ghiNhanThuTien(thuMau(maDon, PT::ChuyenKhoan)));
    KIEM_TRA(ql.xacNhanDon(maDon, true));

    GioHangMuaNgay muaNgay("GH-MN", quyen.maKhachHang, danhMuc);
    muaNgay.themSanPham(quyen, "SP2", 1);
    KIEM_TRA(muaNgay.xacNhanMuaNgay(quyen, nhanDon));
    const auto* donMuaNgay = ql.timDon(maDon);
    KIEM_TRA(donMuaNgay && donMuaNgay != don && donMuaNgay->getmagiohang() == "GH-MN");
    KIEM_TRA(donMuaNgay->tinhTongTien() == 10000);
    phaiBaoLoi<logic_error>([&]{ muaNgay.xacNhanMuaNgay(quyen, nhanDon); });
}

void doiChieuTienTuGio(){
    auto ql = quanLyMau();
    auto nguon = nguonMau();
    auto nhan = [&]{ return taoDonTuNguoi3(ql, nguon, NGUOI_NHAN, PT::COD, CUA_HANG); };
    for (double gia : {1.5, -1.0, numeric_limits<double>::infinity(),
                       numeric_limits<double>::quiet_NaN()}){
        nguon.chiTiet[0].donGia = gia;
        phaiBaoLoi<invalid_argument>(nhan);
    }
    nguon.chiTiet[0].donGia = ldexp(1.0, 63);
    phaiBaoLoi<overflow_error>(nhan);
    nguon = nguonMau();
    nguon.tongTien = TONG - 1;
    phaiBaoLoi<invalid_argument>(nhan);
    nguon.tongTien = numeric_limits<double>::infinity();
    phaiBaoLoi<invalid_argument>(nhan);
    nguon = {"GH", "KH", {{"A", "Sản phẩm A", 1, ldexp(1.0, 53)}, {"B", "B", 1, 1}},
             ldexp(1.0, 53)};
    phaiBaoLoi<invalid_argument>(nhan);
    KIEM_TRA(!ql.timDon("DH-1"));
    nguon = {"GH", "KH", {{"SP", "Sản phẩm tặng", 1, 0}}, 0};
    KIEM_TRA(ql.timDon(nhan())->tinhTongTien() == 0);
}

void dauVaoVaTranTien(){
    auto ql = quanLyMau();
    const DSCT ct{{"SP", "Vở", 1, 10}};
    auto tao = [&](string ma, string khach, NguoiNhan nh){
        return DonHang(ma, khach, nh, ct, make_unique<ThanhToanCOD>(ma, 10));
    };
    phaiBaoLoi<invalid_argument>([&]{ tao("", "KH", NGUOI_NHAN); });
    phaiBaoLoi<invalid_argument>([&]{ tao("DH", " ", NGUOI_NHAN); });
    phaiBaoLoi<invalid_argument>([&]{ tao("DH", "KH", {" ", "0901", "Huế"}); });
    phaiBaoLoi<invalid_argument>([&]{ tao("DH", "KH", {"A", "abc", "Huế"}); });
    phaiBaoLoi<invalid_argument>([&]{ tao("DH", "KH", {"A", "abc1", "Huế"}); });
    phaiBaoLoi<invalid_argument>([&]{ tao("DH", "KH", {"A", "0901", ""}); });
    for (const auto& ds : vector<vector<DongDatHangTuGio>>{
            {}, {{"", "Vở", 1, 10}}, {{"SP", "", 1, 10}}, {{"SP", "Vở", 0, 10}},
            {{"SP", "Vở", -1, 10}}, {{"SP", "Vở", 1, -1}}}){
        phaiBaoLoi<invalid_argument>([&]{
            taoDonTuNguoi3(ql, {"GH", "KH", ds, 0}, NGUOI_NHAN, PT::COD, CUA_HANG);
        });
    }
    phaiBaoLoi<invalid_argument>([&]{ DonHang("DH", "KH", NGUOI_NHAN, ct, nullptr); });
    phaiBaoLoi<invalid_argument>([&]{
        DonHang("DH", "KH", NGUOI_NHAN, ct, make_unique<ThanhToanCOD>("SAI", 10));
    });
    phaiBaoLoi<invalid_argument>([&]{
        DonHang("DH", "KH", NGUOI_NHAN, ct, make_unique<ThanhToanCOD>("DH", 11));
    });
    Tien lonNhat = numeric_limits<Tien>::max();
    phaiBaoLoi<overflow_error>([&]{ ChiTietDonHang("SP", "Vở", 2, lonNhat).tinhThanhTien(); });
    phaiBaoLoi<overflow_error>([&]{
        tinhTongChiTiet({{"SP1", "Vở", 1, lonNhat}, {"SP2", "Bút", 1, 1}});
    });
    KIEM_TRA(tinhTongChiTiet({{"SP1", "Vở", 1, lonNhat}, {"SP2", "Bút", 1, 0}}) == lonNhat);
    DonHang don = tao("DH-1", "KH", NGUOI_NHAN);
    KIEM_TRA(ql.taoDon(move(don)));
    KIEM_TRA(!ql.taoDon(move(don)));
    KIEM_TRA(!ql.taoDon(tao("DH-1", "KH-KHAC", NGUOI_NHAN)));
    KIEM_TRA(ql.timDon("DH-1")->getmakhach() == "KH");
    KIEM_TRA(taoDonMau(ql) == "DH-2");
}

void xacNhan(){
    auto ql = quanLyMau();
    auto cod = taoDonMau(ql);
    auto online = taoDonMau(ql, PT::ChuyenKhoan);
    KIEM_TRA(!ql.xacNhanDon("SAI", true) && !ql.xacNhanDon(cod, false));
    KIEM_TRA(ql.xacNhanDon(cod, true));
    KIEM_TRA(ql.timDon(cod)->getthanhtoan().gettrangthai() == TT::ChuaThu);
    KIEM_TRA(!ql.xacNhanDon(online, true));
    KIEM_TRA(ql.timDon(online)->gettrangthai() == TD::ChoXacNhan);
    const auto dung = thuMau(online, PT::ChuyenKhoan);
    auto sai = dung;
    sai.daXacThuc = false;
    KIEM_TRA(!ql.ghiNhanThuTien(sai));
    sai = dung;
    sai.thanhCong = false;
    KIEM_TRA(!ql.ghiNhanThuTien(sai));
    sai = dung;
    sai.maGiaoDich.clear();
    KIEM_TRA(!ql.ghiNhanThuTien(sai));
    sai = dung;
    sai.soTien++;
    KIEM_TRA(!ql.ghiNhanThuTien(sai));
    sai = dung;
    sai.kenh = "CHUYEN_KHOAN:SAI";
    KIEM_TRA(!ql.ghiNhanThuTien(sai));
    sai = dung;
    sai.taiKhoanNhan = "SAI";
    KIEM_TRA(!ql.ghiNhanThuTien(sai));
    KIEM_TRA(!ql.xacNhanDon(online, false));
    KIEM_TRA(ql.ghiNhanThuTien(dung));
    KIEM_TRA(ql.xacNhanDon(online, false)); // Dùng kết quả giữ kho đã ghi trước đó.
    KIEM_TRA(!ql.xacNhanDon(online, true));
}

void vanHanh(){
    auto ql = quanLyMau();
    auto ma = taoDonMau(ql, PT::ViDienTu);
    auto donKhac = taoDonMau(ql);
    KIEM_TRA(!capNhatTuNguoi5(ql, {"SAI", TD::DongGoiXong}));
    KIEM_TRA(!capNhatTuNguoi5(ql, {ma, TD::DangDongGoi}));
    KIEM_TRA(!capNhatTuNguoi5(ql, {ma, TD::DaHuy}));
    KIEM_TRA(ql.ghiNhanThuTien(thuMau(ma, PT::ViDienTu)));
    KIEM_TRA(ql.xacNhanDon(ma, true));
    KIEM_TRA(!capNhatTuNguoi5(ql, {ma, TD::ChoShipper}));
    for (auto tt : {TD::DongGoiXong, TD::ChoShipper, TD::DangGiao, TD::DaGiao}){
        KIEM_TRA(capNhatTuNguoi5(ql, {ma, tt}));
        KIEM_TRA(capNhatTuNguoi5(ql, {ma, tt}));
        KIEM_TRA(ql.timDon(ma)->gettrangthai() == tt);
    }
    KIEM_TRA(ql.timDon(donKhac)->gettrangthai() == TD::ChoXacNhan);
    KIEM_TRA(!capNhatTuNguoi5(ql, {ma, TD::DangGiao}));
    KIEM_TRA(ql.xuLyYeuCauHuy({"Y", donKhac, "KH", LY_DO, MOC}, MOC) == Huy::ChapNhan);
    KIEM_TRA(!capNhatTuNguoi5(ql, {donKhac, TD::DangDongGoi}));
    KIEM_TRA(!ql.xacNhanDon(donKhac, true));
}

void thuCOD(){
    auto ql = quanLyMau();
    auto ma = taoDonMau(ql);
    auto maKhac = taoDonMau(ql);
    const auto phieu = thuMau(ma);
    KIEM_TRA(!ql.ghiNhanThuTien(phieu));
    duaDenDangGiao(ql, ma);
    duaDenDangGiao(ql, maKhac);
    KIEM_TRA(!capNhatTuNguoi5(ql, {ma, TD::DaGiao}));
    KIEM_TRA(!capNhatTuNguoi5(ql, {maKhac, TD::DaGiao, phieu}));
    KIEM_TRA(!capNhatTuNguoi5(ql, {ma, TD::ChoShipper, phieu}));
    KIEM_TRA(!ql.ghiNhanThuTien(thuMau(ma, PT::ChuyenKhoan)));
    auto sai = phieu;
    sai.maGiaoDich = " ";
    KIEM_TRA(!capNhatTuNguoi5(ql, {ma, TD::DaGiao, sai}));
    sai = phieu;
    sai.soTien--;
    KIEM_TRA(!capNhatTuNguoi5(ql, {ma, TD::DaGiao, sai}));
    KIEM_TRA(ql.timDon(ma)->getthanhtoan().gettrangthai() == TT::ChuaThu);
    KIEM_TRA(capNhatTuNguoi5(ql, {ma, TD::DaGiao, phieu}));
    KIEM_TRA(ql.timDon(ma)->gettrangthai() == TD::DaGiao);
    KIEM_TRA(ql.ghiNhanThuTien(phieu) && capNhatTuNguoi5(ql, {ma, TD::DaGiao, phieu}));
    sai = phieu;
    sai.maGiaoDich = "PHIEU-KHAC";
    KIEM_TRA(!ql.ghiNhanThuTien(sai));
    KIEM_TRA(ql.timDon(maKhac)->getthanhtoan().gettrangthai() == TT::ChuaThu);
    KIEM_TRA(!ql.ghiNhanHoanTien(hoanMau(*ql.timDon(ma))));
}

void tuDongHuy(){
    auto ql = quanLyMau(1, 7);
    auto ma = taoDonMau(ql);
    auto dangGiao = taoDonMau(ql);
    duaDenDangGiao(ql, dangGiao);
    auto tuChoi = [&](string maYC, string don, string kh, string lyDo, const string& lyDoLuu){
        KIEM_TRA(ql.xuLyYeuCauHuy({maYC, don, kh, lyDo, MOC}, MOC) == Huy::TuChoi);
        KIEM_TRA(ql.timYeuCauHuy(maYC)->getnguyennhantuchoi() == lyDoLuu);
    };
    tuChoi("Y1", "SAI", "KH", LY_DO, "Không tìm thấy đơn hàng");
    tuChoi("Y2", ma, "SAI", LY_DO, "Khách không sở hữu đơn hàng");
    tuChoi("Y3", ma, "KH", "Tự nhập", "Lý do hủy không hợp lệ");
    tuChoi("Y4", dangGiao, "KH", LY_DO, "Trạng thái đơn không cho phép hủy");
    KIEM_TRA(ql.demLanHuyTrongKy("KH", MOC) == 0);
    KIEM_TRA(ql.xacNhanDon(ma, true));
    KIEM_TRA(capNhatTuNguoi5(ql, {ma, TD::DongGoiXong}));
    KIEM_TRA(capNhatTuNguoi5(ql, {ma, TD::ChoShipper}));
    KIEM_TRA(ql.xuLyYeuCauHuy({"Y5", ma, "KH", LY_DO, MOC}, MOC) == Huy::ChapNhan);
    KIEM_TRA(ql.timDon(ma)->gettrangthai() == TD::DaHuy);
    KIEM_TRA(ql.timDon(ma)->getthanhtoan().gettrangthai() == TT::DaHuy);
    KIEM_TRA(ql.canhBaoNguongHuy("KH", MOC));
    tuChoi("Y6", taoDonMau(ql), "KH", LY_DO, "Đã đạt ngưỡng hủy trong kỳ");
}

void cuaSoVaGuiLai(){
    auto ql = quanLyMau(1, 2);
    auto ma = taoDonMau(ql);
    auto maKhac = taoDonMau(ql);
    Time xuLy = MOC + chrono::hours(4);
    Time hetKy = xuLy + chrono::hours(48);
    YeuCauHuyDon yc("Y", ma, "KH", LY_DO, MOC);
    KIEM_TRA(ql.xuLyYeuCauHuy(yc, xuLy) == Huy::ChapNhan);
    KIEM_TRA(ql.xuLyYeuCauHuy(yc, hetKy) == Huy::ChapNhan);
    KIEM_TRA(ql.xuLyYeuCauHuy({"Y", maKhac, "KH", LY_DO, MOC}, xuLy) == Huy::TuChoi);
    KIEM_TRA(ql.timYeuCauHuy("Y")->getmadon() == ma);
    KIEM_TRA(ql.demLanHuyTrongKy("KH", MOC) == 0);
    KIEM_TRA(ql.demLanHuyTrongKy("KH", hetKy) == 1);
    KIEM_TRA(ql.demLanHuyTrongKy("KH", hetKy + Time::duration(1)) == 0);
    KIEM_TRA(ql.demLanHuyTrongKy("SAI", xuLy) == 0);
    KIEM_TRA(ql.timDon(maKhac)->gettrangthai() == TD::ChoXacNhan);
    KIEM_TRA(ql.xuLyYeuCauHuy({"Y2", maKhac, "KH", LY_DO, hetKy}, hetKy) == Huy::TuChoi);
    KIEM_TRA(ql.xuLyYeuCauHuy({"Y2", maKhac, "KH", LY_DO, hetKy},
        hetKy + chrono::hours(1)) == Huy::TuChoi);
    KIEM_TRA(ql.xuLyYeuCauHuy({"Y3", maKhac, "KH", LY_DO, hetKy},
        hetKy + chrono::hours(1)) == Huy::ChapNhan);
    KIEM_TRA(ql.demLanHuyTrongKy("KH", hetKy + chrono::hours(1)) == 1);
}

void hoanOnline(){
    auto ql = quanLyMau();
    auto cauHinh = CUA_HANG;
    vector<string> maDaGui;
    cauHinh.guiHoanChuyenKhoan = [&](const string& ma, const string& gd, Tien tien){
        KIEM_TRA(gd == "GD-DH-2" && tien == TONG);
        maDaGui.push_back(ma);
        return maDaGui.size() > 1;
    };
    auto chuaThu = taoDonTuNguoi3(ql, nguonMau(), NGUOI_NHAN, PT::ChuyenKhoan, cauHinh);
    auto daThu = taoDonTuNguoi3(ql, nguonMau(), NGUOI_NHAN, PT::ChuyenKhoan, cauHinh);
    const auto& tt = ql.timDon(daThu)->getthanhtoan();
    auto thu = thuMau(daThu, PT::ChuyenKhoan);
    KIEM_TRA(ql.ghiNhanThuTien(thu));
    KIEM_TRA(!ql.ghiNhanHoanTien(hoanMau(*ql.timDon(daThu))));
    KIEM_TRA(ql.xuLyYeuCauHuy({"Y1", chuaThu, "KH", LY_DO, MOC}, MOC) == Huy::ChapNhan);
    KIEM_TRA(ql.timDon(chuaThu)->getthanhtoan().gettrangthai() == TT::DaHuy && maDaGui.empty());
    KIEM_TRA(!ql.thuLaiYeuCauHoan(chuaThu));
    YeuCauHuyDon yc("Y2", daThu, "KH", LY_DO, MOC);
    KIEM_TRA(ql.xuLyYeuCauHuy(yc, MOC) == Huy::ChapNhan);
    KIEM_TRA(ql.timDon(daThu)->gettrangthai() == TD::DaHuy);
    KIEM_TRA(tt.gettrangthai() == TT::DaThu && maDaGui.size() == 1);
    auto hoan = hoanMau(*ql.timDon(daThu));
    KIEM_TRA(!ql.ghiNhanHoanTien(hoan)); // Chưa tiếp nhận yêu cầu gửi hoàn.
    KIEM_TRA(ql.xuLyYeuCauHuy(yc, MOC) == Huy::ChapNhan);
    KIEM_TRA(ql.ghiNhanThuTien(thu) && maDaGui.size() == 1);
    KIEM_TRA(ql.thuLaiYeuCauHoan(daThu));
    KIEM_TRA(tt.gettrangthai() == TT::DangHoan && maDaGui.size() == 2 && maDaGui[0] == maDaGui[1]);
    auto sai = hoan;
    sai.thanhCong = false;
    KIEM_TRA(!ql.ghiNhanHoanTien(sai));
    sai = hoan;
    sai.daXacThuc = false;
    KIEM_TRA(!ql.ghiNhanHoanTien(sai));
    sai = hoan;
    sai.maDon = chuaThu;
    KIEM_TRA(!ql.ghiNhanHoanTien(sai));
    sai = hoan;
    sai.maHoanTien = "SAI";
    KIEM_TRA(!ql.ghiNhanHoanTien(sai));
    sai = hoan;
    sai.maGiaoDich = "SAI";
    KIEM_TRA(!ql.ghiNhanHoanTien(sai));
    sai = hoan;
    sai.soTien++;
    KIEM_TRA(!ql.ghiNhanHoanTien(sai));
    KIEM_TRA(tt.gettrangthai() == TT::DangHoan);
    KIEM_TRA(ql.ghiNhanHoanTien(hoan) && ql.ghiNhanHoanTien(hoan));
    KIEM_TRA(ql.ghiNhanThuTien(thu) && ql.thuLaiYeuCauHoan(daThu));
    KIEM_TRA(tt.gettrangthai() == TT::DaHoan && maDaGui.size() == 2);
}

void thuMuon(){
    auto ql = quanLyMau();
    auto cauHinh = CUA_HANG;
    int lanGui = 0;
    cauHinh.guiHoanVi = [&](const string&, const string&, Tien){
        ++lanGui;
        return true;
    };
    auto ma = taoDonTuNguoi3(ql, nguonMau(), NGUOI_NHAN, PT::ViDienTu, cauHinh);
    const auto* don = ql.timDon(ma);
    KIEM_TRA(ql.xuLyYeuCauHuy({"Y", ma, "KH", LY_DO, MOC}, MOC) == Huy::ChapNhan);
    auto dung = thuMau(ma, PT::ViDienTu);
    auto sai = dung;
    sai.taiKhoanNhan = "VI_KHAC";
    KIEM_TRA(!ql.ghiNhanThuTien(sai) && lanGui == 0);
    KIEM_TRA(ql.ghiNhanThuTien(dung) && ql.ghiNhanThuTien(dung) && lanGui == 1);
    sai = dung;
    sai.maGiaoDich = "GD-KHAC";
    KIEM_TRA(!ql.ghiNhanThuTien(sai));
    KIEM_TRA(don->gettrangthai() == TD::DaHuy && !ql.xacNhanDon(ma, true));
    KIEM_TRA(don->getthanhtoan().gettrangthai() == TT::DangHoan);
    KIEM_TRA(ql.ghiNhanHoanTien(hoanMau(*don)));
    KIEM_TRA(don->getthanhtoan().gettrangthai() == TT::DaHoan && lanGui == 1);
}

void hoanKho(){
    auto ql = quanLyMau();
    auto coKho = taoDonMau(ql, PT::ChuyenKhoan);
    auto khongKho = taoDonMau(ql);
    KIEM_TRA(!ql.xacNhanDon(coKho, true));
    KIEM_TRA(!ql.xacNhanDon(coKho, false));
    KIEM_TRA(!ql.ghiNhanHoanKho(coKho));
    KIEM_TRA(ql.xuLyYeuCauHuy({"Y1", coKho, "KH", LY_DO, MOC}, MOC) == Huy::ChapNhan);
    KIEM_TRA(ql.timDon(coKho)->canHoanKho());
    KIEM_TRA(ql.xuLyYeuCauHuy({"Y1", coKho, "KH", LY_DO, MOC}, MOC) == Huy::ChapNhan);
    KIEM_TRA(ql.timDon(coKho)->canHoanKho());
    KIEM_TRA(ql.ghiNhanHoanKho(coKho) && !ql.timDon(coKho)->canHoanKho());
    KIEM_TRA(ql.ghiNhanHoanKho(coKho) && !ql.timDon(coKho)->canHoanKho());
    KIEM_TRA(ql.xuLyYeuCauHuy({"Y2", khongKho, "KH", LY_DO, MOC}, MOC) == Huy::ChapNhan);
    KIEM_TRA(!ql.timDon(khongKho)->canHoanKho() && !ql.ghiNhanHoanKho(khongKho));
}

void giaoDichChiThuChoMotDon(){
    auto ql = quanLyMau();
    auto cod1 = taoDonMau(ql);
    auto cod2 = taoDonMau(ql);
    duaDenDangGiao(ql, cod1);
    duaDenDangGiao(ql, cod2);
    auto phieu = thuMau(cod1);
    KIEM_TRA(capNhatTuNguoi5(ql, {cod1, TD::DaGiao, phieu}));
    KIEM_TRA(capNhatTuNguoi5(ql, {cod1, TD::DaGiao, phieu}));
    phieu.maDon = cod2;
    phieu.taiKhoanNhan = "KHAC"; // COD không phân biệt tài khoản nhận.
    KIEM_TRA(!capNhatTuNguoi5(ql, {cod2, TD::DaGiao, phieu}));
    KIEM_TRA(ql.timDon(cod2)->gettrangthai() == TD::DangGiao);
    KIEM_TRA(ql.timDon(cod2)->getthanhtoan().gettrangthai() == TT::ChuaThu);
    KIEM_TRA(capNhatTuNguoi5(ql, {cod2, TD::DaGiao, thuMau(cod2)}));

    auto online1 = taoDonMau(ql, PT::ChuyenKhoan);
    auto online2 = taoDonMau(ql, PT::ChuyenKhoan);
    auto thu = thuMau(online1, PT::ChuyenKhoan);
    auto sai = thu;
    sai.maDon = online2;
    sai.daXacThuc = false;
    KIEM_TRA(!ql.ghiNhanThuTien(sai));
    KIEM_TRA(ql.ghiNhanThuTien(thu));
    sai.daXacThuc = true;
    KIEM_TRA(!ql.ghiNhanThuTien(sai));
    KIEM_TRA(ql.ghiNhanThuTien(thu));
    KIEM_TRA(ql.timDon(online2)->getthanhtoan().gettrangthai() == TT::ChuaThu);
}

void docFileMau(){
    ifstream tep("data/ban_tin_nhom.txt");
    KIEM_TRA(tep.is_open());
    QuanLyDonHang ql(QuyDinhHuyDon(2, 7, {LY_DO, "Thay đổi nhu cầu"}));
    ostringstream loi;
    const QuyenGioHang quyen{"KH-01", true};
    GioHangCaNhan gio("GH-KH-01", quyen.maKhachHang,
        [](const string& ma, ThongTinSanPhamGioHang& sanPham){
            if (ma == "SP1"){
                sanPham = {"Vở", 15000, 10, 0};
                return true;
            }
            if (ma == "SP2"){
                sanPham = {"Bút", 10000, 5, 2};
                return true;
            }
            return false;
        });
    const CauHinhCuaHang cauHinh{"NH_MAU", "TK_MAU", "VI_MAU", "TAI_KHOAN_VI_MAU"};
    auto datHang = [&](PT pt){
        string maDon;
        KIEM_TRA(gio.datHang(quyen, [&](const DuLieuDatHangTuGio& duLieu){
            maDon = taoDonTuNguoi3(ql, duLieu, NGUOI_NHAN, pt, cauHinh);
            return true;
        }));
        return ql.timDon(maDon);
    };
    gio.themSanPham(quyen, "SP1", 2);
    gio.themSanPham(quyen, "SP2", 1);
    const auto* cod = datHang(PT::COD);
    gio.themSanPham(quyen, "SP1", 1);
    const auto* ck = datHang(PT::ChuyenKhoan);
    gio.themSanPham(quyen, "SP2", 1);
    const auto* vi = datHang(PT::ViDienTu);
    KIEM_TRA(cod && ck && vi);

    const auto kq = docDuLieuNhom(tep, ql, MOC, loi);
    KIEM_TRA(kq.soDongHopLe == 15 && kq.soDongLoi == 0 && !kq.loiDoc && loi.str().empty());
    KIEM_TRA(cod->getchitiet().size() == 2 && cod->tinhTongTien() == TONG);
    KIEM_TRA(cod->getnguoinhan().soDienThoai == NGUOI_NHAN.soDienThoai);
    KIEM_TRA(cod->gettrangthai() == TD::DaGiao && cod->getthanhtoan().gettrangthai() == TT::DaThu);
    KIEM_TRA(ck->gettrangthai() == TD::DaHuy && ck->getthanhtoan().gettrangthai() == TT::DaHoan);
    KIEM_TRA(!ck->canHoanKho() && ql.demLanHuyTrongKy("KH-01", MOC) == 2);
    KIEM_TRA(vi->gettrangthai() == TD::DaHuy && vi->getthanhtoan().gettrangthai() == TT::DangHoan);
}

void duLieuNgoaiSaiVaPhucHoi(){
    istringstream tep(
        "\xEF\xBB\xBF" "# Dữ liệu CRLF có BOM\r\n"
        "\r\n"
        "KHO|DH-2|1\r\n"
        "NGUOI3|DH-2|KH|A|0901|Huế|COD|SP1|Vở|2|15000\r\n"
        "NGUOI3|DH-1|KH|A|0901|Huế|COD|SP1|Vở|2|15000\r\n"
        "KHO|DH-1|true\r\n"
        "KHO|DH-1|1\r\n"
        "NGUOI5|DH-1|DaGiao|PT-1|40000|1|1\r\n"
        "NGUOI5| DH-1 |DongGoiXong\r\n"
        "NGUOI5|DH-1|ChoShipper\r\n"
        "NGUOI5|DH-1|DangGiao\r\n"
        "NGUOI5|DH-1|DaGiao|PT-1|40000x|1|1\r\n"
        "NGUOI5|DH-1|DaGiao|PT-1|9223372036854775808|1|1\r\n"
        "NGUOI5|DH-1|DaGiao|PT-1|29999|1|1\r\n"
        "NGUOI5|DH-1|DaGiao|PT-1|40000|1|1\r\n"
        "NGUOI5|DH-1|DaGiao|PT-1|40000|1|1");
    auto ql = quanLyMau();
    string ma = taoDonMau(ql);
    ostringstream loi;
    auto kq = docDuLieuNhom(tep, ql, MOC, loi);
    KIEM_TRA(kq.soDongHopLe == 6 && kq.soDongLoi == 8 && !kq.loiDoc);
    KIEM_TRA(loi.str().find("Dòng 3: Không tìm thấy đơn hàng DH-2") != string::npos);
    KIEM_TRA(loi.str().find("Dòng 5: Loại bản tin không hợp lệ") != string::npos);
    KIEM_TRA(loi.str().find("Dòng 12: ") != string::npos);
    KIEM_TRA(!ql.timDon("DH-2"));
    const auto* don = ql.timDon(ma);
    KIEM_TRA(don->gettrangthai() == TD::DaGiao && don->getthanhtoan().gettrangthai() == TT::DaThu);
    KIEM_TRA(don->getnguoinhan().hoTen == NGUOI_NHAN.hoTen && don->tinhTongTien() == TONG);

    istringstream hong;
    hong.setstate(ios::badbit);
    auto kqHong = docDuLieuNhom(hong, ql, MOC, loi);
    KIEM_TRA(kqHong.loiDoc && kqHong.soDongHopLe == 0);
}

void duLieuNhieuDon(){
    constexpr int SO_DON = 1000;
    auto ql = quanLyMau();
    vector<string> dsMa;
    ostringstream duLieu;
    for (int i = 0; i < SO_DON; ++i){
        string ma = taoDonMau(ql);
        dsMa.push_back(ma);
        duLieu << "KHO|" << ma << "|1\n"
               << "NGUOI5|" << ma << "|DongGoiXong\n"
               << "NGUOI5|" << ma << "|ChoShipper\n"
               << "NGUOI5|" << ma << "|DangGiao\n"
               << "NGUOI5|" << ma << "|DaGiao|PT-" << i << "|" << TONG << "|1|1\n"
               << "NGUOI5|" << ma << "|DaGiao|PT-" << i << "|" << TONG << "|1|1\n";
    }
    istringstream tep(duLieu.str());
    ostringstream loi;
    auto kq = docDuLieuNhom(tep, ql, MOC, loi);
    KIEM_TRA(kq.soDongHopLe == 6 * SO_DON && kq.soDongLoi == 0 && !kq.loiDoc);
    for (const auto& ma : dsMa){
        const auto* don = ql.timDon(ma);
        KIEM_TRA(don->gettrangthai() == TD::DaGiao && don->getthanhtoan().gettrangthai() == TT::DaThu);
    }
}

}

int main(){
    const pair<const char*, void(*)()> dsThu[] = {
        {"Tạo đơn từ dữ liệu giỏ và giữ bản chụp", taoDonVaBanChup},
        {"Đặt hàng từ giỏ cá nhân và giỏ mua ngay của thành viên 3", ketNoiHaiLoaiGioHang},
        {"Chuyển đơn giá và đối chiếu tổng tiền của giỏ", doiChieuTienTuGio},
        {"Từ chối đầu vào sai và tràn tiền", dauVaoVaTranTien},
        {"Xác nhận COD và online", xacNhan},
        {"Chuỗi trạng thái từ người 5", vanHanh},
        {"Thu COD khi giao và xử lý phiếu lặp", thuCOD},
        {"Hủy tự động, quyền, lý do và ngưỡng", tuDongHuy},
        {"Cửa sổ thời gian và yêu cầu hủy lặp", cuaSoVaGuiLai},
        {"Hoàn online, gửi lại và đối soát kết quả", hoanOnline},
        {"Thu online đến muộn sau hủy", thuMuon},
        {"Xác nhận hoàn kho và tin lặp", hoanKho},
        {"Mỗi phiếu thu hoặc giao dịch chỉ thuộc một đơn", giaoDichChiThuChoMotDon},
        {"Đọc file mẫu của nhóm và xử lý 3 phương thức", docFileMau},
        {"Đọc UTF-8 BOM, CRLF và tiếp tục sau dữ liệu lỗi", duLieuNgoaiSaiVaPhucHoi},
        {"Xử lý 1000 đơn và 6000 bản tin sau đặt hàng", duLieuNhieuDon}
    };
    int dat = 0;
    int tong = 0;
    for (const auto& thu : dsThu){
        ++tong;
        try {
            thu.second();
            ++dat;
            cout << "ĐẠT - " << thu.first << '\n';
        } catch (const exception& loi){
            cerr << "LỖI - " << thu.first << " | " << loi.what() << '\n';
        }
    }
    cout << dat << '/' << tong << " nhóm kiểm thử đạt\n";
    return dat == tong ? 0 : 1;
}
