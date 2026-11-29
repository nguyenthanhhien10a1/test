#pragma once

#include "KieuChung.h"
#include <functional>

namespace banhang {

using GuiYeuCauHoan = std::function<bool(const std::string&, const std::string&, Tien)>;

class ThanhToan {
private:
    std::string maDon;
    Tien soTien;
    TrangThaiTien trangThai = TrangThaiTien::ChuaThu;

protected:
    ThanhToan(std::string ma, Tien tien);
    bool chuyenTrangThaiTien(TrangThaiTien moi);

public:
    virtual ~ThanhToan() = default;
    const std::string& getMaDon() const;
    Tien getSoTien() const;
    TrangThaiTien getTrangThai() const;
    virtual const std::string& getMaHoanTien() const;
    virtual bool coTheXacNhan() const = 0;
    virtual bool ghiNhanThuTien(const KQThu& kq) = 0;
    virtual bool xuLyKhiHuy() = 0;
    virtual bool ghiNhanHoanTien(const KQHoan& kq);
};

}
