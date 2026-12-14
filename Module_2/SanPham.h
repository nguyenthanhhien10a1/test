#pragma once
#include <iostream>
#include <string>
using namespace std;

class SanPham {
private:
    string maSP;
    string tenSP;
    double donGia;
    int soLuongTon;

public:
    SanPham(string ma, string ten, double gia, int sl) {
        if (ma.empty() || ten.empty() || gia <= 0 || sl < 0)
            throw invalid_argument("Du lieu san pham khong hop le!");

        maSP = ma;
        tenSP = ten;
        donGia = gia;
        soLuongTon = sl;
    }

    virtual ~SanPham() {}

    // Getter
    string getMaSP() const { return maSP; }
    string getTenSP() const { return tenSP; }
    double getDonGia() const { return donGia; }
    int getSoLuongTon() const { return soLuongTon; }

    // Setter co kiem tra
    bool setTenSP(string ten) {
        if (ten.empty()) return false;
        tenSP = ten;
        return true;
    }

    bool setDonGia(double gia) {
        if (gia <= 0) return false;
        donGia = gia;
        return true;
    }

    bool setSoLuongTon(int sl) {
        if (sl < 0) return false;
        soLuongTon = sl;
        return true;
    }

    // Ham thuan ao: bat buoc class con cai dat
    virtual string getLoai() const = 0;
    virtual void hienThiChiTiet() const = 0;

    void hienThiThongTinChung() const {
        cout << "\nMa SP: " << maSP;
        cout << "\nTen SP: " << tenSP;
        cout << "\nDon gia: " << donGia;
        cout << "\nSo luong ton: " << soLuongTon;
        cout << "\nLoai: " << getLoai() << endl;
    }
};