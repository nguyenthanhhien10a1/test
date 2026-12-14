#include <iostream>
#include <string>
using namespace std;

class ThongTinSP {
private:
    string moTa;
    string thuongHieu;
    string xuatXu;

public:
    ThongTinSP() {}

    void setThongTin(string mt, string th, string xx) {
        moTa = mt;
        thuongHieu = th;
        xuatXu = xx;
    }

    void hienThi() const {
        cout << "Mo ta: " << moTa
             << "\nThuong hieu: " << thuongHieu
             << "\nXuat xu: " << xuatXu << endl;
    }
};