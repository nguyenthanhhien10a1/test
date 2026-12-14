#pragma once
#include <string>
#include <vector>

// Menu console: ngang (giong hinh mau) hoac doc; ">" tro muc dang chon
class Menu {
public:
    Menu(std::string tieuDe, std::vector<std::string> muc, bool ngang = false);
    int chon();   // tra ve chi muc muc duoc chon; -1 neu bam Esc
private:
    std::string tieuDe;
    std::vector<std::string> muc;
    bool ngang;
    int dangChon = 0;
    void ve() const;
};