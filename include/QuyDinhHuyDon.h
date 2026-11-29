#pragma once

#include <string>
#include <vector>

namespace banhang {

class QuyDinhHuyDon {
private:
    int soLanToiDa;
    int soNgayXet;
    std::vector<std::string> dsLyDo;

public:
    QuyDinhHuyDon(int toiDa, int soNgay, std::vector<std::string> lyDo);
    bool kiemTraNguong(int soLan) const;
    bool kiemTraLyDo(const std::string& lyDo) const;
    int getSoNgayXet() const;
};

}
