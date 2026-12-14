#include "IBaoCao.h"
#include "SanPham.h"
#include <vector>
using namespace std;

class BaoCaoSanPham : public IBaoCao {
private:
    const vector<SanPham*>& danhSach;

public:
    BaoCaoSanPham(const vector<SanPham*>& ds)
        : danhSach(ds) {}

    void lapBaoCao() const override {
        int tongSoLuong = 0;
        double tongGiaTri = 0;

        for (size_t i = 0; i < danhSach.size(); i++) {
            tongSoLuong += danhSach[i]->getSoLuongTon();

            tongGiaTri +=
                danhSach[i]->getDonGia() *
                danhSach[i]->getSoLuongTon();
        }

        cout << "\n===== BAO CAO SAN PHAM =====\n";
        cout << "So loai san pham: "
             << danhSach.size() << endl;
        cout << "Tong so luong ton: "
             << tongSoLuong << endl;
        cout << "Tong gia tri ton kho: "
             << tongGiaTri << " VND\n";
    }
};