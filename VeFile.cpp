#include "VeFile.h"
#include "FileManager.h"
#include "TienIch.h"
#include <cstdio>
#include <fstream>


namespace {
    const size_t kSoTruongVe = 5;
}

std::string VeFile::TaoMaVe(const std::string& ma_chuyen_bay, int so_ghe) {
    std::string so = std::to_string(so_ghe);
    if (so.size() < 2) so = "0" + so;
    return ma_chuyen_bay + "-" + so;
}

std::string VeFile::DuongDan(const std::string& thu_muc,
                             const std::string& ma_ve) {
    return thu_muc + ma_ve + ".txt";
}

bool VeFile::Doc(const std::string& duong_dan, const std::string& ma_chuyen_bay,
                 int so_ghe, Ve& ve) {
    DanhSach<std::string> cac_dong;
    if (!FileManager::DocCacDong(duong_dan, cac_dong) || cac_dong.Rong()) {
        return false;  // ghe nay chua co ve
    }
    DanhSach<std::string> truong = TachTruong(cac_dong.Tai(0), '|');
    if (truong.KichThuoc() != kSoTruongVe) return false;

    int so_ghe_trong_file = 0;
    if (!ChuyenSoNguyen(truong.Tai(4), so_ghe_trong_file)) return false;
    const std::string ma_ve = TaoMaVe(ma_chuyen_bay, so_ghe);
    if (CatKhoangTrang(truong.Tai(0)) != ma_ve ||
        CatKhoangTrang(truong.Tai(1)) != ma_chuyen_bay ||
        so_ghe_trong_file != so_ghe) return false;

    ve.ma_ve = ma_ve;
    ve.ma_chuyen_bay = ma_chuyen_bay;
    ve.cmnd = CatKhoangTrang(truong.Tai(2));
    ve.ho_ten = CatKhoangTrang(truong.Tai(3));
    ve.so_ghe = so_ghe;
    return KiemTraCmnd(ve.cmnd) && ChuoiHopLe(ve.ho_ten);
}

bool VeFile::Ghi(const std::string& duong_dan, const Ve& ve) {
    std::ofstream file(duong_dan);
    if (!file.is_open()) return false;
    file << ve.ma_ve << "|" << ve.ma_chuyen_bay << "|" << ve.cmnd << "|"
         << ve.ho_ten << "|" << ve.so_ghe << '\n';
    file.close();
    return !file.fail();
}

bool VeFile::Xoa(const std::string& duong_dan) {
    return std::remove(duong_dan.c_str()) == 0;
}
