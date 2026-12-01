#pragma once

#include "NhanDonTuGioHang.h"
#include <optional>
#include <utility>

namespace mo_phong {

using namespace std;

using banhang::CauHinhCuaHang;
using banhang::PhuongThucThanhToan;

class DuLieuVanHanhNguoi5 {
private:
    string maDon;
    banhang::TrangThaiDon trangThaiMoi;
    optional<banhang::KQThu> ketQuaThuCOD;

public:
    DuLieuVanHanhNguoi5(string ma, banhang::TrangThaiDon tt,
                       optional<banhang::KQThu> kq = nullopt)
        : maDon(move(ma)), trangThaiMoi(tt), ketQuaThuCOD(move(kq)){}

    const string& getMaDon() const { return maDon; }
    banhang::TrangThaiDon getTrangThaiMoi() const { return trangThaiMoi; }
    const optional<banhang::KQThu>& getKetQuaThuCOD() const { return ketQuaThuCOD; }
};

bool capNhatTuNguoi5(banhang::QuanLyDonHang& quanLy, const DuLieuVanHanhNguoi5& nguon);

}
