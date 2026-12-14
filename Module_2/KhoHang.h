#pragma once
#include "SanPham.h"
#include <vector>
#include <memory>
#include <string>
using namespace std;

class KhoHang {
private:
    vector<unique_ptr<SanPham>> danhSach;

public:
    bool them(unique_ptr<SanPham> sp) {
        if (!sp || timTheoMa(sp->getMaSP()) != nullptr)
            return false;

        danhSach.push_back(move(sp));
        return true;
    }

    SanPham* timTheoMa(string ma) {
        for (size_t i = 0; i < danhSach.size(); i++) {
            if (danhSach[i]->getMaSP() == ma)
                return danhSach[i].get();
        }
        return nullptr;
    }

    bool xoa(string ma) {
        for (auto it = danhSach.begin();
             it != danhSach.end(); ++it) {

            if ((*it)->getMaSP() == ma) {
                danhSach.erase(it);
                return true;
            }
        }
        return false;
    }

    vector<SanPham*> layDanhSach() const {
        vector<SanPham*> ketQua;

        for (size_t i = 0; i < danhSach.size(); i++)
            ketQua.push_back(danhSach[i].get());

        return ketQua;
    }

    void hienThi() const {
        if (danhSach.empty()) {
            cout << "Kho chua co san pham!\n";
            return;
        }

        for (size_t i = 0; i < danhSach.size(); i++)
            danhSach[i]->hienThiChiTiet();
    }
};