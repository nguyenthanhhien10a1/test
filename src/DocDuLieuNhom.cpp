#include "DocDuLieuNhom.h"

#include <charconv>
#include <istream>
#include <ostream>
#include <stdexcept>
#include <system_error>

using namespace std;
using namespace banhang;

namespace mo_phong {

namespace {

string boKhoangTrang(const string& giaTri){
    auto dau = giaTri.find_first_not_of(" \t\r");
    if (dau == string::npos){
        return "";
    }
    return giaTri.substr(dau, giaTri.find_last_not_of(" \t\r") - dau + 1);
}

vector<string> tachCot(const string& dong){
    vector<string> cot;
    size_t dau = 0;
    for (size_t cuoi = dong.find('|'); cuoi != string::npos; cuoi = dong.find('|', dau)){
        cot.push_back(boKhoangTrang(dong.substr(dau, cuoi - dau)));
        dau = cuoi + 1;
    }
    cot.push_back(boKhoangTrang(dong.substr(dau)));
    return cot;
}

template <typename So>
So docSo(const string& chuoi, const char* tenCot){
    So giaTri{};
    const char* cuoi = chuoi.data() + chuoi.size();
    auto kq = from_chars(chuoi.data(), cuoi, giaTri);
    if (kq.ec != errc{} || kq.ptr != cuoi){
        throw invalid_argument(string(tenCot) + " phải là số nguyên trong phạm vi");
    }
    return giaTri;
}

bool docCo(const string& giaTri){
    if (giaTri != "0" && giaTri != "1"){
        throw invalid_argument("Cờ trạng thái phải là 0 hoặc 1");
    }
    return giaTri == "1";
}

PhuongThucThanhToan docPhuongThuc(const string& giaTri){
    if (giaTri == "COD") return PhuongThucThanhToan::COD;
    if (giaTri == "CHUYEN_KHOAN") return PhuongThucThanhToan::ChuyenKhoan;
    if (giaTri == "VI_DIEN_TU") return PhuongThucThanhToan::ViDienTu;
    throw invalid_argument("Phương thức thanh toán không hợp lệ");
}

TrangThaiDon docTrangThai(const string& giaTri){
    if (giaTri == "DongGoiXong") return TrangThaiDon::DongGoiXong;
    if (giaTri == "ChoShipper") return TrangThaiDon::ChoShipper;
    if (giaTri == "DangGiao") return TrangThaiDon::DangGiao;
    if (giaTri == "DaGiao") return TrangThaiDon::DaGiao;
    throw invalid_argument("Trạng thái của người 5 không hợp lệ");
}

void kiemTraSoCot(const vector<string>& cot, size_t soCot){
    if (cot.size() != soCot){
        throw invalid_argument("Sai số cột cho " + cot[0]);
    }
}

string taoDonTuDong(QuanLyDonHang& quanLy, const vector<string>& cot,
                    const CauHinhCuaHang& cauHinh){
    if (cot.size() < 11 || (cot.size() - 7) % 4 != 0){
        throw invalid_argument("NGUOI3 cần thông tin đặt hàng và ít nhất một nhóm 4 cột sản phẩm");
    }
    vector<DongHangNguoi3> ds;
    for (size_t i = 7; i < cot.size(); i += 4){
        ds.emplace_back(cot[i], cot[i + 1], docSo<int>(cot[i + 2], "Số lượng"),
                        docSo<Tien>(cot[i + 3], "Đơn giá"));
    }
    DuLieuDatHangNguoi3 nguon(cot[2], {cot[3], cot[4], cot[5]}, move(ds), docPhuongThuc(cot[6]));
    return taoDonTuNguoi3(quanLy, nguon, cauHinh);
}

bool xuLyBanTin(QuanLyDonHang& quanLy, const vector<string>& cot, const string& maDon, Time luc){
    const auto& loai = cot[0];
    if (loai == "KHO"){
        kiemTraSoCot(cot, 3);
        return quanLy.xacNhanDon(maDon, docCo(cot[2]));
    }
    if (loai == "NGUOI5"){
        if (cot.size() != 3 && cot.size() != 7){
            throw invalid_argument("NGUOI5 cần 3 cột hoặc 7 cột khi có phiếu thu COD");
        }
        auto tt = docTrangThai(cot[2]);
        optional<KQThu> kq;
        if (cot.size() == 7){
            kq = KQThu{maDon, cot[3], "COD", "", docSo<Tien>(cot[4], "Số tiền thu"),
                       docCo(cot[5]), docCo(cot[6])};
        }
        return capNhatTuNguoi5(quanLy, {maDon, tt, kq});
    }
    if (loai == "THU_ONLINE"){
        kiemTraSoCot(cot, 8);
        if (cot[3].rfind("CHUYEN_KHOAN:", 0) != 0 && cot[3].rfind("VI_DIEN_TU:", 0) != 0){
            throw invalid_argument("Kênh thanh toán trực tuyến không hợp lệ");
        }
        return quanLy.ghiNhanThuTien({maDon, cot[2], cot[3], cot[4], docSo<Tien>(cot[5], "Số tiền thu"),
                                     docCo(cot[6]), docCo(cot[7])});
    }
    if (loai == "HUY"){
        kiemTraSoCot(cot, 5);
        return quanLy.xuLyYeuCauHuy({cot[2], maDon, cot[3], cot[4], luc}, luc) == KetQuaHuy::ChapNhan;
    }
    if (loai == "HOAN_TIEN"){
        kiemTraSoCot(cot, 7);
        return quanLy.ghiNhanHoanTien({maDon, cot[2], cot[3], docSo<Tien>(cot[4], "Số tiền hoàn"),
                                      docCo(cot[5]), docCo(cot[6])});
    }
    if (loai == "HOAN_KHO"){
        kiemTraSoCot(cot, 2);
        return quanLy.ghiNhanHoanKho(maDon);
    }
    throw invalid_argument("Loại bản tin không hợp lệ");
}

}

KetQuaDocDuLieuNhom docDuLieuNhom(istream& nguon, QuanLyDonHang& quanLy,
                                 const CauHinhCuaHang& cauHinh, Time luc, ostream& baoLoi){
    KetQuaDocDuLieuNhom kq;
    string dong;
    size_t soDong = 0;
    while (getline(nguon, dong)){
        ++soDong;
        if (soDong == 1 && dong.compare(0, 3, "\xEF\xBB\xBF") == 0){
            dong.erase(0, 3);
        }
        dong = boKhoangTrang(dong);
        if (dong.empty() || dong.front() == '#'){
            continue;
        }

        try {
            auto cot = tachCot(dong);
            if (cot.size() < 2 || cot[1].empty()){
                throw invalid_argument("Thiếu mã tham chiếu của nhóm");
            }
            const auto& maThamChieu = cot[1];
            auto viTri = kq.maDon.find(maThamChieu);
            if (cot[0] == "NGUOI3"){
                if (viTri != kq.maDon.end()){
                    throw invalid_argument("Trùng mã tham chiếu của nhóm");
                }
                kq.maDon.emplace(maThamChieu, taoDonTuDong(quanLy, cot, cauHinh));
            } else {
                if (viTri == kq.maDon.end()){
                    throw invalid_argument("Chưa có đơn tương ứng với mã tham chiếu");
                }
                if (!xuLyBanTin(quanLy, cot, viTri->second, luc)){
                    throw invalid_argument("Bản tin " + cot[0] + " bị từ chối theo quy tắc nghiệp vụ");
                }
            }
            ++kq.soDongHopLe;
        } catch (const logic_error& loi){
            ++kq.soDongLoi;
            baoLoi << "Dòng " << soDong << ": " << loi.what() << '\n';
        } catch (const overflow_error& loi){
            ++kq.soDongLoi;
            baoLoi << "Dòng " << soDong << ": " << loi.what() << '\n';
        }
    }
    kq.loiDoc = nguon.bad() || !nguon.eof();
    if (kq.loiDoc){
        baoLoi << "Đọc dữ liệu bị gián đoạn sau dòng " << soDong << ".\n";
    }
    return kq;
}

}
