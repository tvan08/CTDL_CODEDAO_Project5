#include "DangNhap.h"
#include <conio.h>
#include <iostream>
#include "GiaoDien.h"
#include "MatKhau.h"
#include "TienIch.h"

namespace {
const int kSoLanSaiToiDa = 3;
const int kPhimEsc = 27;
const int kPhimBoQua = -2;  // phim dac biet (mui ten, F1...) can bo qua
}  // namespace

DangNhapManager::DangNhapManager(const DanhSach<Admin>& ds_admin)
    : ds_admin_(ds_admin) {}

int DangNhapManager::DocPhim() {
    int c = _getch();
    // Phim mui ten / F1.. gui 2 ma lien tiep (0 hoac 224, roi ma thu hai)
    if (c == 0 || c == 224) {
        _getch();
        return kPhimBoQua;
    }
    return c;
}

bool DangNhapManager::NhapChuoiAnToan(std::string& ket_qua, bool an_mat_khau) {
    ket_qua.clear();
    while (true) {
        int phim = DocPhim();
        if (phim == kPhimEsc) {
            std::cout << "\n";
            return false;
        }
        if (phim == kPhimBoQua) continue;
        if (phim == 13 || phim == 10) {  // Enter
            std::cout << "\n";
            return true;
        }
        if (phim == 8 || phim == 127) {  // Backspace
            if (!ket_qua.empty()) {
                ket_qua.pop_back();
                std::cout << "\b \b";
            }
        } else if (phim >= 32 && phim <= 126) {  // ky tu in duoc
            ket_qua += static_cast<char>(phim);
            std::cout << (an_mat_khau ? '*' : static_cast<char>(phim));
        }
    }
}

bool DangNhapManager::KiemTraTaiKhoan(const std::string& ten_dang_nhap,
                                      const std::string& mat_khau) const {
    for (int i = 0; i < ds_admin_.KichThuoc(); ++i) {
        const Admin& a = ds_admin_.Tai(i);
        if (a.ten_dang_nhap == ten_dang_nhap &&
            a.mat_khau == HashMatKhau(ten_dang_nhap, mat_khau)) return true;
    }
    return false;
}

void DangNhapManager::VeKhungDangNhap() const {
    const std::string tieu_de = "DANG NHAP HE THONG";
    const int kSoSao = 21;  // dong sao: "* * * ... *"
    const int kRong = kSoSao * 2 - 1;
    const int du = kRong - 2 - static_cast<int>(tieu_de.size());

    std::string dong_sao;
    for (int i = 0; i < kSoSao; ++i) {
        dong_sao += (i == 0 ? "*" : " *");
    }

    std::cout << "\n";
    GiaoDien::DatMau(MauSac::Vang);
    std::cout << dong_sao << "\n";
    std::cout << "*";
    GiaoDien::DatMau(MauSac::XanhLa);
    std::cout << std::string(du / 2, ' ') << tieu_de << std::string(du - du / 2, ' ');
    GiaoDien::DatMau(MauSac::Vang);
    std::cout << "*\n";
    std::cout << dong_sao << "\n";
    GiaoDien::DatMau(MauSac::MacDinh);
    std::cout << "\n";
}

KetQuaDangNhap DangNhapManager::DangNhap() const {
    std::string thong_bao_loi;

    for (int lan = 1; lan <= kSoLanSaiToiDa; ++lan) {
        // Moi lan nhap lai deu xoa man hinh, tranh in lap tieu de
        GiaoDien::XoaManHinh();
        VeKhungDangNhap();
        if (!thong_bao_loi.empty()) {
            GiaoDien::InThongBao(thong_bao_loi + "\n", MauSac::Do);
        }
        GiaoDien::InThongBao("(Nhan ESC de thoat he thong)\n", MauSac::Vang);

        std::string ten_dang_nhap;
        std::string mat_khau;

        GiaoDien::DatMau(MauSac::XanhLa);
        std::cout << "    User    : ";
        GiaoDien::DatMau(MauSac::MacDinh);
        if (!NhapChuoiAnToan(ten_dang_nhap, false)) return KetQuaDangNhap::HuyBoESC;

        GiaoDien::DatMau(MauSac::XanhLa);
        std::cout << "    Password: ";
        GiaoDien::DatMau(MauSac::MacDinh);
        if (!NhapChuoiAnToan(mat_khau, true)) return KetQuaDangNhap::HuyBoESC;

        if (KiemTraTaiKhoan(CatKhoangTrang(ten_dang_nhap), mat_khau)) {
            return KetQuaDangNhap::ThanhCong;
        }

        if (lan < kSoLanSaiToiDa) {
            thong_bao_loi = "Sai user hoac password. Con " +
                            std::to_string(kSoLanSaiToiDa - lan) + " lan thu.";
        }
    }
    return KetQuaDangNhap::SaiQuaSoLan;
}
