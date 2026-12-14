#include "SanPham.h"
#include <vector>
#include <string>
using namespace std;

class TimKiemSanPham {
public:
    void timTheoTen(
        const vector<SanPham*>& ds,
        string tuKhoa
    ) const {
        bool timThay = false;

        for (size_t i = 0; i < ds.size(); i++) {
            if (ds[i]->getTenSP().find(tuKhoa) != string::npos) {
                ds[i]->hienThiChiTiet();
                timThay = true;
            }
        }

        if (!timThay)
            cout << "Khong tim thay san pham!\n";
    }

    void locTheoGia(
        const vector<SanPham*>& ds,
        double giaMin,
        double giaMax
    ) const {
        if (giaMin < 0 || giaMin > giaMax) {
            cout << "Khoang gia khong hop le!\n";
            return;
        }

        bool timThay = false;

        for (size_t i = 0; i < ds.size(); i++) {
            if (ds[i]->getDonGia() >= giaMin &&
                ds[i]->getDonGia() <= giaMax) {

                ds[i]->hienThiChiTiet();
                timThay = true;
            }
        }

        if (!timThay)
            cout << "Khong co san pham phu hop!\n";
    }
};