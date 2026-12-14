#ifndef DONG_BO_GIO_HANG_H
#define DONG_BO_GIO_HANG_H

#include "ChiTietGioHang.h"
#include "KetNoiGioHang.h"

using namespace std;

// enum class biểu diễn các trạng thái của lần gửi giỏ gần nhất.
enum class TrangThaiDongBo { ChuaGui, DangGui, ThanhCong, ThatBai };

class DongBoGioHang {
private:
    TrangThaiDongBo trangThaiDongBo = TrangThaiDongBo::ChuaGui;

public:
    // Tạo bản sao dữ liệu giỏ để truyền qua giao diện của mô-đun đặt hàng.
    DuLieuDatHangTuGio taoDuLieuDatHang(const string& maGio, const string& maKhach,
                                      const DanhSachChiTietGioHang& danhSach, double tongTien) const;
    void guiSangModule4(const DuLieuDatHangTuGio& duLieu, const TaoDonTuGioHang& taoDon);
    bool kiemTraKetQua() const;
    // Getter trạng thái, không cho nơi gọi tự gán thuộc tính private.
    TrangThaiDongBo getTrangThaiDongBo() const;
};

#endif
