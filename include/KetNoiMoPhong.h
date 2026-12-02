#pragma once

#include "QuanLyDonHang.h"
#include <optional>
#include <utility>

namespace mo_phong {

using namespace std;

class DuLieuVanHanhNguoi5 {
private:
    string maDon;
    banhang::TrangThaiDon trangThaiMoi;
    optional<banhang::KQThu> ketQuaThuCOD;

public:
    DuLieuVanHanhNguoi5(string ma, banhang::TrangThaiDon tt,
                       optional<banhang::KQThu> kq = nullopt)
        : maDon(move(ma)), trangThaiMoi(tt), ketQuaThuCOD(move(kq)){}

    const string& getmadon() const {
        return this->maDon;
    }
    banhang::TrangThaiDon gettrangthaimoi() const {
        return this->trangThaiMoi;
    }
    const optional<banhang::KQThu>& getketquathucod() const {
        return this->ketQuaThuCOD;
    }
};

bool capNhatTuNguoi5(banhang::QuanLyDonHang& quanLy, const DuLieuVanHanhNguoi5& nguon);

}
