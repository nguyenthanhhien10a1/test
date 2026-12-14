#pragma once

#include <chrono>
#include <cstdint>
#include <string>

namespace banhang {

using namespace std;

using Tien = int64_t;
using Time = chrono::system_clock::time_point;

inline bool coNoiDung(const string& chuoi){
    return chuoi.find_first_not_of(" \t\r\n\f\v") != string::npos;
}

enum class TrangThaiDon {
    ChoXacNhan, ChoDongGoi, DangDongGoi, DongGoiXong, ChoShipper, DangGiao, DaGiao, DaHuy
};
enum class TrangThaiTien { ChuaThu, DaThu, DangHoan, DaHoan, DaHuy };
enum class KetQuaHuy { ChoXuLy, ChapNhan, TuChoi };

struct NguoiNhan {
    string hoTen, soDienThoai, diaChi;
};

struct KQThu {
    string maDon, maGiaoDich, kenh, taiKhoanNhan;
    Tien soTien;
    bool thanhCong, daXacThuc;
};

struct KQHoan {
    string maDon, maGiaoDich, maHoanTien;
    Tien soTien;
    bool thanhCong, daXacThuc;
};

}
