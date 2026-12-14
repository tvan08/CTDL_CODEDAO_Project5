#include "Menu.h"
#include <iostream>
#include "ChuyenBayManager.h"
#include "GiaoDien.h"
#include "KhachChoManager.h"
#include "MayBayManager.h"
#include "TienIch.h"

Menu::Menu(MayBayManager& may_bay, ChuyenBayManager& chuyen_bay,
           KhachChoManager& khach_cho, const DanhSach<Admin>& ds_admin)
    : may_bay_(may_bay), chuyen_bay_(chuyen_bay), khach_cho_(khach_cho),
      dang_nhap_(ds_admin) {}

void Menu::Chay() {
    int chon = 0;
    bool thoat = false;
    while (!thoat) {
        GiaoDien::XoaManHinh();
        GiaoDien::InTieuDe("HE THONG QUAN LY HANG BAY", MauSac::XanhDuong);
        GiaoDien::InMucMenu(1, "Hien thi danh sach chuyen bay");
        GiaoDien::InMucMenu(2, "Dat ve");
        GiaoDien::InMucMenu(3, "Quan ly (can dang nhap)");
        GiaoDien::InMucMenu(0, "Thoat chuong trinh", MauSac::Do);
        std::cout << "\n";
        if (!NhapSoTrongKhoang("Nhap lua chon: ", 0, 3, chon)) break;

        switch (chon) {
            case 1: HienThiDanhSachChuyenBay(); break;
            case 2: DatVe(); break;
            case 3: thoat = VaoQuanLy(); break;
            case 0: thoat = true; break;
        }
    }
    GiaoDien::InThongBao("Tam biet!", MauSac::XanhLa);
}

void Menu::HienThiDanhSachChuyenBay() const {
    GiaoDien::XoaManHinh();
    GiaoDien::InTieuDe("DANH SACH CHUYEN BAY", MauSac::XanhNgoc);
    GiaoDien::HienThiBangChuyenBay(chuyen_bay_.LayDanhSach(), may_bay_);
    GiaoDien::DungDeTiepTuc();
}

bool Menu::VaoQuanLy() {
    KetQuaDangNhap ket_qua = dang_nhap_.DangNhap();
    switch (ket_qua) {
        case KetQuaDangNhap::ThanhCong:
            GiaoDien::InThongBao("Dang nhap thanh cong!", MauSac::XanhLa);
            GiaoDien::DungDeTiepTuc();
            MenuQuanLy();
            return false;
        case KetQuaDangNhap::HuyBoESC:
            return true;  // ESC: thoat he thong
        case KetQuaDangNhap::SaiQuaSoLan:
            GiaoDien::InThongBao("Ban da nhap sai 3 lan. Chuong trinh ket thuc.",
                                 MauSac::Do);
            GiaoDien::DungDeTiepTuc();
            return true;
    }
    return false;
}

void Menu::MenuQuanLy() {
    int chon = 0;
    do {
        GiaoDien::XoaManHinh();
        GiaoDien::InTieuDe("QUAN LY", MauSac::XanhNgoc);
        GiaoDien::InMucMenu(1, "Xu ly dat ve");
        GiaoDien::InMucMenu(2, "Xu ly tra ve");
        GiaoDien::InMucMenu(3, "Thong ke");
        GiaoDien::InMucMenu(4, "Quan ly may bay");
        GiaoDien::InMucMenu(5, "Quan ly chuyen bay");
        GiaoDien::InMucMenu(0, "Dang xuat, quay lai menu chinh", MauSac::Do);
        std::cout << "\n";
        if (!NhapSoTrongKhoang("Nhap lua chon: ", 0, 5, chon)) return;

        switch (chon) {
            case 1:
                XuLyDatVe();
                GiaoDien::DungDeTiepTuc();  // giu lai thong bao truoc khi xoa man hinh
                break;
            case 2:
                XuLyTraVe();
                GiaoDien::DungDeTiepTuc();
                break;
            case 3: MenuThongKe(); break;
            case 4: MenuMayBay(); break;
            case 5: MenuChuyenBay(); break;
        }
    } while (chon != 0);
}

void Menu::MenuThongKe() {
    int chon = 0;
    do {
        GiaoDien::XoaManHinh();
        GiaoDien::InTieuDe("THONG KE", MauSac::XanhNgoc);
        GiaoDien::InMucMenu(1, "Danh sach khach cua mot chuyen bay");
        GiaoDien::InMucMenu(2, "Danh sach ghe con trong cua mot chuyen bay");
        GiaoDien::InMucMenu(3, "So luong chuyen bay da thuc hien cua mot may bay");
        GiaoDien::InMucMenu(0, "Quay lai", MauSac::Do);
        std::cout << "\n";
        if (!NhapSoTrongKhoang("Nhap lua chon: ", 0, 3, chon)) return;

        if (chon == 0) break;
        GiaoDien::XoaManHinh();
        switch (chon) {
            case 1: ThongKeKhachTheoChuyenBay(); break;
            case 2: ThongKeGheTrong(); break;
            case 3: ThongKeChuyenBayTheoMayBay(); break;
        }
        GiaoDien::DungDeTiepTuc();
    } while (chon != 0);
}

void Menu::MenuMayBay() {
    int chon = 0;
    do {
        GiaoDien::XoaManHinh();
        GiaoDien::InTieuDe("QUAN LY MAY BAY", MauSac::XanhNgoc);
        GiaoDien::InMucMenu(1, "Hien thi may bay");
        GiaoDien::InMucMenu(2, "Them may bay");
        GiaoDien::InMucMenu(3, "Sua may bay");
        GiaoDien::InMucMenu(4, "Xoa may bay");
        GiaoDien::InMucMenu(0, "Quay lai", MauSac::Do);
        std::cout << "\n";
        if (!NhapSoTrongKhoang("Nhap lua chon: ", 0, 4, chon)) return;

        if (chon == 0) break;
        GiaoDien::XoaManHinh();
        GiaoDien::InTieuDe("QUAN LY MAY BAY", MauSac::XanhNgoc);
        switch (chon) {
            case 1: may_bay_.HienThi(); break;
            case 2: may_bay_.Them(); break;
            case 3: may_bay_.Sua(); break;
            case 4: may_bay_.Xoa(); break;
        }
        GiaoDien::DungDeTiepTuc();  // de nguoi dung kip doc thong bao truoc khi xoa man hinh
    } while (chon != 0);
}

void Menu::MenuChuyenBay() {
    int chon = 0;
    do {
        GiaoDien::XoaManHinh();
        GiaoDien::InTieuDe("QUAN LY CHUYEN BAY", MauSac::XanhNgoc);
        GiaoDien::InMucMenu(1, "Hien thi danh sach chuyen bay");
        GiaoDien::InMucMenu(2, "Them chuyen bay");
        GiaoDien::InMucMenu(3, "Sua chuyen bay");
        GiaoDien::InMucMenu(4, "Huy chuyen bay");
        GiaoDien::InMucMenu(5, "Hoan tat chuyen bay");
        GiaoDien::InMucMenu(0, "Quay lai", MauSac::Do);
        std::cout << "\n";
        if (!NhapSoTrongKhoang("Nhap lua chon: ", 0, 5, chon)) return;

        if (chon == 0) break;
        GiaoDien::XoaManHinh();
        GiaoDien::InTieuDe("QUAN LY CHUYEN BAY", MauSac::XanhNgoc);
        // Hien bang truoc de nguoi dung biet ma chuyen bay can chon
        GiaoDien::HienThiBangChuyenBay(chuyen_bay_.LayDanhSach(), may_bay_);
        std::cout << "\n";
        switch (chon) {
            case 2: chuyen_bay_.Them(); break;
            case 3: chuyen_bay_.Sua(); break;
            case 4: chuyen_bay_.Huy(); break;
            case 5: chuyen_bay_.HoanTat(); break;
        }
        GiaoDien::DungDeTiepTuc();
    } while (chon != 0);
}
