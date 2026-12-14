#pragma once
#include <string>
#include "donhang/TrangThaiDonHang.h"

// Interface C++ = class toàn pure virtual
class IXacNhanTrangThai {
public:
    virtual ~IXacNhanTrangThai() = default;
    virtual void capNhatTrangThai(const std::string& maDon, TrangThaiDonHang tt) = 0;
};