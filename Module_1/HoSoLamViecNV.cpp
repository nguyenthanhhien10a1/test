
#pragma once
#include <iostream>
#include <cstring>

using namespace std;

// Mục đích: Lưu thông tin làm việc của nhân viên (chức vụ, phòng ban, lương).
// Tách riêng để NhanVien chỉ cần "có một" hồ sơ, không phải chứa toàn bộ dữ liệu.
class HoSoLamViecNV {
    private:
    // Mục đích của private: Ngăn bên ngoài gán giá trị không hợp lệ (ví dụ: lương âm).
    char *ChucVu;
    char *PhongBan;
    double Luong;

    // Mục đích: Hàm nội bộ, sao chép chuỗi an toàn bằng new[] để giải phóng bằng delete[] cho đúng cặp.
    // Để private vì bên ngoài không cần biết cách sao chép.
    static char *SaoChep(const char *s) {
        char *kq = new char[strlen(s) + 1];
        strcpy(kq, s);
        return kq;
    }

    public:
    // Mục đích: Tạo hồ sơ. Dữ liệu ban đầu cũng phải được kiểm tra nên gọi các hàm setter.
    HoSoLamViecNV(const char *cv, const char *pb, double l) {
        ChucVu = SaoChep("Chưa có");
        PhongBan = SaoChep("Chưa có");
        Luong = 0;
        SetChucVu(cv);
        SetPhongBan(pb);
        SetLuong(l);
    }

    // Mục đích: Giải phóng bộ nhớ đã cấp phát bằng new[].
    ~HoSoLamViecNV() {
        delete [] ChucVu;
        delete [] PhongBan;
    }

    // Mục đích: Ngăn sao chép vì class lưu con trỏ.
    // Nếu sao chép, hai đối tượng sẽ cùng trỏ đến một vùng nhớ và có thể bị delete hai lần.
    HoSoLamViecNV(const HoSoLamViecNV &) = delete;
    HoSoLamViecNV &operator=(const HoSoLamViecNV &) = delete;

    // ---- Getter: Chỉ đọc, thêm const để cam kết không làm thay đổi đối tượng ----
    const char *GetChucVu() const { return ChucVu; }
    const char *GetPhongBan() const { return PhongBan; }
    double GetLuong() const { return Luong; }

    // ---- Setter: Ghi dữ liệu có kiểm tra. Trả về true nếu hợp lệ, false nếu bị từ chối ----
    bool SetChucVu(const char *cv) {
        if (cv == NULL || strlen(cv) == 0) return false;
        delete [] ChucVu;          // Giải phóng vùng nhớ cũ trước khi nhận vùng nhớ mới
        ChucVu = SaoChep(cv);
        return true;
    }

    bool SetPhongBan(const char *pb) {
        if (pb == NULL || strlen(pb) == 0) return false;
        delete [] PhongBan;
        PhongBan = SaoChep(pb);
        return true;
    }

    bool SetLuong(double l) {
        if (l < 0) return false;   // Lương không được âm
        Luong = l;
        return true;
    }

    // Mục đích: In thông tin hồ sơ để kiểm tra nhanh.
    void Xuat() const {
        cout << "Chuc vu: " << ChucVu << ", Phong ban: " << PhongBan
             << ", Luong: " << Luong << endl;
    }
};
