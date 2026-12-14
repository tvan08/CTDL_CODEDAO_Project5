#ifndef GIAODIEN_H
#define GIAODIEN_H
#include <string>
#include "Data.h"

// Khai bao truoc de GiaoDien.h khong phai include lop xu ly may bay
class MayBayManager;

// ===================== MAU SAC =====================

enum class MauSac {
    MacDinh,
    Do,
    XanhLa,
    Vang,
    XanhDuong,
    XanhNgoc
};

// Ten cu (MAU_DO, MAU_XANH_LA...) van duoc MayBayManager.cpp va
// ChuyenBayManager.cpp su dung nen tam thoi giu lai de cac file do bien dich
// duoc. Code moi hay dung MauSac::Do, MauSac::XanhLa... Khi cac file do doi
// sang GiaoDien::... thi xoa cac hang nay.
const MauSac MAU_MAC_DINH = MauSac::MacDinh;
const MauSac MAU_DO = MauSac::Do;
const MauSac MAU_XANH_LA = MauSac::XanhLa;
const MauSac MAU_VANG = MauSac::Vang;
const MauSac MAU_XANH_DUONG = MauSac::XanhDuong;
const MauSac MAU_XANH_NGOC = MauSac::XanhNgoc;

// ===================== LOP GIAO DIEN =====================

// Cac ham ve giao dien console dung chung cho toan chuong trinh
class GiaoDien {
public:
    // Khoi tao console (goi 1 lan dau chuong trinh): bang ma UTF-8 cho ca
    // dau ra va dau vao, luu lai mau chu mac dinh
    static void KhoiTao();

    // Doi mau chu (MauSac::MacDinh de tro ve mau ban dau)
    static void DatMau(MauSac mau);

    // Xoa man hinh (dung Windows API, khong dung system("cls"))
    static void XoaManHinh();

    // In khung tieu de co mau (khung tu gian ra neu tieu de dai)
    static void InTieuDe(const std::string& tieu_de, MauSac mau);

    // In mot dong thong bao co mau roi xuong dong
    static void InThongBao(const std::string& noi_dung, MauSac mau);

    // In mot dong menu: [so] noi dung
    static void InMucMenu(int so, const std::string& noi_dung,
                          MauSac mau_so = MauSac::Vang);

    // Cho nguoi dung nhan Enter
    static void DungDeTiepTuc();

    // Hien thi bang chi tiet cac chuyen bay, sap xep theo ngay khoi hanh
    // (can danh sach may bay de lay so cho). Do rong cot tu dong theo noi
    // dung va can le dung ca khi co ky tu tieng Viet (UTF-8).
    static void HienThiBangChuyenBay(const DanhSach<ChuyenBay>& ds_chuyen_bay,
                                     const MayBayManager& may_bay);

    // Tra ve duong dan day du cua file trong thu muc DataFiles (canh file .exe)
    // Neu khong tim thay thi tra ve duong dan tuong doi "DataFiles/<ten_file>"
    static std::string LayDuongDanDuLieu(const std::string& ten_file);

    // Tao thu muc chua file ve ("Ve/" nam canh ChuyenBay.txt) neu chua co.
    // Tra ve true neu thu muc da san sang de ghi file ve.
    static bool TaoThuMucVe(const std::string& file_chuyen_bay);
};

// Ham tu do giu lai cho MayBayManager.cpp va ChuyenBayManager.cpp (dang goi
// truc tiep). Xoa cung luc voi cac hang MAU_... o tren.
inline void DatMau(MauSac mau) { GiaoDien::DatMau(mau); }
inline void InThongBao(const std::string& noi_dung, MauSac mau) {
    GiaoDien::InThongBao(noi_dung, mau);
}

#endif  // GIAODIEN_H
