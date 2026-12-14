#ifndef VEFILE_H
#define VEFILE_H
#include "Data.h"
#include <string>

// Doc/ghi/xoa file cua tung ve. Moi ve la 1 file .txt, ten file la ma ve,
// gom 1 dong duy nhat:
//   MaVe|MaChuyenBay|CMND|HoTen|SoGhe
// Ma ve = MaChuyenBay + "-" + so ghe (dem 0 cho du 2 chu so), vd CB001-05.
// Dung chung cho dat ve (TV3) va tra ve (TV4).
class VeFile {
public:
    static std::string TaoMaVe(const std::string& ma_chuyen_bay, int so_ghe);

    // Duong dan file ve = thu_muc + ma_ve + ".txt"
    // (thu_muc da co dau '/' hoac '\\' o cuoi, hoac rong)
    static std::string DuongDan(const std::string& thu_muc,
                                const std::string& ma_ve);

    // Doc ve cua ghe so_ghe thuoc chuyen ma_chuyen_bay. Tra ve false neu
    // khong co file hoac noi dung sai dinh dang/rang buoc.
    static bool Doc(const std::string& duong_dan,
                    const std::string& ma_chuyen_bay, int so_ghe, Ve& ve);
    static bool Ghi(const std::string& duong_dan, const Ve& ve);
    // Xoa file ve (dung khi tra ve hoac hoan tac). Tra ve false neu loi.
    static bool Xoa(const std::string& duong_dan);
};

#endif // VEFILE_H