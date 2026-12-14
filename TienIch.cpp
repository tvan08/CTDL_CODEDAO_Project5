#include "TienIch.h"
#include <iostream>
#include <cctype>

bool SoHieuHopLe(const std::string& so_hieu, std::string& thong_bao) {
    if (so_hieu.empty() || so_hieu.size() > 15) {
        thong_bao = "So hieu phai co tu 1 den 15 ky tu!";
        return false;
    }
    for (char c : so_hieu) {
        if (!std::isalnum(static_cast<unsigned char>(c))) {
            thong_bao = "So hieu chi duoc chua chu cai va chu so!";
            return false;
        }
    }
    return true;
}

std::string CatKhoangTrang(const std::string& chuoi){
    size_t dau = 0;
    size_t cuoi = chuoi.size();
    while (dau < cuoi && std::isspace(static_cast<unsigned char>(chuoi[dau]))) dau++;
    while (cuoi > dau && std::isspace(static_cast<unsigned char>(chuoi[cuoi-1]))) cuoi--;
    return chuoi.substr(dau, cuoi-dau);
}

std::string ChuyenChuHoa(const std::string& chuoi){
    std::string ket_qua = chuoi;
    for (char& c: ket_qua){
        c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    }
    return ket_qua;
}

bool ChuoiHopLe(const std::string& chuoi){
    for (char c: chuoi){
        if (!std::isspace(static_cast<unsigned char>(c))) return true;
    }
    return false;
}

bool HoTenHopLe(const std::string& ho_ten) {
    const size_t kDoDaiHoTenToiDa = 50;
    if (!ChuoiHopLe(ho_ten) || ho_ten.size() > kDoDaiHoTenToiDa) return false;
    bool co_chu_cai = false;
    for (char c : ho_ten) {
        const unsigned char u = static_cast<unsigned char>(c);
        // Byte >= 128 la chu cai tieng Viet co dau (UTF-8)
        if (u >= 128 || std::isalpha(u)) {
            co_chu_cai = true;
        } else if (c != ' ') {
            return false;
        }
    }
    return co_chu_cai;
}

bool ChuoiToanChuSo(const std::string& chuoi){
    if (chuoi.empty()) return false;
    for (char c: chuoi) {
        if (!std::isdigit(static_cast<unsigned char>(c))) return false;
    }
    return true;
}

bool ChuyenSoNguyen(const std::string& chuoi, int& ket_qua) {
    std::string so = CatKhoangTrang(chuoi);

    if (!ChuoiToanChuSo(so)) return false;

    try {
        size_t vi_tri = 0;
        int gia_tri = std::stoi(so, &vi_tri);

        if (vi_tri != so.size()) return false;

        ket_qua = gia_tri;
        return true;
    }
    catch (...) {
        return false;
    }
}

DanhSach<std::string> TachTruong(const std::string& dong, char phan_cach) {
    DanhSach<std::string> cac_truong;
    size_t dau = 0;
    while (true) {
        size_t vi_tri = dong.find(phan_cach, dau);
        if (vi_tri == std::string::npos){
            cac_truong.Them(dong.substr(dau));
            break;
        }
        cac_truong.Them(dong.substr(dau,vi_tri - dau));
        dau = vi_tri + 1;
    }
    return cac_truong;
}

bool NhapDong(const std::string& loi_nhac, std::string& dong){
    std::cout<<loi_nhac;
    if (!std::getline(std::cin, dong)){
        std::cin.clear();
        return false;
    }
    return true;
}

bool NhapSoTrongKhoang(const std::string& loi_nhac, int tu, int den, int& ket_qua){
    std::string dong;
    while (true){
        if (!NhapDong(loi_nhac, dong)) return false;

        int gia_tri = 0;
        if (ChuyenSoNguyen(dong, gia_tri) && gia_tri >= tu && gia_tri <= den){
            ket_qua = gia_tri;
            return true;
        }
        std::cout<<"Gia tri khong hop le. Vui long nhap lai."<<std::endl;
    }
}

bool XacNhanYN(const std::string& loi_nhac){
    std::string dong;
    if (!NhapDong(loi_nhac, dong)) return false;
    dong = CatKhoangTrang(dong);
    return dong == "Y" || dong == "y";
}

namespace {
    const size_t kDoDaiCmndCu = 9;
    const size_t kDoDaiCmndMoi = 12;
    const size_t kDoDaiNgayGio = 16; // "dd/mm/yyyy hh:mm"
}

bool KiemTraCmnd(const std::string& cmnd){
    return ChuoiToanChuSo(cmnd) &&
           (cmnd.size() == kDoDaiCmndCu || cmnd.size() == kDoDaiCmndMoi);
}

bool NgayGioHopLe(const std::string& ngay_gio){
    if (ngay_gio.size() != kDoDaiNgayGio) return false;
    if (ngay_gio[2] != '/' || ngay_gio[5] != '/' ||
       ngay_gio[10] != ' ' || ngay_gio[13] != ':') return false;
    const int vi_tri_so[] = {0, 1, 3, 4, 6, 7, 8, 9, 11, 12, 14, 15};
    for (int vi_tri: vi_tri_so){
        if (!std::isdigit(static_cast<unsigned char>(ngay_gio[vi_tri]))) {
            return false;
        }
    }
    const int ngay = std::stoi(ngay_gio.substr(0, 2));
    const int thang = std::stoi(ngay_gio.substr(3, 2));
    const int nam = std::stoi(ngay_gio.substr(6, 4));
    const int gio = std::stoi(ngay_gio.substr(11, 2));
    const int phut = std::stoi(ngay_gio.substr(14, 2));
    if (nam < 2000 || thang < 1 || thang > 12 || ngay < 1) return false;
    if (gio > 23 || phut > 59) return false;

    const int so_ngay_thang[] = {31, 28, 31, 30, 31, 30,
                                 31, 31, 30, 31, 30, 31};
    const bool nam_nhuan = (nam % 4 == 0 && nam % 100 != 0) || nam % 400 == 0;
    int so_ngay_toi_da = so_ngay_thang[thang - 1];
    if (thang == 2 && nam_nhuan) so_ngay_toi_da = 29;
    return ngay <= so_ngay_toi_da;
}

bool TruongFileHopLe(const std::string& chuoi){
    return ChuoiHopLe(chuoi) && chuoi.find('|') == std::string::npos;
}

std::string LayThuMuc(const std::string& duong_dan){
    size_t vi_tri = duong_dan.find_last_of("/\\");
    if (vi_tri == std::string::npos) return "";
    return duong_dan.substr(0, vi_tri + 1);
}
