#pragma once

#include "KieuChung.h"
#include <functional>

namespace banhang {

using namespace std;

using GuiYeuCauHoan = function<bool(const string&, const string&, Tien)>;

class ThanhToan {
private:
    string maDon;
    Tien soTien;
    TrangThaiTien trangThai = TrangThaiTien::ChuaThu;

protected:
    ThanhToan(string ma, Tien tien);
    bool chuyenTrangThaiTien(TrangThaiTien moi);

public:
    virtual ~ThanhToan() = default;
    const string& getmadon() const;
    Tien getsotien() const;
    TrangThaiTien gettrangthai() const;
    virtual const string& getmahoantien() const;
    virtual bool coTheXacNhan() const = 0;
    virtual bool ghiNhanThuTien(const KQThu& kq) = 0;
    virtual bool xuLyKhiHuy() = 0;
    virtual bool ghiNhanHoanTien(const KQHoan& kq);
};

}
