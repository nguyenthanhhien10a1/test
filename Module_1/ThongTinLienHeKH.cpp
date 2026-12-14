#pragma once
#include <iostream>
#include <cstring>

using namespace std;

// Mục đích: Lưu thông tin liên hệ của khách hàng (SĐT, địa chỉ).
// Tách riêng để KhachHang chỉ cần "có một" thông tin liên hệ.
class ThongTinLienHeKH {
    private:
    char *SoDienThoai;
    char *DiaChi;

    // Mục đích: Sao chép chuỗi bằng new[] để hủy đúng cặp bằng delete[].
    static char *SaoChep(const char *s) {
        char *kq = new char[strlen(s) + 1];
        strcpy(kq, s);
        return kq;
    }

    // Mục đích: Hàm nội bộ, kiểm tra chuỗi chỉ gồm chữ số '0'..'9'.
    static bool ToanChuSo(const char *s) {
        for (int i = 0; s[i] != '\0'; i++) {
            if (s[i] < '0' || s[i] > '9') return false;
        }
        return true;
    }

    public:
    // Mục đích: Tạo thông tin liên hệ. Dữ liệu ban đầu cũng qua setter để được kiểm tra.
    ThongTinLienHeKH(const char *sdt, const char *dc) {
        SoDienThoai = SaoChep("Chua co");
        DiaChi = SaoChep("Chua co");
        SetSoDienThoai(sdt);
        SetDiaChi(dc);
    }

    // Mục đích: Trả bộ nhớ đã cấp phát bằng new[].
    ~ThongTinLienHeKH() {
        delete [] SoDienThoai;
        delete [] DiaChi;
    }

    // Mục đích: Chặn sao chép, tránh 2 đối tượng cùng delete một vùng nhớ.
    ThongTinLienHeKH(const ThongTinLienHeKH &) = delete;
    ThongTinLienHeKH &operator=(const ThongTinLienHeKH &) = delete;

    // ---- Getter ----
    const char *GetSoDienThoai() const { return SoDienThoai; }
    const char *GetDiaChi() const { return DiaChi; }

    // ---- Setter ----
    // Mục đích: Chỉ nhận SĐT gồm 9 đến 11 chữ số.
    bool SetSoDienThoai(const char *sdt) {
        if (sdt == NULL) return false;
        int dai = strlen(sdt);
        if (dai < 9 || dai > 11) return false;
        if (!ToanChuSo(sdt)) return false;
        delete [] SoDienThoai;
        SoDienThoai = SaoChep(sdt);
        return true;
    }
    bool SetDiaChi(const char *dc) {
        if (dc == NULL || strlen(dc) == 0) return false;
        delete [] DiaChi;
        DiaChi = SaoChep(dc);
        return true;
    }

    void Xuat() const {
        cout << "SDT: " << SoDienThoai << ", Dia chi: " << DiaChi << endl;
    }
};