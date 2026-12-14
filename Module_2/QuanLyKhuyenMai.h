#include "KhuyenMai.h"
#include <vector>
using namespace std;

class QuanLyKhuyenMai {
private:
    vector<KhuyenMai> danhSach;

public:
    bool them(const KhuyenMai& km) {
        for (size_t i = 0; i < danhSach.size(); i++) {
            if (danhSach[i].getMaKM() == km.getMaKM())
                return false;
        }

        danhSach.push_back(km);
        return true;
    }

    double layMucGiam(string ma) const {
        for (size_t i = 0; i < danhSach.size(); i++) {
            if (danhSach[i].getMaKM() == ma)
                return danhSach[i].getPhanTramGiam();
        }

        return 0;
    }

    void hienThi() const {
        for (size_t i = 0; i < danhSach.size(); i++)
            danhSach[i].hienThi();
    }
};