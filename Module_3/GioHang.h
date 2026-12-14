#ifndef GIO_HANG_H
#define GIO_HANG_H

#include "BaoMatGioHang.h"
#include "ChiTietGioHang.h"
#include "DongBoGioHang.h"
#include "KetNoiGioHang.h"
#include "KiemTraGioHang.h"
#include "LichSuGioHang.h"

#include <memory>
#include <ctime>
#include <iosfwd>
#include <string>

using namespace std;

// [OOP - TRỪU TƯỢNG] GioHang định nghĩa các thao tác chung cho giỏ cá nhân và giỏ mua ngay.
class GioHang {
private:
    string maGioHang, maKhachHang;
    // Hợp thành: giỏ sở hữu nhiều chi tiết qua vector<unique_ptr<ChiTietGioHang>>.
    DanhSachChiTietGioHang danhSachSanPham;
    TraCuuSanPhamGioHang traCuuSanPham;
    LichSuGioHang lichSu;
    mutable BaoMatGioHang baoMat;
    KiemTraGioHang kiemTra;
    DongBoGioHang dongBo;

    DanhSachChiTietGioHang::iterator timSanPham(const string& ma);
    unique_ptr<ChiTietGioHang> taoChiTiet(const string& ma, int soLuong,
                                         const ChiTietGioHang* chiTietCu) const;
    double congTien() const;
    void tuChoiThaoTac(const char* lyDo) const;

protected:
    // Constructor khởi tạo dữ liệu chung và lưu hàm tra cứu của mô-đun sản phẩm.
    GioHang(const string& maGio, const string& maKhach, TraCuuSanPhamGioHang traCuu);

    bool laChuSoHuu(const QuyenGioHang& quyen) const;
    // Quyền của khách đối với giỏ do mình sở hữu.
    bool coQuyenTruyCap(const QuyenGioHang& quyen) const;
    bool dangGuiDon() const;
    // Chủ giỏ và nhân viên có quyền quản lý đều có thể xem giỏ.
    void kiemTraTruyCap(const QuyenGioHang& quyen) const;
    void kiemTraTrangThaiChinhSua() const;
    void kiemTraThaoTac(const QuyenGioHang& quyen) const;
    static string dinhDangThoiGian(time_t thoiDiem);
    int soDongSanPham() const;
    // [OOP - TRỪU TƯỢNG] Hàm thuần ảo buộc lớp con xác định quy tắc chỉnh sửa.
    virtual const char* lyDoKhongTheChinhSua() const = 0;
    virtual void sauKhiChinhSua() {}
    virtual void kiemTraLoaiGioTruocDatHang(const QuyenGioHang&) const {}
    virtual void sauKhiDatHang();

public:
    // Destructor ảo. Khi hủy giỏ, các unique_ptr tự giải phóng chi tiết mà giỏ sở hữu.
    virtual ~GioHang() = default;

    // Getter mã chủ giỏ.
    const string& getMaKhachHang() const;
    void themSanPham(const QuyenGioHang& quyen, const string& ma, int soLuong);
    void xoaSanPham(const QuyenGioHang& quyen, const string& ma);
    void capNhatSoLuong(const QuyenGioHang& quyen, const string& ma, int soLuong);
    double tinhTongTien(const QuyenGioHang& quyen) const;
    void hienThiGioHang(const QuyenGioHang& quyen) const;
    // Hàm nạp chồng cho lời gọi hienThiGioHang(q, cout) của Module 1.
    void hienThiGioHang(const QuyenGioHang& quyen, ostream& dauRa) const;
    bool kiemTraGioHang(const QuyenGioHang& quyen) const;
    void xoaToanBoGioHang(const QuyenGioHang& quyen);
    bool datHang(const QuyenGioHang& quyen, const TaoDonTuGioHang& taoDon);
    string datHangLayMa(const QuyenGioHang& quyen, const TaoDonTuGioHangCoMa& taoDon);

    void hienThiLichSu(const QuyenGioHang& quyen) const;
    // [OOP - ĐÓNG GÓI] Getter chỉ cho đọc trạng thái của các lớp hỗ trợ sau khi kiểm tra quyền.
    int getSoLanTruyCapBiTuChoi(const QuyenGioHang& quyen) const;
    string getLanKiemTraCuoi(const QuyenGioHang& quyen) const;
    TrangThaiDongBo getTrangThaiDongBo(const QuyenGioHang& quyen) const;
};

#endif
