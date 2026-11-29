#pragma once

#include <chrono>
#include <cstdint>
#include <string>

namespace banhang {

using Tien = std::int64_t;
using Time = std::chrono::system_clock::time_point;

enum class TrangThaiDon {
    ChoXacNhan, DangDongGoi, DongGoiXong, ChoShipper, DangGiao, DaGiao, DaHuy
};
enum class TrangThaiTien { ChuaThu, DaThu, DangHoan, DaHoan, DaHuy };
enum class KetQuaHuy { ChoXuLy, ChapNhan, TuChoi };

struct NguoiNhan {
    std::string hoTen, soDienThoai, diaChi;
};

struct KQThu {
    std::string maDon, maGiaoDich, kenh, taiKhoanNhan;
    Tien soTien;
    bool thanhCong, daXacThuc;
};

struct KQHoan {
    std::string maDon, maGiaoDich, maHoanTien;
    Tien soTien;
    bool thanhCong, daXacThuc;
};

}
