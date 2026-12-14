#include "common/Ngay.h"
#include <ctime>
#include <sstream>
#include <iomanip>

// Thuật toán đổi ngày <-> số ngày (Howard Hinnant), chuẩn lịch Gregorian
static long daysFromCivil(int y, int m, int d) {
    y -= (m <= 2);
    long era = (y >= 0 ? y : y - 399) / 400;
    int yoe = y - (int)era * 400;
    int doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
    int doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + doe - 719468;
}
static void civilFromDays(long z, int& y, int& m, int& d) {
    z += 719468;
    long era = (z >= 0 ? z : z - 146096) / 146097;
    long doe = z - era * 146097;
    long yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    long yy  = yoe + era * 400;
    long doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    long mp  = (5 * doy + 2) / 153;
    d = (int)(doy - (153 * mp + 2) / 5 + 1);
    m = (int)(mp + (mp < 10 ? 3 : -9));
    y = (int)(yy + (m <= 2));
}

Ngay Ngay::homNay() {
    std::time_t t = std::time(nullptr);
    std::tm* lt = std::localtime(&t);
    return Ngay(lt->tm_year + 1900, lt->tm_mon + 1, lt->tm_mday);
}
long Ngay::serial() const { return daysFromCivil(nam, thang, ngay); }
Ngay Ngay::tuSerial(long s) { int y, m, d; civilFromDays(s, y, m, d); return Ngay(y, m, d); }
Ngay Ngay::congNgay(int n) const { return tuSerial(serial() + n); }
std::string Ngay::chuoi() const {
    std::ostringstream os;
    os << std::setfill('0') << std::setw(4) << nam << '-'
       << std::setw(2) << thang << '-' << std::setw(2) << ngay;
    return os.str();
}
bool Ngay::operator==(const Ngay& o) const { return serial() == o.serial(); }
bool Ngay::operator!=(const Ngay& o) const { return serial() != o.serial(); }
bool Ngay::operator<(const Ngay& o)  const { return serial() <  o.serial(); }
bool Ngay::operator<=(const Ngay& o) const { return serial() <= o.serial(); }
bool Ngay::operator>(const Ngay& o)  const { return serial() >  o.serial(); }
bool Ngay::operator>=(const Ngay& o) const { return serial() >= o.serial(); }