#include "FileManager.h"
#include "TienIch.h"
#include "MatKhau.h"

#include <fstream>
#include <cstdio>
#include <cctype>

namespace{

    bool SaoLuuFile(const std::string& nguon, const std::string& dich) {
        std::ifstream vao(nguon.c_str(), std::ios::binary);
        std::ofstream ra(dich.c_str(), std::ios::binary);
        if (!vao.is_open() || !ra.is_open()) return false;
        ra << vao.rdbuf();
        ra.close();
        return !vao.bad() && !ra.fail();
    }

    bool TrungSoHieu(const DanhSach<MayBay>& ds, const std::string& so_hieu) {
        for (int i = 0; i < ds.KichThuoc(); ++i) {
            if (ds.Tai(i).so_hieu == so_hieu) return true;
        }
        return false;
    }

    bool TrungStt(const DanhSach<KhachHang>& ds, int stt) {
    for (int i = 0; i < ds.KichThuoc(); ++i) {
        if (ds.Tai(i).stt == stt) return true;
    }
    return false;
    }

    bool TrungKhachHang(
        const DanhSach<KhachHang>& ds,
        const std::string& cmnd,
        const std::string& ma_chuyen_bay) {

        for (int i = 0; i < ds.KichThuoc(); ++i) {
            const KhachHang& kh = ds.Tai(i);

            if (kh.cmnd == cmnd && kh.ma_chuyen_bay == ma_chuyen_bay) {
                return true;
            }
        }

        return false;
    }

    bool TrungTenDangNhap(const DanhSach<Admin>& ds, const std::string& ten) {
        for (int i = 0; i < ds.KichThuoc(); ++i) {
            if (ds.Tai(i).ten_dang_nhap == ten) return true;
        }
    return false;
    }
} //namespace

bool FileManager::DocCacDong(const std::string& ten_file, DanhSach<std::string>& cac_dong){
    std::ifstream file(ten_file);
    if (!file.is_open()) return false;

    cac_dong.XoaTatCa();
    std::string dong;
    while (std::getline(file, dong)) {

        // Loai bo BOM UTF-8 o dau file neu co
        if (cac_dong.Rong() && dong.size() >= 3 &&
            static_cast<unsigned char>(dong[0]) == 0xEF &&
            static_cast<unsigned char>(dong[1]) == 0xBB &&
            static_cast<unsigned char>(dong[2]) == 0xBF) {
            dong.erase(0, 3);
        }

        dong = CatKhoangTrang(dong);

        if (!dong.empty()) {
            cac_dong.Them(dong);
        }
    }
    return !file.bad();
}

bool FileManager::DocMayBay(
    const std::string& ten_file,
    DanhSach<MayBay>& ds_may_bay,
    int& so_dong_bo_qua) {

    DanhSach<std::string> cac_dong;

    if (!DocCacDong(ten_file, cac_dong)) return false;

    ds_may_bay.XoaTatCa();
    so_dong_bo_qua = 0;

    for (const std::string& dong : cac_dong) {

        DanhSach<std::string> truong = TachTruong(dong, '|');

        if (truong.KichThuoc() != 2) {
            ++so_dong_bo_qua;
            continue;
        }

        std::string so_hieu =
            ChuyenChuHoa(CatKhoangTrang(truong.Tai(0)));

        int so_cho = 0;

        if (!ChuyenSoNguyen(truong.Tai(1), so_cho) ||
            so_cho < 1 || so_cho > kSoChoToiDa) {
            ++so_dong_bo_qua;
            continue;
        }

        // So hieu chi gom chu va so, do dai tu 1 den 15
        std::string thong_bao;
        if (!SoHieuHopLe(so_hieu, thong_bao) || TrungSoHieu(ds_may_bay, so_hieu)) {
            ++so_dong_bo_qua;
            continue;
        }

        MayBay may_bay;
        may_bay.so_hieu = so_hieu;
        may_bay.so_cho = so_cho;

        ds_may_bay.Them(may_bay);
    }

    if (so_dong_bo_qua > 0 &&
        !SaoLuuFile(ten_file, ten_file + ".bak")) {
        return false;
    }

    return true;
}

bool FileManager::GhiMayBay(const std::string& ten_file, const DanhSach<MayBay>& ds_may_bay){
        std::ofstream file(ten_file);
        if (!file.is_open()) return false;

        for (int i = 0; i < ds_may_bay.KichThuoc(); i++){
            const MayBay& may_bay = ds_may_bay.Tai(i);
            file << may_bay.so_hieu << "|" << may_bay.so_cho << '\n';
        }
        file.close();
        return !file.fail();
}

// Doc file khach hang
bool FileManager::DocKhachHang(const std::string& ten_file, DanhSach<KhachHang>& ds_khach_hang){
    DanhSach<std::string> cac_dong;
    if (!DocCacDong(ten_file, cac_dong)) return false;

    ds_khach_hang.XoaTatCa();
    int so_dong_bo_qua = 0;
    for (const std::string& dong: cac_dong){
        DanhSach<std::string> truong = TachTruong(dong, '|');
        if (truong.KichThuoc() != 3 && truong.KichThuoc() != 4) { ++so_dong_bo_qua; continue; }

        int stt = 0;
        std::string cmnd = CatKhoangTrang(truong.Tai(1));
        std::string ho_ten = CatKhoangTrang(truong.Tai(2));
        std::string ma_chuyen_bay = truong.KichThuoc() == 4 ?
            ChuyenChuHoa(CatKhoangTrang(truong.Tai(3))) : "";

        if (!ChuyenSoNguyen(truong.Tai(0), stt) || stt <= 0) { ++so_dong_bo_qua; continue; }
        if (!KiemTraCmnd(cmnd) || ho_ten.empty()) { ++so_dong_bo_qua; continue; }
        if (TrungStt(ds_khach_hang, stt)) { ++so_dong_bo_qua; continue; }

        if (TrungKhachHang(ds_khach_hang, cmnd, ma_chuyen_bay)) {++so_dong_bo_qua; continue;}

            KhachHang khach_hang;
            khach_hang.stt = stt;
            khach_hang.cmnd = cmnd;
            khach_hang.ho_ten = ho_ten;
            khach_hang.ma_chuyen_bay = ma_chuyen_bay;
            ds_khach_hang.Them(khach_hang);
    }
    if (so_dong_bo_qua > 0 && !SaoLuuFile(ten_file, ten_file + ".bak")) return false;
    return true;
}

bool FileManager::GhiKhachHang(
    const std::string& ten_file,
    const DanhSach<KhachHang>& ds_khach_hang){

    std::ofstream file(ten_file);

    if (!file.is_open()) return false;

    for (int i = 0; i < ds_khach_hang.KichThuoc(); i++){
        const KhachHang& khach_hang = ds_khach_hang.Tai(i);
        file << khach_hang.stt << "|"
             << khach_hang.cmnd << "|"
             << khach_hang.ho_ten;
        if (!khach_hang.ma_chuyen_bay.empty())
        file << "|" << khach_hang.ma_chuyen_bay;

        file << '\n';
    }

    file.close();
    return !file.fail();

}

bool FileManager::DocAdmin(
    const std::string& ten_file,
    DanhSach<Admin>& ds_admin,
    int& so_dong_bo_qua) {

    DanhSach<std::string> cac_dong;

    if (!DocCacDong(ten_file, cac_dong)) return false;

    ds_admin.XoaTatCa();
    so_dong_bo_qua = 0;

    bool can_migrate_mat_khau = false;

    for (const std::string& dong : cac_dong) {

        DanhSach<std::string> truong = TachTruong(dong, '|');

        if (truong.KichThuoc() != 2) {
            ++so_dong_bo_qua;
            continue;
        }

        std::string ten_dang_nhap = CatKhoangTrang(truong.Tai(0));
        std::string mat_khau = CatKhoangTrang(truong.Tai(1));

        if (ten_dang_nhap.empty() || mat_khau.empty()) {
            ++so_dong_bo_qua;
            continue;
        }

        if (TrungTenDangNhap(ds_admin, ten_dang_nhap)) {
            ++so_dong_bo_qua;
            continue;
        }

        if (mat_khau.compare(0, 7, "sha256$") != 0) {
            mat_khau = HashMatKhau(ten_dang_nhap, mat_khau);
            can_migrate_mat_khau = true;
        }

        Admin admin;
        admin.ten_dang_nhap = ten_dang_nhap;
        admin.mat_khau = mat_khau;

        ds_admin.Them(admin);
    }

    // Sao luu truoc khi bo qua dong loi hoac chuyen mat khau
    if (so_dong_bo_qua > 0 || can_migrate_mat_khau) {
        if (!SaoLuuFile(ten_file, ten_file + ".bak")) {
            return false;
        }
    }

    if (can_migrate_mat_khau) {
        if (!GhiAdmin(ten_file, ds_admin)) {
            return false;
        }
    }

    return true;
}

bool FileManager::GhiAdmin(const std::string& ten_file, const DanhSach<Admin>& ds_admin){
    std::ofstream file(ten_file);
    if (!file.is_open()) return false;

    for (int i = 0; i < ds_admin.KichThuoc(); i++){
        const Admin& admin = ds_admin.Tai(i);
        const std::string hash = admin.mat_khau.compare(0, 7, "sha256$") == 0
            ? admin.mat_khau : HashMatKhau(admin.ten_dang_nhap, admin.mat_khau);
        file << admin.ten_dang_nhap << "|" << hash << '\n';
    }
    file.close();
    return !file.fail();
}
