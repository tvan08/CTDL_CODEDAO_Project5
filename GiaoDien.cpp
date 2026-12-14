// Luu y: include <windows.h> truoc cac header khac cua du an de tranh xung dot
// ten (vi du "byte") neu sau nay co header dung "using namespace std".
#include <windows.h>
#include "GiaoDien.h"
#include <algorithm>
#include <fstream>
#include <iostream>
#include "MayBayManager.h"
#include "TienIch.h"

namespace {

// Mau chu mac dinh cua console (luu lai luc khoi tao de tra ve khi can)
WORD g_mau_mac_dinh = 7;

// Doi MauSac thanh ma mau cua Windows
WORD MaMauWindows(MauSac mau) {
    switch (mau) {
        case MauSac::Do:         return 12;
        case MauSac::XanhLa:     return 10;
        case MauSac::Vang:       return 14;
        case MauSac::XanhDuong:  return 9;
        case MauSac::XanhNgoc:   return 11;
        case MauSac::MacDinh:    break;
    }
    return g_mau_mac_dinh;
}

// Do rong hien thi cua chuoi UTF-8 (dem so ky tu, khong dem so byte).
// std::setw dem byte nen cac chu co dau (2-3 byte) lam bang bi lech.
int DoRongHienThi(const std::string& chuoi) {
    int so_ky_tu = 0;
    for (size_t i = 0; i < chuoi.size(); ++i) {
        // Byte tiep theo cua ky tu nhieu byte co dang 10xxxxxx -> bo qua
        if ((static_cast<unsigned char>(chuoi[i]) & 0xC0) != 0x80) ++so_ky_tu;
    }
    return so_ky_tu;
}

// In chuoi roi chen them dau cach cho du do rong (can trai theo ky tu)
void InCanTrai(const std::string& chuoi, int do_rong) {
    std::cout << chuoi;
    const int thieu = do_rong - DoRongHienThi(chuoi);
    if (thieu > 0) std::cout << std::string(static_cast<size_t>(thieu), ' ');
}

// ----- Phan hien thi bang chuyen bay -----

const int kSoCot = 8;
const int kCotTrangThai = 6;
const int kCotDanhSachVe = 7;
// Do rong toi thieu cua cot "Danh sach ve"; cac cot con lai co do rong
// bang noi dung dai nhat (khong tinh 2 dau cach hai ben)
const int kRongCotVeToiThieu = 24;

const char* const kTieuDeCot[kSoCot] = {"STT", "Ma CB", "So hieu MB", "So cho",
                                        "Ngay khoi hanh", "San bay den",
                                        "Trang thai", "Danh sach ve"};

std::string TenTrangThai(int trang_thai) {
    switch (trang_thai) {
        case kTrangThaiHuy:     return "Da huy";
        case kTrangThaiConVe:   return "Con ve";
        case kTrangThaiHetVe:   return "Het ve";
        case kTrangThaiHoanTat: return "Hoan tat";
        default:                return "Khong ro";
    }
}

MauSac MauTrangThai(int trang_thai) {
    switch (trang_thai) {
        case kTrangThaiHuy:     return MauSac::Do;
        case kTrangThaiConVe:   return MauSac::XanhLa;
        case kTrangThaiHetVe:   return MauSac::Vang;
        case kTrangThaiHoanTat: return MauSac::XanhDuong;
        default:                return MauSac::MacDinh;
    }
}

// Khoa so sanh "yyyymmddhhmm" tu "dd/mm/yyyy hh:mm" de sap xep theo thoi gian
std::string KhoaNgayGio(const std::string& ngay_gio) {
    if (ngay_gio.size() != 16) return ngay_gio;  // sai dinh dang: so sanh nhu chuoi
    return ngay_gio.substr(6, 4) + ngay_gio.substr(3, 2) + ngay_gio.substr(0, 2) +
           ngay_gio.substr(11, 2) + ngay_gio.substr(14, 2);
}

// Tra ve thu tu vi tri cac chuyen bay sau khi sap xep theo ngay khoi hanh
// (chuyen cung thoi diem giu nguyen thu tu trong danh sach). Chi dung de
// hien thi, khong doi danh sach goc.
DanhSach<int> SapXepTheoNgay(const DanhSach<ChuyenBay>& ds_chuyen_bay) {
    DanhSach<int> thu_tu;
    DanhSach<std::string> khoa;
    for (int i = 0; i < ds_chuyen_bay.KichThuoc(); ++i) {
        khoa.Them(KhoaNgayGio(ds_chuyen_bay.Tai(i).ngay_khoi_hanh));
        thu_tu.Them(i);
    }
    // Sap xep chen: on dinh, du dung cho danh sach chuyen bay nho
    for (int i = 1; i < thu_tu.KichThuoc(); ++i) {
        const int vi_tri = thu_tu.Tai(i);
        int j = i - 1;
        while (j >= 0 && khoa.Tai(thu_tu.Tai(j)) > khoa.Tai(vi_tri)) {
            thu_tu.Tai(j + 1) = thu_tu.Tai(j);
            --j;
        }
        thu_tu.Tai(j + 1) = vi_tri;
    }
    return thu_tu;
}

// Dien 7 cot dau (STT ... Trang thai) cua mot chuyen bay
void TaoCacOChuyenBay(const ChuyenBay& cb, int stt, const MayBayManager& may_bay,
                      std::string cot[]) {
    std::string so_cho = "?";  // "?" neu may bay khong con trong MayBay.txt
    const int cho = may_bay.LaySoCho(cb.so_hieu_may_bay);
    if (cho != -1) so_cho = std::to_string(cho);

    cot[0] = std::to_string(stt);
    cot[1] = cb.ma_chuyen_bay;
    cot[2] = cb.so_hieu_may_bay;
    cot[3] = so_cho;
    cot[4] = cb.ngay_khoi_hanh;
    cot[5] = cb.san_bay_den;
    cot[6] = TenTrangThai(cb.trang_thai);
}

// Tinh do rong tung cot de moi o deu chua vua noi dung (khong bi cat/vo bang)
void TinhDoRongCot(const DanhSach<ChuyenBay>& ds_chuyen_bay,
                   const MayBayManager& may_bay, int rong_cot[]) {
    for (int i = 0; i < kSoCot; ++i) {
        rong_cot[i] = DoRongHienThi(kTieuDeCot[i]);
    }
    rong_cot[kCotDanhSachVe] = std::max(rong_cot[kCotDanhSachVe], kRongCotVeToiThieu);

    for (int i = 0; i < ds_chuyen_bay.KichThuoc(); ++i) {
        const ChuyenBay& cb = ds_chuyen_bay.Tai(i);
        std::string cot[kSoCot];
        TaoCacOChuyenBay(cb, i + 1, may_bay, cot);
        for (int k = 0; k <= kCotTrangThai; ++k) {
            rong_cot[k] = std::max(rong_cot[k], DoRongHienThi(cot[k]));
        }
        // Ma ve dai hon cot thi mo rong cot (+1 cho dau phay) de khong cat ma ve
        for (int v = 0; v < cb.danh_sach_ve.KichThuoc(); ++v) {
            const int rong_ma_ve = DoRongHienThi(cb.danh_sach_ve.Tai(v).ma_ve) + 1;
            rong_cot[kCotDanhSachVe] = std::max(rong_cot[kCotDanhSachVe], rong_ma_ve);
        }
    }
}

void InDuongKe(const int rong_cot[]) {
    std::cout << "+";
    for (int i = 0; i < kSoCot; ++i) {
        std::cout << std::string(static_cast<size_t>(rong_cot[i] + 2), '-') << "+";
    }
    std::cout << "\n";
}

// In mot dong cua bang. Cot trang thai co mau rieng.
void InDongBang(const std::string cot[], const int rong_cot[], MauSac mau_dong,
                MauSac mau_trang_thai) {
    std::cout << "|";
    for (int i = 0; i < kSoCot; ++i) {
        std::cout << " ";
        GiaoDien::DatMau(i == kCotTrangThai ? mau_trang_thai : mau_dong);
        InCanTrai(cot[i], rong_cot[i]);
        GiaoDien::DatMau(MauSac::MacDinh);
        std::cout << " |";
    }
    std::cout << "\n";
}

// Chia danh sach ma ve cua chuyen bay thanh nhieu dong vua voi do rong cot,
// khong cat bo ve nao (ma ve nao cung duoc hien thi day du).
DanhSach<std::string> ChiaDongMaVe(const ChuyenBay& cb, int rong_cot) {
    DanhSach<std::string> cac_dong;
    if (cb.danh_sach_ve.Rong()) {
        cac_dong.Them("Chua co ve");
        return cac_dong;
    }

    std::string dong;
    for (int i = 0; i < cb.danh_sach_ve.KichThuoc(); ++i) {
        const std::string& ma_ve = cb.danh_sach_ve.Tai(i).ma_ve;
        if (dong.empty()) {
            dong = ma_ve;
        } else if (DoRongHienThi(dong) + 2 + DoRongHienThi(ma_ve) + 1 <= rong_cot) {
            // con cho cho ", " va dau phay ngan cach
            dong += ", " + ma_ve;
        } else {
            cac_dong.Them(dong + ",");
            dong = ma_ve;
        }
    }
    cac_dong.Them(dong);
    return cac_dong;
}

// Kiem tra thu muc co ton tai khong
bool TonTaiThuMuc(const std::string& duong_dan) {
    const DWORD thuoc_tinh = GetFileAttributesA(duong_dan.c_str());
    return thuoc_tinh != INVALID_FILE_ATTRIBUTES &&
           (thuoc_tinh & FILE_ATTRIBUTE_DIRECTORY) != 0;
}

// Tao thu muc neu chua co; tra ve true neu thu muc ton tai sau khi goi
bool DamBaoThuMuc(const std::string& duong_dan) {
    if (TonTaiThuMuc(duong_dan)) return true;
    return CreateDirectoryA(duong_dan.c_str(), NULL) != 0;
}

}  // namespace

// ===================== GiaoDien =====================

void GiaoDien::KhoiTao() {
    // Dat bang ma cho ca dau ra va dau vao de nhap/xuat tieng Viet khong loi
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    CONSOLE_SCREEN_BUFFER_INFO thong_tin;
    HANDLE man_hinh = GetStdHandle(STD_OUTPUT_HANDLE);
    if (GetConsoleScreenBufferInfo(man_hinh, &thong_tin)) {
        g_mau_mac_dinh = thong_tin.wAttributes;
    }
}

void GiaoDien::DatMau(MauSac mau) {
    std::cout.flush();  // day chu da in ra truoc khi doi mau
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), MaMauWindows(mau));
}

void GiaoDien::XoaManHinh() {
    std::cout.flush();
    HANDLE man_hinh = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO thong_tin;
    if (!GetConsoleScreenBufferInfo(man_hinh, &thong_tin)) return;

    COORD goc = {0, 0};
    DWORD so_o = static_cast<DWORD>(thong_tin.dwSize.X) * thong_tin.dwSize.Y;
    DWORD da_ghi = 0;
    FillConsoleOutputCharacterA(man_hinh, ' ', so_o, goc, &da_ghi);
    FillConsoleOutputAttribute(man_hinh, thong_tin.wAttributes, so_o, goc, &da_ghi);
    SetConsoleCursorPosition(man_hinh, goc);
}

void GiaoDien::InTieuDe(const std::string& tieu_de, MauSac mau) {
    const int kRongToiThieu = 50;  // do rong khung toi thieu
    const int do_rong_chu = DoRongHienThi(tieu_de);
    const int rong = std::max(kRongToiThieu, do_rong_chu + 4);  // tieu de dai thi gian khung
    const int du = rong - 2 - do_rong_chu;
    const int trai = du / 2;
    const int phai = du - trai;

    DatMau(mau);
    std::cout << "+" << std::string(static_cast<size_t>(rong - 2), '=') << "+\n";
    std::cout << "|" << std::string(static_cast<size_t>(trai), ' ') << tieu_de
              << std::string(static_cast<size_t>(phai), ' ') << "|\n";
    std::cout << "+" << std::string(static_cast<size_t>(rong - 2), '=') << "+\n";
    DatMau(MauSac::MacDinh);
}

void GiaoDien::InThongBao(const std::string& noi_dung, MauSac mau) {
    DatMau(mau);
    std::cout << noi_dung << "\n";
    DatMau(MauSac::MacDinh);
}

void GiaoDien::InMucMenu(int so, const std::string& noi_dung, MauSac mau_so) {
    std::cout << "  ";
    DatMau(mau_so);
    std::cout << "[" << so << "] ";
    DatMau(MauSac::MacDinh);
    std::cout << noi_dung << "\n";
}

void GiaoDien::DungDeTiepTuc() {
    std::cout << "\nNhan Enter de tiep tuc...";
    std::string bo_qua;
    std::getline(std::cin, bo_qua);
}

void GiaoDien::HienThiBangChuyenBay(const DanhSach<ChuyenBay>& ds_chuyen_bay,
                                    const MayBayManager& may_bay) {
    if (ds_chuyen_bay.Rong()) {
        InThongBao("Danh sach chuyen bay rong!", MauSac::Do);
        std::cout << "Hay kiem tra file DataFiles/ChuyenBay.txt\n";
        return;
    }

    int rong_cot[kSoCot];
    TinhDoRongCot(ds_chuyen_bay, may_bay, rong_cot);

    std::cout << "\n";
    InDuongKe(rong_cot);
    std::string tieu_de_cot[kSoCot];
    for (int i = 0; i < kSoCot; ++i) tieu_de_cot[i] = kTieuDeCot[i];
    InDongBang(tieu_de_cot, rong_cot, MauSac::XanhNgoc, MauSac::XanhNgoc);
    InDuongKe(rong_cot);

    // Bang hien thi theo ngay khoi hanh tang dan; STT la so thu tu tren bang
    const DanhSach<int> thu_tu = SapXepTheoNgay(ds_chuyen_bay);
    for (int i = 0; i < thu_tu.KichThuoc(); ++i) {
        const ChuyenBay& cb = ds_chuyen_bay.Tai(thu_tu.Tai(i));

        // Danh sach ve dai thi xuong nhieu dong, cac cot khac de trong
        const DanhSach<std::string> dong_ve = ChiaDongMaVe(cb, rong_cot[kCotDanhSachVe]);
        for (int k = 0; k < dong_ve.KichThuoc(); ++k) {
            std::string cot[kSoCot];
            if (k == 0) TaoCacOChuyenBay(cb, i + 1, may_bay, cot);
            cot[kCotDanhSachVe] = dong_ve.Tai(k);
            InDongBang(cot, rong_cot, MauSac::MacDinh, MauTrangThai(cb.trang_thai));
        }
        InDuongKe(rong_cot);
    }
    std::cout << "Tong so chuyen bay: " << ds_chuyen_bay.KichThuoc() << "\n";
}

std::string GiaoDien::LayDuongDanDuLieu(const std::string& ten_file) {
    const std::string tuong_doi = "DataFiles/" + ten_file;

    char duong_dan_exe[MAX_PATH];
    DWORD do_dai = GetModuleFileNameA(NULL, duong_dan_exe, MAX_PATH);
    if (do_dai == 0 || do_dai >= MAX_PATH) return tuong_doi;

    std::string thu_muc(duong_dan_exe, do_dai);
    size_t vi_tri = thu_muc.find_last_of("\\/");
    if (vi_tri == std::string::npos) return tuong_doi;
    thu_muc = thu_muc.substr(0, vi_tri + 1);

    const std::string day_du = thu_muc + tuong_doi;
    std::ifstream thu(day_du.c_str());
    if (thu.is_open()) return day_du;
    return tuong_doi;  // khong thay canh file .exe thi dung duong dan tuong doi
}

bool GiaoDien::TaoThuMucVe(const std::string& file_chuyen_bay) {
    // File ve nam trong thu muc "Ve/" canh ChuyenBay.txt (xem ChuyenBayManager)
    const std::string thu_muc = LayThuMuc(file_chuyen_bay);  // gom dau '/' o cuoi
    if (!thu_muc.empty() && !DamBaoThuMuc(thu_muc.substr(0, thu_muc.size() - 1))) {
        return false;
    }
    return DamBaoThuMuc(thu_muc + "Ve");
}
