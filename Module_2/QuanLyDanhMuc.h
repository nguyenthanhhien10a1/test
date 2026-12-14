#include "DanhMuc.h"
#include <vector>
using namespace std;

class QuanLyDanhMuc {
private:
    vector<DanhMuc> danhSach;

public:
    bool them(const DanhMuc& dm) {
        for (size_t i = 0; i < danhSach.size(); i++) {
            if (danhSach[i].getMaDM() == dm.getMaDM())
                return false;
        }

        danhSach.push_back(dm);
        return true;
    }

    void hienThi() const {
        for (size_t i = 0; i < danhSach.size(); i++)
            danhSach[i].hienThi();
    }
};