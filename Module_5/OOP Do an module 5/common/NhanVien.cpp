#include "common/NhanVien.h"
#include <stdexcept>

NhanVien::NhanVien(std::string maNV, std::string ten) : maNV(std::move(maNV)) { setTen(ten); }
const std::string& NhanVien::getMaNV() const { return maNV; }
const std::string& NhanVien::getTen()  const { return ten; }
void NhanVien::setTen(const std::string& t) {
    if (t.empty()) throw std::invalid_argument("Tên không được rỗng");   // setter kiểm soát
    ten = t;
}