#pragma once
#include <string>

// TRỪU TƯỢNG (pure virtual) + ĐÓNG GÓI (private + getter/setter)
class NhanVien {
private:
    std::string maNV;
    std::string ten;
public:
    NhanVien(std::string maNV, std::string ten);
    virtual ~NhanVien() = default;              // bắt buộc có để delete qua con trỏ cha
    const std::string& getMaNV() const;
    const std::string& getTen()  const;
    void setTen(const std::string& ten);
    virtual void lamViec() = 0;                 // TRỪU TƯỢNG
    virtual std::string getChucVu() const = 0;
};