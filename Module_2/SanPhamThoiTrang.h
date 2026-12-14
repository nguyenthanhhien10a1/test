#include "SanPham.h"

class SanPhamThoiTrang : public SanPham {
private:
    string kichThuoc;
    string chatLieu;

public:
    SanPhamThoiTrang(string ma, string ten, double gia,
                     int sl, string size, string cl)
        : SanPham(ma, ten, gia, sl) {

        kichThuoc = size;
        chatLieu = cl;
    }

    string getLoai() const override {
        return "Thoi trang";
    }

    void hienThiChiTiet() const override {
        cout << "\n--- SAN PHAM THOI TRANG ---";
        hienThiThongTinChung();
        cout << "Kich thuoc: " << kichThuoc;
        cout << "\nChat lieu: " << chatLieu << endl;
    }
};