#pragma once

#include <cmath>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

namespace ghepnhom {

inline std::string docDong(const std::string& loiNhac){
    std::cout << loiNhac;
    std::string dong;
    if (!std::getline(std::cin, dong)) throw std::ios_base::failure("Đã kết thúc nhập.");
    return dong;
}

inline int docSo(const std::string& loiNhac){
    std::istringstream dong(docDong(loiNhac));
    int so;
    char thua;
    if (!(dong >> so) || dong >> thua){
        throw std::invalid_argument("Vui lòng nhập một số nguyên.");
    }
    return so;
}

inline double docSoThuc(const std::string& loiNhac){
    std::istringstream dong(docDong(loiNhac));
    double so;
    char thua;
    if (!(dong >> so) || dong >> thua || !std::isfinite(so)){
        throw std::invalid_argument("Vui lòng nhập một số hợp lệ.");
    }
    return so;
}

}
