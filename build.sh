#!/usr/bin/env bash
set -eu
cd "$(dirname "$0")"

# Chỉ biên dịch main chung. Người 1 và 2 đã định nghĩa lớp trong các tệp được include.
nguon=(main.cpp)
m5="Module_5/OOP Do an module 5"
if [[ -f Module_1/KhachHang.cpp ]]; then
    nguon+=(GhepNhom/QuanLyPhanQuyen.cpp)
    if [[ -f Module_2/KhoHang.h ]]; then
        nguon+=(GhepNhom/MenuSanPham.cpp)
        if [[ -f Module_3/GioHang.h ]]; then
            nguon+=(GhepNhom/MenuGioHang.cpp)
            for tep in Module_3/*.cpp; do
                if [[ "$tep" != Module_3/main.cpp ]]; then nguon+=("$tep"); fi
            done
            if [[ -f Module_4/TaoDonHang.h ]]; then
                nguon+=(GhepNhom/{DatHang,MenuDonHang}.cpp Module_4/*.cpp)
                if [[ -f "$m5"/donhang/DonHangService.h ]]; then
                    nguon+=(GhepNhom/{VanHanh,MenuVanHanh}.cpp
                            "$m5"/common/{NhanVien,Ngay}.cpp "$m5"/donhang/{DonHang,DonHangService}.cpp
                            "$m5"/donggoi/NhanVienDongGoi.cpp "$m5"/vanchuyen/NhanVienGiaoHang.cpp
                            "$m5"/thongke/*.cpp)
                fi
            fi
        fi
    fi
fi

g++ -std=c++17 -g -Wall -Wextra -Wpedantic -finput-charset=UTF-8 -fexec-charset=UTF-8 \
    -I"$m5" -IGhepNhom "${nguon[@]}" "$@" -o banhang.exe
