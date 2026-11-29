#include "DocDuLieuNhom.h"
#include "ThanhToanCOD.h"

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

DuLieuDatHangNguoi3 nguonMau(PT pt = PT::COD, const string& maKhach = "KH"){
    return {maKhach, NGUOI_NHAN, {{"SP1", "Vở", 2, 15000}, {"SP2", "Bút", 1, 10000}}, pt};
}

string taoDonMau(QuanLyDonHang& ql, PT pt = PT::COD){
    return taoDonTuNguoi3(ql, nguonMau(pt), CUA_HANG);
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
    return {don.getMaDon(), "GD-" + don.getMaDon(), don.getThanhToan().getMaHoanTien(),
            TONG, true, true};
}

void duaDenDangGiao(QuanLyDonHang& ql, const string& ma){
    KIEM_TRA(ql.xacNhanDon(ma, true));
    for (auto tt : {TD::DongGoiXong, TD::ChoShipper, TD::DangGiao}){
        KIEM_TRA(capNhatTuNguoi5(ql, {ma, tt}));
        KIEM_TRA(ql.timDon(ma)->getTrangThai() == tt);
    }
}

void taoDonVaBanChup(){
    auto ql = quanLyMau();
    auto nguon = nguonMau();
    auto ma = taoDonTuNguoi3(ql, nguon, CUA_HANG);
    auto maKhac = taoDonMau(ql, PT::ViDienTu);
    nguon = DuLieuDatHangNguoi3("MOI", {"B", "0901", "Huế"}, {{"SP1", "Tên mới", 1, 1}}, PT::COD);
    const auto* don = ql.timDon(ma);
    KIEM_TRA(don && ma != maKhac);
    KIEM_TRA(don->getMaKhach() == "KH" && don->getNguoiNhan().hoTen == NGUOI_NHAN.hoTen);
    KIEM_TRA(don->getChiTiet().size() == 2 && don->tinhTongTien() == TONG);
    const auto& ct = don->getChiTiet().front();
    KIEM_TRA(ct.getTenSP() == "Vở" && ct.getMaSP() == "SP1" && ct.getSoLuong() == 2);
    KIEM_TRA(ct.getDonGia() == 15000 && ct.tinhThanhTien() == 30000);
    KIEM_TRA(don->getThanhToan().getMaDon() == ma && don->getThanhToan().getSoTien() == TONG);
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
    for (const auto& ds : vector<vector<DongHangNguoi3>>{
            {}, {{"", "Vở", 1, 10}}, {{"SP", "", 1, 10}}, {{"SP", "Vở", 0, 10}},
            {{"SP", "Vở", -1, 10}}, {{"SP", "Vở", 1, -1}}}){
        phaiBaoLoi<invalid_argument>([&]{
            taoDonTuNguoi3(ql, {"KH", NGUOI_NHAN, ds, PT::COD}, CUA_HANG);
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
    KIEM_TRA(ql.timDon("DH-1")->getMaKhach() == "KH");
    KIEM_TRA(taoDonMau(ql) == "DH-2");
}

void xacNhan(){
    auto ql = quanLyMau();
    auto cod = taoDonMau(ql);
    auto online = taoDonMau(ql, PT::ChuyenKhoan);
    KIEM_TRA(!ql.xacNhanDon("SAI", true) && !ql.xacNhanDon(cod, false));
    KIEM_TRA(ql.xacNhanDon(cod, true));
    KIEM_TRA(ql.timDon(cod)->getThanhToan().getTrangThai() == TT::ChuaThu);
    KIEM_TRA(!ql.xacNhanDon(online, true));
    KIEM_TRA(ql.timDon(online)->getTrangThai() == TD::ChoXacNhan);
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
        KIEM_TRA(ql.timDon(ma)->getTrangThai() == tt);
    }
    KIEM_TRA(ql.timDon(donKhac)->getTrangThai() == TD::ChoXacNhan);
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
    KIEM_TRA(ql.timDon(ma)->getThanhToan().getTrangThai() == TT::ChuaThu);
    KIEM_TRA(capNhatTuNguoi5(ql, {ma, TD::DaGiao, phieu}));
    KIEM_TRA(ql.timDon(ma)->getTrangThai() == TD::DaGiao);
    KIEM_TRA(ql.ghiNhanThuTien(phieu) && capNhatTuNguoi5(ql, {ma, TD::DaGiao, phieu}));
    sai = phieu;
    sai.maGiaoDich = "PHIEU-KHAC";
    KIEM_TRA(!ql.ghiNhanThuTien(sai));
    KIEM_TRA(ql.timDon(maKhac)->getThanhToan().getTrangThai() == TT::ChuaThu);
    KIEM_TRA(!ql.ghiNhanHoanTien(hoanMau(*ql.timDon(ma))));
}

void tuDongHuy(){
    auto ql = quanLyMau(1, 7);
    auto ma = taoDonMau(ql);
    auto dangGiao = taoDonMau(ql);
    duaDenDangGiao(ql, dangGiao);
    auto tuChoi = [&](string maYC, string don, string kh, string lyDo, const string& lyDoLuu){
        KIEM_TRA(ql.xuLyYeuCauHuy({maYC, don, kh, lyDo, MOC}, MOC) == Huy::TuChoi);
        KIEM_TRA(ql.timYeuCauHuy(maYC)->getNguyenNhanTuChoi() == lyDoLuu);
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
    KIEM_TRA(ql.timDon(ma)->getTrangThai() == TD::DaHuy);
    KIEM_TRA(ql.timDon(ma)->getThanhToan().getTrangThai() == TT::DaHuy);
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
    KIEM_TRA(ql.timYeuCauHuy("Y")->getMaDon() == ma);
    KIEM_TRA(ql.demLanHuyTrongKy("KH", MOC) == 0);
    KIEM_TRA(ql.demLanHuyTrongKy("KH", hetKy) == 1);
    KIEM_TRA(ql.demLanHuyTrongKy("KH", hetKy + Time::duration(1)) == 0);
    KIEM_TRA(ql.demLanHuyTrongKy("SAI", xuLy) == 0);
    KIEM_TRA(ql.timDon(maKhac)->getTrangThai() == TD::ChoXacNhan);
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
    auto chuaThu = taoDonTuNguoi3(ql, nguonMau(PT::ChuyenKhoan), cauHinh);
    auto daThu = taoDonTuNguoi3(ql, nguonMau(PT::ChuyenKhoan), cauHinh);
    const auto& tt = ql.timDon(daThu)->getThanhToan();
    auto thu = thuMau(daThu, PT::ChuyenKhoan);
    KIEM_TRA(ql.ghiNhanThuTien(thu));
    KIEM_TRA(!ql.ghiNhanHoanTien(hoanMau(*ql.timDon(daThu))));
    KIEM_TRA(ql.xuLyYeuCauHuy({"Y1", chuaThu, "KH", LY_DO, MOC}, MOC) == Huy::ChapNhan);
    KIEM_TRA(ql.timDon(chuaThu)->getThanhToan().getTrangThai() == TT::DaHuy && maDaGui.empty());
    KIEM_TRA(!ql.thuLaiYeuCauHoan(chuaThu));
    YeuCauHuyDon yc("Y2", daThu, "KH", LY_DO, MOC);
    KIEM_TRA(ql.xuLyYeuCauHuy(yc, MOC) == Huy::ChapNhan);
    KIEM_TRA(ql.timDon(daThu)->getTrangThai() == TD::DaHuy);
    KIEM_TRA(tt.getTrangThai() == TT::DaThu && maDaGui.size() == 1);
    auto hoan = hoanMau(*ql.timDon(daThu));
    KIEM_TRA(!ql.ghiNhanHoanTien(hoan)); // Chưa tiếp nhận yêu cầu gửi hoàn.
    KIEM_TRA(ql.xuLyYeuCauHuy(yc, MOC) == Huy::ChapNhan);
    KIEM_TRA(ql.ghiNhanThuTien(thu) && maDaGui.size() == 1);
    KIEM_TRA(ql.thuLaiYeuCauHoan(daThu));
    KIEM_TRA(tt.getTrangThai() == TT::DangHoan && maDaGui.size() == 2 && maDaGui[0] == maDaGui[1]);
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
    KIEM_TRA(tt.getTrangThai() == TT::DangHoan);
    KIEM_TRA(ql.ghiNhanHoanTien(hoan) && ql.ghiNhanHoanTien(hoan));
    KIEM_TRA(ql.ghiNhanThuTien(thu) && ql.thuLaiYeuCauHoan(daThu));
    KIEM_TRA(tt.getTrangThai() == TT::DaHoan && maDaGui.size() == 2);
}

void thuMuon(){
    auto ql = quanLyMau();
    auto cauHinh = CUA_HANG;
    int lanGui = 0;
    cauHinh.guiHoanVi = [&](const string&, const string&, Tien){
        ++lanGui;
        return true;
    };
    auto ma = taoDonTuNguoi3(ql, nguonMau(PT::ViDienTu), cauHinh);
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
    KIEM_TRA(don->getTrangThai() == TD::DaHuy && !ql.xacNhanDon(ma, true));
    KIEM_TRA(don->getThanhToan().getTrangThai() == TT::DangHoan);
    KIEM_TRA(ql.ghiNhanHoanTien(hoanMau(*don)));
    KIEM_TRA(don->getThanhToan().getTrangThai() == TT::DaHoan && lanGui == 1);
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
    KIEM_TRA(ql.timDon(cod2)->getTrangThai() == TD::DangGiao);
    KIEM_TRA(ql.timDon(cod2)->getThanhToan().getTrangThai() == TT::ChuaThu);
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
    KIEM_TRA(ql.timDon(online2)->getThanhToan().getTrangThai() == TT::ChuaThu);
}

void docFileMau(){
    ifstream tep("data/ban_tin_nhom.txt");
    KIEM_TRA(tep.is_open());
    QuanLyDonHang ql(QuyDinhHuyDon(2, 7, {LY_DO, "Thay đổi nhu cầu"}));
    ostringstream loi;
    const auto kq = docDuLieuNhom(tep, ql, {"NH_MAU", "TK_MAU", "VI_MAU", "TAI_KHOAN_VI_MAU"}, MOC, loi);
    KIEM_TRA(kq.soDongHopLe == 18 && kq.soDongLoi == 0 && !kq.loiDoc && loi.str().empty());
    KIEM_TRA(kq.maDon.size() == 3);
    const auto* cod = ql.timDon(kq.maDon.at("GH-COD"));
    const auto* ck = ql.timDon(kq.maDon.at("GH-CK"));
    const auto* vi = ql.timDon(kq.maDon.at("GH-VI"));
    KIEM_TRA(cod->getChiTiet().size() == 2 && cod->tinhTongTien() == TONG);
    KIEM_TRA(cod->getNguoiNhan().soDienThoai == "0900000001");
    KIEM_TRA(cod->getTrangThai() == TD::DaGiao && cod->getThanhToan().getTrangThai() == TT::DaThu);
    KIEM_TRA(ck->getTrangThai() == TD::DaHuy && ck->getThanhToan().getTrangThai() == TT::DaHoan);
    KIEM_TRA(!ck->canHoanKho() && ql.demLanHuyTrongKy("KH-02", MOC) == 1);
    KIEM_TRA(vi->getTrangThai() == TD::DaHuy && vi->getThanhToan().getTrangThai() == TT::DangHoan);
}

void duLieuNgoaiSaiVaPhucHoi(){
    istringstream tep(
        "\xEF\xBB\xBF" "# Dữ liệu CRLF có BOM\r\n"
        "\r\n"
        "NGUOI5|C1|DaGiao\r\n"
        "NGUOI3|C1|KH|A|0901|Huế|COD|SP1|Vở|2|15000|SP2|Bút|1|\r\n"
        "NGUOI3|C1|KH|A|0901|Huế|COD|SP1|Vở|2147483648|1\r\n"
        "NGUOI3|C1|KH|A|0901|Huế|COD|SP1|Vở|1|9223372036854775808\r\n"
        "NGUOI3|C1|KH|A|0901|Huế|COD|SP1|Vở|2|9223372036854775807\r\n"
        "NGUOI3| C1 |KH|A|0901|Huế|COD|SP1|Vở|2|15000\r\n"
        "NGUOI3|C1|KH|B|0902|Huế|COD|SP1|Vở|1|1\r\n"
        "KHO|C1|true\r\n"
        "KHO|C1|1\r\n"
        "NGUOI5|C1|DaGiao|PT-1|30000|1|1\r\n"
        "NGUOI5|C1|DongGoiXong\r\n"
        "NGUOI5|C1|ChoShipper\r\n"
        "NGUOI5|C1|DangGiao\r\n"
        "NGUOI5|C1|DaGiao|PT-1|30000x|1|1\r\n"
        "NGUOI5|C1|DaGiao|PT-1|29999|1|1\r\n"
        "NGUOI5|C1|DaGiao|PT-1|30000|1|1\r\n"
        "NGUOI5|C1|DaGiao|PT-1|30000|1|1");
    auto ql = quanLyMau();
    ostringstream loi;
    auto kq = docDuLieuNhom(tep, ql, CUA_HANG, MOC, loi);
    KIEM_TRA(kq.soDongHopLe == 7 && kq.soDongLoi == 10 && !kq.loiDoc);
    KIEM_TRA(loi.str().find("Dòng 3: ") != string::npos);
    KIEM_TRA(loi.str().find("Dòng 9: Trùng mã") != string::npos);
    KIEM_TRA(loi.str().find("Dòng 16: ") != string::npos);
    KIEM_TRA(kq.maDon.size() == 1);
    const auto* don = ql.timDon(kq.maDon.at("C1"));
    KIEM_TRA(don->getTrangThai() == TD::DaGiao && don->getThanhToan().getTrangThai() == TT::DaThu);
    KIEM_TRA(don->getNguoiNhan().hoTen == "A" && don->tinhTongTien() == 30000);

    istringstream hong;
    hong.setstate(ios::badbit);
    auto kqHong = docDuLieuNhom(hong, ql, CUA_HANG, MOC, loi);
    KIEM_TRA(kqHong.loiDoc && kqHong.maDon.empty());
}

void duLieuNhieuDon(){
    constexpr int SO_DON = 1000;
    ostringstream duLieu;
    for (int i = 0; i < SO_DON; ++i){
        string ma = "GH-" + to_string(i);
        duLieu << "NGUOI3|" << ma << "|KH|A|0901|Huế|COD|SP1|Vở|1|15000\n"
               << "KHO|" << ma << "|1\n"
               << "NGUOI5|" << ma << "|DongGoiXong\n"
               << "NGUOI5|" << ma << "|ChoShipper\n"
               << "NGUOI5|" << ma << "|DangGiao\n"
               << "NGUOI5|" << ma << "|DaGiao|PT-" << i << "|15000|1|1\n"
               << "NGUOI5|" << ma << "|DaGiao|PT-" << i << "|15000|1|1\n";
    }
    istringstream tep(duLieu.str());
    ostringstream loi;
    auto ql = quanLyMau();
    auto kq = docDuLieuNhom(tep, ql, CUA_HANG, MOC, loi);
    KIEM_TRA(kq.maDon.size() == SO_DON);
    KIEM_TRA(kq.soDongHopLe == 7 * SO_DON && kq.soDongLoi == 0 && !kq.loiDoc);
    for (const auto& muc : kq.maDon){
        const auto* don = ql.timDon(muc.second);
        KIEM_TRA(don->getTrangThai() == TD::DaGiao && don->getThanhToan().getTrangThai() == TT::DaThu);
    }
}

}

int main(){
    const pair<const char*, void(*)()> dsThu[] = {
        {"Tạo đơn từ getter và giữ bản chụp", taoDonVaBanChup},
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
        {"Xử lý 1000 đơn và 7000 bản tin", duLieuNhieuDon}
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
