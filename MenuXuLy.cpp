#include "Menu.h"
#include <iomanip>
#include <iostream>
#include <string>
#include "ChuyenBayManager.h"
#include "GiaoDien.h"
#include "KhachChoManager.h"
#include "MayBayManager.h"
#include "TienIch.h"

void Menu::XuLyDatVe() {
    GiaoDien::XoaManHinh();
    GiaoDien::InTieuDe("ADMIN - XU LY DAT VE", MauSac::XanhNgoc);
    // Don cac yeu cau cua chuyen bay da huy/hoan tat hoac khong con ton tai.
    DanhSach<KhachHang> ds_truoc_khi_don = khach_cho_.LayDanhSach();
    int so_yeu_cau_da_don = 0;
    DanhSach<KhachHang>& ds_hang_cho = khach_cho_.LayDanhSach();
    for (int i = ds_hang_cho.KichThuoc() - 1; i >= 0; --i) {
        const ChuyenBay* cb_yeu_cau =
            chuyen_bay_.TimChuyenBay(ds_hang_cho.Tai(i).ma_chuyen_bay);
        if (cb_yeu_cau == nullptr || cb_yeu_cau->trang_thai == kTrangThaiHuy ||
            cb_yeu_cau->trang_thai == kTrangThaiHoanTat) {
            ds_hang_cho.Xoa(i);
            ++so_yeu_cau_da_don;
        }
    }
    if (so_yeu_cau_da_don > 0 && !khach_cho_.LuuDuLieu()) {
        khach_cho_.LayDanhSach() = ds_truoc_khi_don;
        GiaoDien::InThongBao(
            "Khong the luu viec don hang cho; du lieu cu duoc giu nguyen.",
            MauSac::Do);
        return;
    }
    if (so_yeu_cau_da_don > 0) {
        GiaoDien::InThongBao(
            "Da tu dong don " + std::to_string(so_yeu_cau_da_don) +
            " yeu cau cua chuyen bay khong con hoat dong.",
            MauSac::Vang);
    }

    const DanhSach<KhachHang>& ds = khach_cho_.LayDanhSach();
    if (ds.Rong()) {
        GiaoDien::InThongBao("Danh sach khach cho hien dang rong!", MauSac::Vang);
        return;
    }

    std::cout << std::left << std::setw(8) << "STT"
              << std::setw(18) << "CMND" << std::setw(28) << "Ho ten" << "Ma chuyen bay\n";
    std::cout << std::string(65, '-') << "\n";
    for (int i = 0; i < ds.KichThuoc(); ++i) {
        const KhachHang& kh = ds.Tai(i);
        std::cout << std::left << std::setw(8) << kh.stt
                  << std::setw(18) << kh.cmnd << std::setw(28) << kh.ho_ten
                  << (kh.ma_chuyen_bay.empty() ? "(chua gan)" : kh.ma_chuyen_bay) << "\n";
    }

    int stt = 0;
    if (!NhapSoTrongKhoang("Nhap STT khach hang can dat ve (0 de huy): ",
                           0, 2147483647, stt) || stt == 0) return;
    const int vi_tri_khach = khach_cho_.TimViTriTheoStt(stt);
    if (vi_tri_khach < 0) {
        GiaoDien::InThongBao("Khong tim thay STT khach hang trong danh sach cho!", MauSac::Do);
        return;
    }
    const KhachHang khach = khach_cho_.LayDanhSach().Tai(vi_tri_khach);

    GiaoDien::InMucMenu(1, "Xu ly dat ve cho khach nay");
    GiaoDien::InMucMenu(2, "Tu choi / xoa yeu cau nay khoi danh sach cho");
    GiaoDien::InMucMenu(0, "Huy", MauSac::Do);
    int hanh_dong = 0;
    if (!NhapSoTrongKhoang("Chon: ", 0, 2, hanh_dong) || hanh_dong == 0) return;
    if (hanh_dong == 2) {
        if (!XacNhanYN("Xoa yeu cau STT " + std::to_string(khach.stt) + " (" +
                       khach.ho_ten + ")? (Y/N): ")) {
            GiaoDien::InThongBao("Da huy thao tac.", MauSac::Vang);
            return;
        }
        const DanhSach<KhachHang> ds_truoc_khi_xoa = khach_cho_.LayDanhSach();
        khach_cho_.Xoa(vi_tri_khach);
        if (!khach_cho_.LuuDuLieu()) {
            khach_cho_.LayDanhSach() = ds_truoc_khi_xoa;
            GiaoDien::InThongBao("Loi ghi file! Khong the xoa yeu cau.", MauSac::Do);
            return;
        }
        GiaoDien::InThongBao("Da xoa yeu cau khoi danh sach cho.", MauSac::XanhLa);
        return;
    }

    std::string ma_chuyen_bay = khach.ma_chuyen_bay;
    if (ma_chuyen_bay.empty()) {
        if (!NhapDong("Nhap ma chuyen bay (yeu cau cu chua gan): ", ma_chuyen_bay)) return;
        ma_chuyen_bay = ChuyenChuHoa(CatKhoangTrang(ma_chuyen_bay));
    } else {
        GiaoDien::InThongBao("Yeu cau cua khach: " + ma_chuyen_bay, MauSac::XanhDuong);
    }
    const ChuyenBay* cb = chuyen_bay_.TimChuyenBay(ma_chuyen_bay);
    if (cb == nullptr) {
        GiaoDien::InThongBao("Khong tim thay chuyen bay!", MauSac::Do);
        return;
    }
    GiaoDien::InThongBao("Chuyen bay: " + cb->ma_chuyen_bay + " | May bay: " +
                         cb->so_hieu_may_bay + " | Khoi hanh: " + cb->ngay_khoi_hanh,
                         MauSac::XanhDuong);
    chuyen_bay_.InGheTrong(*cb);
    const int so_cho = may_bay_.LaySoCho(cb->so_hieu_may_bay);
    if (so_cho < 1) {
        GiaoDien::InThongBao("Khong xac dinh duoc so ghe cua may bay!", MauSac::Do);
        return;
    }
    int so_ghe = 0;
    if (!NhapSoTrongKhoang("Chon so ghe (1-" + std::to_string(so_cho) + "): ",
                           1, so_cho, so_ghe)) return;

    Ve ve;
    std::string loi;
    if (!chuyen_bay_.TaoVe(ma_chuyen_bay, khach.cmnd, khach.ho_ten,
                           so_ghe, ve, loi)) {
        GiaoDien::InThongBao("Dat ve that bai: " + loi +
                             "\nNeu yeu cau khong con hop le, chon [2] o buoc truoc de xoa.",
                             MauSac::Do);
        return;
    }

    // Chi dua khach khoi hang cho sau khi tao ve thanh cong.
    const DanhSach<KhachHang> ds_khach_cu = khach_cho_.LayDanhSach();
    khach_cho_.Xoa(vi_tri_khach);
    if (!khach_cho_.LuuDuLieu()) {
        khach_cho_.LayDanhSach() = ds_khach_cu;
        Ve ve_hoan_tac;
        std::string loi_hoan_tac;
        const bool da_hoan_tac = chuyen_bay_.TraVe(ve.ma_ve, ve_hoan_tac, loi_hoan_tac);
        khach_cho_.LuuDuLieu();
        GiaoDien::InThongBao("Khong luu duoc danh sach khach cho. "
                             "Da khoi phuc khach cho; " +
                             (da_hoan_tac ? "ve cung da duoc hoan tac."
                                          : "can kiem tra lai ve: " + loi_hoan_tac),
                             MauSac::Do);
        return;
    }
    GiaoDien::InThongBao("Dat ve thanh cong! Ma ve: " + ve.ma_ve +
                         ". Khach hang da duoc xoa khoi danh sach cho.",
                         MauSac::XanhLa);
}

void Menu::XuLyTraVe() {
    GiaoDien::XoaManHinh();
    GiaoDien::InTieuDe("ADMIN - XU LY TRA VE", MauSac::XanhNgoc);
    std::string ma_ve;
    if (!NhapDong("Nhap ma ve can tra (vd CB001-18): ", ma_ve)) return;
    ma_ve = ChuyenChuHoa(CatKhoangTrang(ma_ve));
    if (ma_ve.empty()) {
        GiaoDien::InThongBao("Ma ve khong duoc de trong!", MauSac::Do);
        return;
    }
    if (!XacNhanYN("Xac nhan tra ve " + ma_ve + "? (Y/N): ")) {
        GiaoDien::InThongBao("Da huy thao tac tra ve.", MauSac::Vang);
        return;
    }
    Ve ve;
    std::string loi;
    if (!chuyen_bay_.TraVe(ma_ve, ve, loi)) {
        GiaoDien::InThongBao("Tra ve that bai: " + loi, MauSac::Do);
        return;
    }
    GiaoDien::InThongBao("Tra ve thanh cong! " + ve.ma_ve + " - " +
                         ve.ho_ten + ", ghe " + std::to_string(ve.so_ghe) +
                         " da duoc tra lai.", MauSac::XanhLa);
}

void Menu::ThongKeKhachTheoChuyenBay() {
    GiaoDien::InTieuDe("THONG KE KHACH THEO CHUYEN BAY", MauSac::XanhNgoc);
    std::string ma;
    if (!NhapDong("Nhap ma chuyen bay: ", ma)) return;
    const ChuyenBay* cb = chuyen_bay_.TimChuyenBay(ma);
    if (cb == nullptr) {
        GiaoDien::InThongBao("Khong tim thay chuyen bay!", MauSac::Do);
        return;
    }
    std::cout << "Chuyen bay: " << cb->ma_chuyen_bay << " | May bay: "
              << cb->so_hieu_may_bay << "\n";
    if (cb->trang_thai == kTrangThaiHuy) {
        std::cout << "Luu y: chuyen bay da huy; danh sach duoi day van hien thi "
                     "cac ve con du lieu de doi chieu.\n";
    }
    std::cout << std::left << std::setw(16) << "Ma ve"
              << std::setw(18) << "CMND" << std::setw(30) << "Ho ten"
              << "So ghe\n" << std::string(75, '-') << "\n";
    if (cb->danh_sach_ve.Rong()) {
        std::cout << "Chuyen bay chua co hanh khach dat ve.\n";
        return;
    }
    for (int i = 0; i < cb->danh_sach_ve.KichThuoc(); ++i) {
        const Ve& ve = cb->danh_sach_ve.Tai(i);
        std::cout << std::left << std::setw(16) << ve.ma_ve
                  << std::setw(18) << ve.cmnd << std::setw(30) << ve.ho_ten
                  << ve.so_ghe << "\n";
    }
    std::cout << "Tong so hanh khach: " << cb->danh_sach_ve.KichThuoc() << "\n";
}

void Menu::ThongKeGheTrong() {
    GiaoDien::InTieuDe("THONG KE GHE CON TRONG", MauSac::XanhNgoc);
    std::string ma;
    if (!NhapDong("Nhap ma chuyen bay: ", ma)) return;
    const ChuyenBay* cb = chuyen_bay_.TimChuyenBay(ma);
    if (cb == nullptr) {
        GiaoDien::InThongBao("Khong tim thay chuyen bay!", MauSac::Do);
        return;
    }
    std::cout << "Chuyen bay: " << cb->ma_chuyen_bay << " | Trang thai: ";
    switch (cb->trang_thai) {
        case kTrangThaiHuy: std::cout << "Da huy"; break;
        case kTrangThaiConVe: std::cout << "Con ve"; break;
        case kTrangThaiHetVe: std::cout << "Het ve"; break;
        case kTrangThaiHoanTat: std::cout << "Hoan tat"; break;
        default: std::cout << "Khong ro"; break;
    }
    std::cout << "\n";
    chuyen_bay_.InGheTrong(*cb);
}

void Menu::ThongKeChuyenBayTheoMayBay() {
    GiaoDien::InTieuDe("THONG KE SO CHUYEN BAY DA THUC HIEN", MauSac::XanhNgoc);
    std::string so_hieu;
    if (!NhapDong("Nhap so hieu may bay: ", so_hieu)) return;
    so_hieu = ChuyenChuHoa(CatKhoangTrang(so_hieu));
    if (!may_bay_.TonTai(so_hieu)) {
        GiaoDien::InThongBao("Khong tim thay may bay!", MauSac::Do);
        return;
    }
    const int dem = chuyen_bay_.DemSoChuyenBay(so_hieu);
    std::cout << "May bay " << so_hieu << " da thuc hien " << dem
              << " chuyen bay (chi tinh chuyen co trang thai Hoan tat).\n";
}
