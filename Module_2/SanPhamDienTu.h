#include "SanPham.h"

class SanPhamDienTu : public SanPham {
private:
    int thoiGianBaoHanh;
    string congSuat;

public:
    SanPhamDienTu(string ma, string ten, double gia,
                  int sl, int baoHanh, string cs)
        : SanPham(ma, ten, gia, sl) {

        if (baoHanh < 0)
            throw invalid_argument("Bao hanh khong hop le!");

        thoiGianBaoHanh = baoHanh;
        congSuat = cs;
    }

    string getLoai() const override {
        return "Dien tu";
    }

    void hienThiChiTiet() const override {
        cout << "\n--- SAN PHAM DIEN TU ---";
        hienThiThongTinChung();
        cout << "Bao hanh: " << thoiGianBaoHanh << " thang";
        cout << "\nCong suat: " << congSuat << endl;
    }
};