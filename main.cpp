#include <string>
#include "ChuyenBayManager.h"
#include "Data.h"
#include "FileManager.h"
#include "GiaoDien.h"
#include "KhachChoManager.h"
#include "MayBayManager.h"
#include "Menu.h"

int main() {
    GiaoDien::KhoiTao();

    // Duong dan file lay theo thu muc chua file .exe, chay tu dau cung tim thay
    const std::string file_may_bay = GiaoDien::LayDuongDanDuLieu("MayBay.txt");
    const std::string file_khach_hang = GiaoDien::LayDuongDanDuLieu("KhachHang.txt");
    const std::string file_admin = GiaoDien::LayDuongDanDuLieu("Admin.txt");
    const std::string file_chuyen_bay = GiaoDien::LayDuongDanDuLieu("ChuyenBay.txt");

    bool co_canh_bao = false;

    MayBayManager may_bay(file_may_bay);
    if (!may_bay.TaiDuLieu()) {
        GiaoDien::InThongBao("Khong doc duoc file may bay: " + file_may_bay, MauSac::Do);
        return 1;
    }

    KhachChoManager khach_cho(file_khach_hang);
    if (!khach_cho.TaiDuLieu()) {
        GiaoDien::InThongBao("Canh bao: khong doc duoc file khach hang: " + file_khach_hang,
                             MauSac::Vang);
        co_canh_bao = true;
    }

    DanhSach<Admin> ds_admin;
    int so_dong_admin_bo_qua = 0;
    if (!FileManager::DocAdmin(file_admin, ds_admin, so_dong_admin_bo_qua)) {
        GiaoDien::InThongBao("Khong doc duoc file tai khoan: " + file_admin, MauSac::Do);
        return 1;
    }
    if (so_dong_admin_bo_qua > 0) {
        GiaoDien::InThongBao("Bo qua " + std::to_string(so_dong_admin_bo_qua) +
                                 " dong loi. Hay kiem tra file Admin.txt.bak",
                             MauSac::Vang);
        co_canh_bao = true;
    }

    if (ds_admin.Rong()) {
        GiaoDien::InThongBao("Khong co tai khoan Admin trong file.", MauSac::Do);
        return 1;
    }

    // Thu muc Ve/ (moi ve mot file) phai co san truoc khi dat ve
    if (!GiaoDien::TaoThuMucVe(file_chuyen_bay)) {
        GiaoDien::InThongBao("Canh bao: khong tao duoc thu muc Ve/; khong the luu file ve.",
                             MauSac::Vang);
        co_canh_bao = true;
    }

    ChuyenBayManager chuyen_bay(file_chuyen_bay);
    chuyen_bay.DatMayBay(&may_bay);      // can danh sach may bay (da nap o tren)
    may_bay.DatRangBuoc(&chuyen_bay);    // kiem tra rang buoc khi sua/xoa may bay

    if (!chuyen_bay.TaiDuLieu()) {
        GiaoDien::InThongBao("Canh bao: chua co file ChuyenBay.txt; danh sach se rong.",
                             MauSac::Vang);
        co_canh_bao = true;
    } else if (chuyen_bay.SoDongBoQua() > 0) {
        GiaoDien::InThongBao("Bo qua " + std::to_string(chuyen_bay.SoDongBoQua()) +
                             " dong loi trong ChuyenBay.txt. File goc da duoc sao luu "
                             "ra ChuyenBay.txt.bak",
                             MauSac::Vang);
        co_canh_bao = true;
    }

    if (co_canh_bao) GiaoDien::DungDeTiepTuc();

    Menu menu(may_bay, chuyen_bay, khach_cho, ds_admin);
    menu.Chay();
    return 0;
}
