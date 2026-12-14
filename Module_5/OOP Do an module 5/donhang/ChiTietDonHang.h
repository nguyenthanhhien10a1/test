#pragma once
#include <string>

// Snapshot lúc đặt: immutable, ĐÓNG GÓI tuyệt đối
class ChiTietDonHang {
    std::string maSP, tenSP;
    int soLuong;
    double donGia;
public:
    ChiTietDonHang(std::string ma, std::string ten, int sl, double gia)
        : maSP(std::move(ma)), tenSP(std::move(ten)), soLuong(sl), donGia(gia) {}
    const std::string& getMaSP()  const { return maSP; }
    const std::string& getTenSP() const { return tenSP; }
    int getSoLuong() const { return soLuong; }
    double getDonGia() const { return donGia; }
    double getThanhTien() const { return soLuong * donGia; }
};