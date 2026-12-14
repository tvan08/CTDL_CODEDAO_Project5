#ifndef FILEMANAGER_H
#define FILEMANAGER_H
#include "Data.h"
#include <string>

// Doc/ghi du lieu (MayBay.txt, KhachHang.txt, Admin.txt)
// Dinh dang file:
// MayBay.txt: SoHieu|SoCho
// KhachHang.txt: STT|CMND|HoTen|MaChuyenBay
//   (MaChuyenBay la cot them so voi de bai, de biet khach cho ve chuyen nao;
//    dong cu 3 cot STT|CMND|HoTen van doc duoc, MaChuyenBay de trong)
// Admin.txt: TenDangNhap|MatKhauDaBam (dinh dang sha256$...; mat khau goc
//   neu con trong file se duoc bam va ghi lai khi doc)
// Khi doc, dong sai dinh dang hoac vi pham rang buoc (trung khoa,
// so cho ngoai khoang cho phep, CMND khong hop le...) se bi bo qua va
// file goc duoc sao luu sang <ten_file>.bak truoc khi bo qua
// Cac ham Doc*/Ghi* tra ve false neu khong mo duoc file.

class FileManager {
    public:
    // Doc cac dong khong rong (da cat khoang trang hai dau) cua file
    // Dung chung cho cac thanh vien doc file ChuyenBay.txt, file ve...

    static bool DocCacDong(const std::string& ten_file, DanhSach<std::string>& cac_dong);

    static bool DocMayBay(const std::string& ten_file, DanhSach<MayBay>& ds_may_bay,
                          int& so_dong_bo_qua);
    static bool GhiMayBay(const std::string& ten_file, const DanhSach<MayBay>& ds_may_bay);

    static bool DocKhachHang(const std::string& ten_file, DanhSach<KhachHang>& ds_khach_hang);
    static bool GhiKhachHang(const std::string& ten_file, const DanhSach<KhachHang>& ds_khach_hang);

    static bool DocAdmin(const std::string& ten_file, DanhSach<Admin>& ds_admin,
                         int& so_dong_bo_qua);
    static bool GhiAdmin(const std::string& ten_file, const DanhSach<Admin>& ds_admin);
};
#endif // FILEMANAGER_H
