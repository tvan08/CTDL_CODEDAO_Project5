#include "KhachChoManager.h"
#include "FileManager.h"
#include "TienIch.h"
#include <fstream>
#include <limits>

KhachChoManager::KhachChoManager(const std::string& ten_file)
    : ten_file_(ten_file), stt_tiep_theo_(1) {}

bool KhachChoManager::TaiDuLieu() {
    if (!FileManager::DocKhachHang(ten_file_, ds_khach_cho_)) return false;
    int max_stt = 0;
    for (int i = 0; i < ds_khach_cho_.KichThuoc(); ++i)
        if (ds_khach_cho_.Tai(i).stt > max_stt) max_stt = ds_khach_cho_.Tai(i).stt;
    stt_tiep_theo_ = max_stt == std::numeric_limits<int>::max() ? max_stt : max_stt + 1;

    // Tep phu luu bo dem de STT khong bi dung lai sau khi khach cuoi cung roi hang.
    std::ifstream f((ten_file_ + ".nextstt").c_str());
    int da_luu = 0;
    if (f >> da_luu && da_luu > stt_tiep_theo_) stt_tiep_theo_ = da_luu;
    return true;
}

bool KhachChoManager::LuuSttTiepTheo(int stt) const {
    std::ofstream f((ten_file_ + ".nextstt").c_str(), std::ios::trunc);
    if (!f.is_open()) return false;
    f << stt << '\n';
    f.close();
    return !f.fail();
}

bool KhachChoManager::LuuDuLieu() const {
    return FileManager::GhiKhachHang(ten_file_, ds_khach_cho_);
}

const DanhSach<KhachHang>& KhachChoManager::LayDanhSach() const {
    return ds_khach_cho_;
}

DanhSach<KhachHang>& KhachChoManager::LayDanhSach() {
    return ds_khach_cho_;
}

int KhachChoManager::TimViTriTheoStt(int stt) const {
    for (int i = 0; i < ds_khach_cho_.KichThuoc(); ++i) {
        if (ds_khach_cho_.Tai(i).stt == stt) return i;
    }
    return -1;
}

const KhachHang* KhachChoManager::TimTheoStt(int stt) const {
    const int vi_tri = TimViTriTheoStt(stt);
    return vi_tri < 0 ? nullptr : &ds_khach_cho_.Tai(vi_tri);
}

bool KhachChoManager::Xoa(int vi_tri) {
    return ds_khach_cho_.Xoa(vi_tri);
}

bool KhachChoManager::ThemKhach(const std::string& cmnd, const std::string& ho_ten,
                                const std::string& ma_chuyen_bay, KhachHang& khach_moi,
                                std::string& thong_bao_loi) {
    const std::string cmnd_sach = CatKhoangTrang(cmnd);
    const std::string ho_ten_sach = CatKhoangTrang(ho_ten);
    const std::string ma_cb_sach = ChuyenChuHoa(CatKhoangTrang(ma_chuyen_bay));

    if (!ChuoiHopLe(cmnd_sach) || !ChuoiHopLe(ho_ten_sach)) {
        thong_bao_loi = "Khong duoc de trong hoac chi nhap khoang trang!";
        return false;
    }
    if (!ChuoiHopLe(ma_cb_sach) || ma_cb_sach.find('|') != std::string::npos) {
        thong_bao_loi = "Ma chuyen bay khong hop le!";
        return false;
    }
    if (!KiemTraCmnd(cmnd_sach)) {
        thong_bao_loi = "CMND phai gom 9 hoac 12 chu so!";
        return false;
    }
    if (!HoTenHopLe(ho_ten_sach)) {
        thong_bao_loi = "Ho ten chi gom chu cai va khoang trang (toi da 50 ky tu)!";
        return false;
    }

    // Moi CMND duoc co nhieu yeu cau, nhung khong duoc trung cung chuyen bay.
    for (int i = 0; i < ds_khach_cho_.KichThuoc(); ++i) {
        const KhachHang& kh = ds_khach_cho_.Tai(i);
        if (kh.cmnd == cmnd_sach && kh.ma_chuyen_bay == ma_cb_sach) {
            thong_bao_loi = "CMND nay da co trong danh sach cho (STT " +
                            std::to_string(kh.stt) + ")!";
            return false;
        }
    }
    if (stt_tiep_theo_ <= 0 || stt_tiep_theo_ == std::numeric_limits<int>::max()) {
        thong_bao_loi = "Da vuot gioi han STT, khong the them khach moi!";
        return false;
    }

    KhachHang khach;
    khach.stt = stt_tiep_theo_;
    khach.ma_chuyen_bay = ma_cb_sach;
    khach.cmnd = cmnd_sach;
    khach.ho_ten = ho_ten_sach;

    // Ghi bo dem truoc de neu chuong trinh dung dot ngot thi STT cung khong lap lai.
    if (!LuuSttTiepTheo(stt_tiep_theo_ + 1)) {
        thong_bao_loi = "Khong the luu bo dem STT! Khong the dat ve.";
        return false;
    }
    ds_khach_cho_.Them(khach);
    if (!LuuDuLieu()) {
        ds_khach_cho_.Xoa(ds_khach_cho_.KichThuoc() - 1);
        ++stt_tiep_theo_; // khong tai su dung STT da cap phat
        LuuSttTiepTheo(stt_tiep_theo_);
        thong_bao_loi = "Loi ghi file khach hang! Khong the dat ve.";
        return false;
    }
    ++stt_tiep_theo_;
    khach_moi = khach;
    return true;
}
