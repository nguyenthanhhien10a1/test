#pragma once
#include <string>

// Thay cho LocalDate của Java: ngày dân dụng, so sánh + cộng trừ ngày được
struct Ngay {
    int nam, thang, ngay;
    Ngay(int n = 1970, int t = 1, int ng = 1) : nam(n), thang(t), ngay(ng) {}
    static Ngay homNay();
    long serial() const;
    static Ngay tuSerial(long s);
    Ngay congNgay(int n) const;
    std::string chuoi() const;
    bool operator==(const Ngay& o) const;
    bool operator!=(const Ngay& o) const;
    bool operator<(const Ngay& o)  const;
    bool operator<=(const Ngay& o) const;
    bool operator>(const Ngay& o)  const;
    bool operator>=(const Ngay& o) const;
};