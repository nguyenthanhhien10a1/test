#pragma once
#include <string>

class IThongKeHeThong {
public:
    virtual ~IThongKeHeThong() = default;
    virtual std::string layChiTietThongKe() const = 0;
};