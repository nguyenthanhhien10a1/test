#include "donhang/DonHangService.h"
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
#include <windows.h>
#include <conio.h>
#include <iostream>
#include <iomanip>
#include <memory>
#include <string>
#include <vector>

static void duongKe()   { std::cout << "======================================================================\n"; }
static void gachNgang() { std::cout << "----------------------------------------------------------------------\n"; }
static void tieuDePhan(const std::string& s) { duongKe(); std::cout << ">> " << s << "\n"; duongKe(); }
static void heThong(const std::string& s)   { std::cout << "[System] " << s << "\n"; }
static long long tien(double x) { return (long long)x; }

static const char* tenTT(TrangThaiDonHang tt) {
    switch (tt) {
        case TrangThaiDonHang::CHO_XAC_NHAN:  return "Cho xac nhan";
        case TrangThaiDonHang::CHO_DONG_GOI:  return "Cho dong goi";
        case TrangThaiDonHang::DANG_DONG_GOI: return "Dang dong goi";
        case TrangThaiDonHang::DA_DONG_GOI:   return "Da dong goi";
        case TrangThaiDonHang::DANG_GIAO:     return "Dang giao";
        case TrangThaiDonHang::DA_GIAO:       return "Da giao";
        case TrangThaiDonHang::DA_HUY:        return "Da huy";
    }
    return "?";
}
static std::string tomTatHang(DonHang* d) {
    std::string s;
    for (auto& ct : d->getChiTiet()) s += ct.getTenSP() + " x" + std::to_string(ct.getSoLuong()) + ", ";
    return s;
}

int main() {
    SetConsoleOutputCP(CP_UTF8); SetConsoleCP(CP_UTF8);

    // ---------- khởi tạo dữ liệu & nhân sự ----------
    IDonHangService* ds = new DonHangService();
    Ngay homNay = Ngay::homNay();
    ds->themDon(std::make_unique<DonHang>("DH01", homNay.congNgay(-1), homNay.congNgay(2),
        std::vector<ChiTietDonHang>{ ChiTietDonHang("SP01","Áo thun",2,150000), ChiTietDonHang("SP02","Ly thủy tinh",1,220000) }));
    ds->themDon(std::make_unique<DonHang>("DH02", homNay.congNgay(-2), homNay.congNgay(3),
        std::vector<ChiTietDonHang>{ ChiTietDonHang("SP03","Nồi cơm điện",1,890000) }));
    ds->themDon(std::make_unique<DonHang>("DH03", homNay.congNgay(-6), homNay.congNgay(-2),
        std::vector<ChiTietDonHang>{ ChiTietDonHang("SP01","Áo thun",3,150000), ChiTietDonHang("SP04","Dép quai",2,90000) }));
    ds->themDon(std::make_unique<DonHang>("DH04", homNay.congNgay(-1), homNay.congNgay(1),
        std::vector<ChiTietDonHang>{ ChiTietDonHang("SP05","Bình hoa",1,300000) }));
    ds->capNhatTrangThai("DH04", TrangThaiDonHang::DA_HUY);

    DongGoiTieuChuan     tieuChuan("NV01","Cường",ds);
    DongGoiHangThoiTrang thoiTrang("NV02","Chi",ds);
    DongGoiHangDeVo      deVo("NV03","An",ds);
    DongGoiHangCongKenh  congKenh("NV04","Bình",ds);
    ShipperHoaToc        hoaToc("NV05","Dũng","59A-12345","Quận 1",ds);
    ShipperTietKiem      tietKiem("NV06","Em","59B-67890","Quận 7",ds);
    GiaoHangNgoaiThanh   ngoaiThanh("NV07","Phong","59C-11111",25,ds);
    GiaoHangLienTinh     lienTinh("NV08","Sang","59D-22222",120,ds);
    Ngay tu = homNay.congNgay(-10), den = homNay;
    ThongKeDoanhThu         tkDT("NV09","Giang",ds,tu,den);
    ThongKeChiPhi           tkCP("NV10","Hậu",ds,tu,den);
    ThongKeSanPham          tkSP("NV11","Hoa",ds,tu,den);
    ThongKeHieuSuatGiaoHang tkHS("NV12","Khoa",ds,tu,den);

    // ---------- banner ----------
    duongKe();
    std::cout << "ĐỒ ÁN OOP: HỆ THỐNG QUẢN LÝ BÁN HÀNG TRỰC TUYẾN\n";
    std::cout << "Ba module: ĐÓNG GÓI - VẬN CHUYỂN - THỐNG KÊ\n";
    std::cout << "Sinh viên thực hiện: Phạm Xuân Huy\n";
    duongKe();

    // ---------- PHẦN 1 ----------
    tieuDePhan("PHẦN 1: KHỞI ĐỘNG HỆ THỐNG (TÍNH ĐÓNG GÓI)");
    heThong("Đang nạp cấu hình kho đơn & nhân sự...");
    heThong("Dữ liệu đơn đóng gói kín: module ngoài chỉ đọc qua getter.");
    heThong("Đổi trạng thái / phí / ngày giao phải gọi IDonHangService.");
    gachNgang();
    std::cout << ">> DỮ LIỆU ĐẦU VÀO (4 đơn, DH04 đã hủy):\n";
    std::cout << "  MA DON   NGAY DAT     HEN GIAO     TONG TIEN (VND)   TRANG THAI\n";
    gachNgang();
    long long tongGiaTri = 0;
    for (DonHang* d : ds->layTatCa()) {
        std::cout << "  " << d->getMaDon() << "     " << d->getNgayDat().chuoi()
                  << "   " << d->getNgayHenGiao().chuoi() << "   " << std::setw(15) << tien(d->getTongTien())
                  << "   " << tenTT(d->getTrangThai()) << "\n";
        tongGiaTri += tien(d->getTongTien());
    }
    gachNgang();
    std::cout << "  TONG CONG gia tri 4 don: " << tongGiaTri << " VND\n";

    // ---------- PHẦN 2 ----------
    tieuDePhan("PHẦN 2: NHÂN SỰ & CÔNG VIỆC (TÍNH KẾ THỪA + ĐA HÌNH)");
    std::cout << ">> DANH SÁCH NHÂN SỰ (12 người):\n";
    std::cout << "-- Nhóm ĐÓNG GÓI --\n";
    std::cout << "  Ma NV: NV01 | Ten: Cường | Vai tro: Dong goi tieu chuan\n";
    std::cout << "  Ma NV: NV02 | Ten: Chi   | Vai tro: Dong goi hang thoi trang\n";
    std::cout << "  Ma NV: NV03 | Ten: An    | Vai tro: Dong goi hang de vo\n";
    std::cout << "  Ma NV: NV04 | Ten: Bình  | Vai tro: Dong goi hang cong kenh\n";
    std::cout << "-- Nhóm VẬN CHUYỂN --\n";
    std::cout << "  Ma NV: NV05 | Ten: Dũng  | Vai tro: Shipper hoa toc (Quan 1)\n";
    std::cout << "  Ma NV: NV06 | Ten: Em    | Vai tro: Shipper tiet kiem (Quan 7)\n";
    std::cout << "  Ma NV: NV07 | Ten: Phong | Vai tro: Giao ngoai thanh 25km\n";
    std::cout << "  Ma NV: NV08 | Ten: Sang  | Vai tro: Giao lien tinh 120km\n";
    std::cout << "-- Nhóm THỐNG KÊ --\n";
    std::cout << "  Ma NV: NV09 | Ten: Giang | Vai tro: Thong ke doanh thu\n";
    std::cout << "  Ma NV: NV10 | Ten: Hậu   | Vai tro: Thong ke chi phi\n";
    std::cout << "  Ma NV: NV11 | Ten: Hoa   | Vai tro: Thong ke san pham\n";
    std::cout << "  Ma NV: NV12 | Ten: Khoa  | Vai tro: Thong ke hieu suat giao\n";
    gachNgang();
    std::cout << ">> DEMO ĐA HÌNH: cùng gọi lamViec(), mỗi lớp một việc:\n";
    std::vector<NhanVien*> dsNV = { &deVo, &congKenh, &hoaToc, &lienTinh, &tkDT };
    for (NhanVien* nv : dsNV) { std::cout << "  " << nv->getChucVu() << " -> "; nv->lamViec(); }

    // ---------- PHẦN 3 ----------
    tieuDePhan("PHẦN 3: PHÍ VẬN CHUYỂN (TÍNH ĐA HÌNH)");
    std::cout << "  LOAI SHIP     CACH TINH                            PHI (VND)\n";
    gachNgang();
    std::cout << "  Hoa toc       15000 + 20000                        " << std::setw(10) << tien(hoaToc.tinhPhiVanChuyen()) << "\n";
    std::cout << "  Tiet kiem     15000 - 5000 (san 10000)             " << std::setw(10) << tien(tietKiem.tinhPhiVanChuyen()) << "\n";
    std::cout << "  Lien tinh     20000 + 120km*4000 + 30000           " << std::setw(10) << tien(lienTinh.tinhPhiVanChuyen()) << "\n";
    gachNgang();
    std::cout << "  TONG CONG phi 3 don se giao: "
              << tien(hoaToc.tinhPhiVanChuyen() + tietKiem.tinhPhiVanChuyen() + lienTinh.tinhPhiVanChuyen()) << " VND\n";

    // ---------- PHẦN 4 ----------
    tieuDePhan("PHẦN 4: XỬ LÝ ĐƠN HÀNG (ĐÓNG GÓI -> VẬN CHUYỂN)");
    std::cout << ">> DH01 (" << tomTatHang(ds->layDon("DH01")) << ") hang de vo + ship hoa toc:\n";
    gachNgang();
    deVo.chongSocKyCang(*ds->layDon("DH01"));
    hoaToc.giaoHangGap(*ds->layDon("DH01"));
    std::cout << ">> DH02 (" << tomTatHang(ds->layDon("DH02")) << ") hang cong kenh + ship lien tinh:\n";
    gachNgang();
    congKenh.dongGoiKhoLon(*ds->layDon("DH02"));
    lienTinh.giaoCacTinhThanh(*ds->layDon("DH02"));
    std::cout << ">> DH03 (" << tomTatHang(ds->layDon("DH03")) << ") hang thoi trang + ship tiet kiem (hen cu -> tre):\n";
    gachNgang();
    thoiTrang.dongGoiTuiChongAm(*ds->layDon("DH03"));
    tietKiem.gomDonGiaoCuoiCa(*ds->layDon("DH03"));
    gachNgang();
    heThong("DH04 đã hủy từ đầu nên KHÔNG xử lý.");

    // ---------- PHẦN 5 ----------
    tieuDePhan("PHẦN 5: TRẠNG THÁI CUỐI & ĐÚNG HẠN");
    std::cout << "  MA DON   TRANG THAI        PHI SHIP (VND)   DUNG HAN?\n";
    gachNgang();
    for (DonHang* d : ds->layTatCa()) {
        std::cout << "  " << d->getMaDon() << "     " << std::left << std::setw(16) << tenTT(d->getTrangThai()) << std::right
                  << "   " << std::setw(14) << tien(d->getPhiVanChuyen()) << "   ";
        if (d->getTrangThai() == TrangThaiDonHang::DA_GIAO) std::cout << (d->giaoDungHan() ? "Dung han" : "TRE hen");
        else std::cout << "-";
        std::cout << "\n";
    }

    // ---------- PHẦN 6 ----------
    tieuDePhan("PHẦN 6: THỐNG KÊ BÁO CÁO (TÍNH TRỪU TƯỢNG)");
    std::cout << "  CHI TIEU             CONG THUC                            KET QUA\n";
    gachNgang();
    std::cout << "  Doanh thu            tong tien don DA GIAO trong ky       " << std::setw(10) << tien(tkDT.tinhDoanhThu(tu,den)) << " VND\n";
    std::cout << "  Chi phi van chuyen   tong phi don chua huy trong ky       " << std::setw(10) << tien(tkCP.tinhChiPhiVanChuyen(tu,den)) << " VND\n";
    std::cout << "  Giao dung han        don dung hen / don da giao           " << std::setw(9) << (int)(tkHS.tiLeGiaoDungHan()*100) << " %\n";
    std::cout << "  Don huy              dem trang thai DA HUY                " << std::setw(10) << tkHS.demDonTheoTrangThai(TrangThaiDonHang::DA_HUY) << "\n";
    gachNgang();
    tkSP.xuatBaoCaoSoLuong();
    std::cout << ">> Top bán chạy: ";
    for (auto& s : tkSP.topSanPhamBanChay(3)) std::cout << s << " | ";
    std::cout << "\n";
    IThongKeHeThong& iface = tkHS;
    std::cout << ">> Gọi qua interface IThongKeHeThong: " << iface.layChiTietThongKe() << "\n";

    // ---------- kết thúc ----------
    duongKe();
    std::cout << ">> Đang dọn dẹp bộ nhớ...\n";
    delete ds;
    heThong("Đã giải phóng toàn bộ đơn hàng.");
    duongKe();
    std::cout << "CHƯƠNG TRÌNH ĐÃ HOÀN TẤT! CẢM ƠN THẦY VÀ CÁC BẠN ĐÃ LẮNG NGHE.\n";
    duongKe();
    std::cout << "\nNhan phim bat ky de thoat...";
    _getch();
    return 0;
}