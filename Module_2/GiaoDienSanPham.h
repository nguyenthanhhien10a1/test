#pragma once
#include "QuanLySanPham.h"
#include <iostream>
#include <limits>
using namespace std;

class GiaoDienSanPham {
private:
    QuanLySanPham quanLy;

    void hienThiMenu() const {
        cout << "\n===== QUAN LY SAN PHAM =====\n";
        cout << "1. Them san pham dien tu\n";
        cout << "2. Them san pham thoi trang\n";
        cout << "3. Sua san pham\n";
        cout << "4. Xoa san pham\n";
        cout << "5. Hien thi san pham\n";
        cout << "6. Tim kiem san pham\n";
        cout << "7. Loc san pham theo gia\n";
        cout << "8. Xem lich su\n";
        cout << "9. Lap bao cao\n";
        cout << "0. Thoat\n";
    }

public:
    void chay() {
        int chon;

        do {
            hienThiMenu();
            cout << "Nhap lua chon: ";

            if (!(cin >> chon)) {
                cout << "Vui long nhap so!\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            string ma, ten, cs, size, chatLieu;
            double gia, minGia, maxGia;
            int sl, baoHanh;

            switch (chon) {
            case 1:
                cout << "Ma SP: ";
                getline(cin, ma);

                cout << "Ten SP: ";
                getline(cin, ten);

                cout << "Don gia: ";
                cin >> gia;

                cout << "So luong: ";
                cin >> sl;

                cout << "Bao hanh (thang): ";
                cin >> baoHanh;
                cin.ignore();

                cout << "Cong suat: ";
                getline(cin, cs);

                quanLy.themDienTu(
                    ma, ten, gia, sl, baoHanh, cs
                );
                break;

            case 2:
                cout << "Ma SP: ";
                getline(cin, ma);

                cout << "Ten SP: ";
                getline(cin, ten);

                cout << "Don gia: ";
                cin >> gia;

                cout << "So luong: ";
                cin >> sl;
                cin.ignore();

                cout << "Kich thuoc: ";
                getline(cin, size);

                cout << "Chat lieu: ";
                getline(cin, chatLieu);

                quanLy.themThoiTrang(
                    ma, ten, gia, sl, size, chatLieu
                );
                break;

            case 3:
                cout << "Ma SP can sua: ";
                getline(cin, ma);

                cout << "Ten moi: ";
                getline(cin, ten);

                cout << "Gia moi: ";
                cin >> gia;

                cout << "So luong moi: ";
                cin >> sl;
                cin.ignore();

                quanLy.suaSanPham(ma, ten, gia, sl);
                break;

            case 4:
                cout << "Ma SP can xoa: ";
                getline(cin, ma);

                quanLy.xoaSanPham(ma);
                break;

            case 5:
                quanLy.hienThiSanPham();
                break;

            case 6:
                cout << "Nhap ten can tim: ";
                getline(cin, ten);

                quanLy.timTheoTen(ten);
                break;

            case 7:
                cout << "Gia tu: ";
                cin >> minGia;

                cout << "Den gia: ";
                cin >> maxGia;
                cin.ignore();

                quanLy.locTheoGia(minGia, maxGia);
                break;

            case 8:
                quanLy.hienThiLichSu();
                break;

            case 9:
                quanLy.lapBaoCao();
                break;

            case 0:
                cout << "Ket thuc chuong trinh!\n";
                break;

            default:
                cout << "Lua chon khong hop le!\n";
            }

        } while (chon != 0);
    }
};