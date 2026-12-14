#include "Menu.h"
#include <string>
#include "ChuyenBayManager.h"
#include "GiaoDien.h"
#include "KhachChoManager.h"
#include "MayBayManager.h"
#include "TienIch.h"


namespace {
// Bao loi roi dung man hinh de nguoi dung kip doc truoc khi ve menu
void BaoLoiVaDung(const std::string& noi_dung) {
    GiaoDien::InThongBao(noi_dung + " Huy chuc nang dat ve.", MauSac::Do);
    GiaoDien::DungDeTiepTuc();
}
}  // namespace

void Menu::DatVe() {
    GiaoDien::XoaManHinh();
    GiaoDien::InTieuDe("DAT VE", MauSac::XanhNgoc);

    std::string cmnd;
    if (!NhapDong("Nhap CMND/CCCD (9 hoac 12 so): ", cmnd)) return;
    cmnd = CatKhoangTrang(cmnd);
    if (!ChuoiHopLe(cmnd)) {
        BaoLoiVaDung("CMND/CCCD khong duoc de trong hoac chi nhap khoang trang!");
        return;
    }
    if (!KiemTraCmnd(cmnd)) {
        BaoLoiVaDung("CMND/CCCD phai gom 9 hoac 12 chu so!");
        return;
    }
    std::string ho_ten;
    if (!NhapDong("Nhap ho ten: ", ho_ten)) return;
    ho_ten = CatKhoangTrang(ho_ten);
    if (!ChuoiHopLe(ho_ten)) {
        BaoLoiVaDung("Ho ten khong duoc de trong hoac chi nhap khoang trang!");
        return;
    }
    if (!HoTenHopLe(ho_ten)) {
        BaoLoiVaDung("Ho ten chi gom chu cai va khoang trang (toi da 50 ky tu)!");
        return;
    }

    GiaoDien::InThongBao("Chon chuyen bay can dang ky:", MauSac::XanhDuong);
    GiaoDien::HienThiBangChuyenBay(chuyen_bay_.LayDanhSach(), may_bay_);
    std::string ma_chuyen_bay;
    if (!NhapDong("Nhap ma chuyen bay: ", ma_chuyen_bay)) return;
    ma_chuyen_bay = ChuyenChuHoa(CatKhoangTrang(ma_chuyen_bay));
    if (!ChuoiHopLe(ma_chuyen_bay)) {
        BaoLoiVaDung("Ma chuyen bay khong duoc de trong hoac chi nhap khoang trang!");
        return;
    }
    const ChuyenBay* cb_yeu_cau = chuyen_bay_.TimChuyenBay(ma_chuyen_bay);
    std::string loi;
    if (cb_yeu_cau == nullptr) {
        GiaoDien::InThongBao("Khong tim thay chuyen bay!", MauSac::Do);
        GiaoDien::DungDeTiepTuc();
        return;
    }
    if (!ChuyenBayManager::CoTheDatVe(*cb_yeu_cau, loi)) {
        GiaoDien::InThongBao("Khong the dang ky: " + loi, MauSac::Do);
        GiaoDien::DungDeTiepTuc();
        return;
    }
    if (ChuyenBayManager::KhachDaCoVe(*cb_yeu_cau, cmnd)) {
        GiaoDien::InThongBao("Ban da co ve tren chuyen bay nay!", MauSac::Do);
        GiaoDien::DungDeTiepTuc();
        return;
    }

    KhachHang khach;
    if (!khach_cho_.ThemKhach(cmnd, ho_ten, ma_chuyen_bay, khach, loi)) {
        GiaoDien::InThongBao("Dang ky dat ve that bai: " + loi, MauSac::Do);
    } else {
        GiaoDien::InThongBao("Da ghi nhan yeu cau dat ve. STT cua ban trong danh sach cho: " +
                             std::to_string(khach.stt) + " cho chuyen bay " + ma_chuyen_bay +
                             ". Vui long cho nhan vien xu ly de nhan ve.",
                             MauSac::XanhLa);
    }
    GiaoDien::DungDeTiepTuc();
}
