#ifndef MENU_H
#define MENU_H
#include "Data.h"
#include "DangNhap.h"

// Khai bao truoc de Menu.h khong phai include cac lop xu ly
class MayBayManager;
class ChuyenBayManager;
class KhachChoManager;

// Menu chinh va cac menu con. Cai dat chia theo file:
//   Menu.cpp        : vong lap menu, dang nhap, menu quan ly/thong ke/may bay/chuyen bay
//   MenuDatVe.cpp   : Menu::DatVe (khach dat ve)
//   MenuXuLy.cpp    : Menu::XuLyDatVe, XuLyTraVe va cac ham thong ke
class Menu {
public:
    Menu(MayBayManager& may_bay, ChuyenBayManager& chuyen_bay,
         KhachChoManager& khach_cho, const DanhSach<Admin>& ds_admin);

    // Chay vong lap menu chinh cho den khi nguoi dung thoat
    void Chay();

private:
    // Cac chuc nang cua menu chinh
    void HienThiDanhSachChuyenBay() const;
    void DatVe();

    // Quan ly: dang nhap roi moi vao menu quan ly
    // Tra ve true neu phai thoat chuong trinh (nhap sai 3 lan hoac bam ESC)
    bool VaoQuanLy();
    void MenuQuanLy();
    void MenuThongKe();
    void MenuMayBay();
    void MenuChuyenBay();
    void XuLyDatVe();
    void XuLyTraVe();
    void ThongKeKhachTheoChuyenBay();
    void ThongKeGheTrong();
    void ThongKeChuyenBayTheoMayBay();

    MayBayManager& may_bay_;
    ChuyenBayManager& chuyen_bay_;
    KhachChoManager& khach_cho_;
    DangNhapManager dang_nhap_;
};

#endif  // MENU_H
