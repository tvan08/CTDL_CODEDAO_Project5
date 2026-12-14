#include "ChuyenBayManager.h"
#include "TienIch.h"
#include <iostream>
#include <fstream>
#include <cctype>
#include "FileManager.h"
#include "GiaoDien.h"
#include "VeFile.h"

//ChuyenBayManager::ChuyenBayManager(const string& ten_file) : ten_file(ten_file) {}
namespace {
    const int kSoGheMotDong = 15;

    bool DaKetThuc(const ChuyenBay& chuyen_bay) {
        return chuyen_bay.trang_thai == kTrangThaiHuy ||
               chuyen_bay.trang_thai == kTrangThaiHoanTat;
    }

    // Vi tri cua so_ghe trong danh sach ghe trong, -1 neu khong co
    int TimGheTrong(const ChuyenBay& chuyen_bay, int so_ghe) {
        for (int i = 0; i < chuyen_bay.danh_sach_ghe_trong.KichThuoc(); i++) {
            if (chuyen_bay.danh_sach_ghe_trong.Tai(i) == so_ghe) return i;
        }
        return -1;
    }


    // Chi cho dat ve khi chuyen bay chua huy, chua hoan tat va con ghe trong
    bool KiemTraChoDatVe(const ChuyenBay& chuyen_bay,
                         std::string& thong_bao_loi) {
        if (chuyen_bay.trang_thai == kTrangThaiHuy) {
            thong_bao_loi = "Chuyen bay da bi huy!";
            return false;
        }
        if (chuyen_bay.trang_thai == kTrangThaiHoanTat) {
            thong_bao_loi = "Chuyen bay da hoan tat!";
            return false;
        }
        if (chuyen_bay.danh_sach_ghe_trong.Rong()) {
            thong_bao_loi = "Chuyen bay da het ghe trong!";
            return false;
        }
        return true;
    }
    const size_t kDoDaiMaToiDa = 10;
    const size_t kDoDaiSanBayToiDa = 30;

    // Ma chuyen bay: 1-10 ky tu, chi chu cai va chu so (ma dung lam ten file ve)
    bool MaChuyenBayHopLe(const std::string& ma) {
        if (ma.empty() || ma.size() > kDoDaiMaToiDa) return false;
        for (char c : ma) {
            if (!std::isalnum(static_cast<unsigned char>(c))) return false;
        }
        return true;
    }

    // San bay den: khong rong, khong chua '|', toi da 30 ky tu
    bool SanBayHopLe(const std::string& san_bay) {
        return TruongFileHopLe(san_bay) && san_bay.size() <= kDoDaiSanBayToiDa;
    }

    // Sao chep file nguon sang file dich (dung de sao luu)
    bool SaoLuuFile(const std::string& nguon, const std::string& dich) {
        std::ifstream vao(nguon.c_str(), std::ios::binary);
        std::ofstream ra(dich.c_str(), std::ios::binary);
        if (!vao.is_open() || !ra.is_open()) return false;
        ra << vao.rdbuf();
        ra.close();
        return !vao.bad() && !ra.fail();
    }

    // Nhap chuoi khong rong. Rong/khoang trang -> bao loi, tra ve false (huy chuc nang)
    bool NhapKhongRong(const std::string& loi_nhac, std::string& ket_qua) {
    std::string dong;
    if (!NhapDong(loi_nhac, dong)) return false;
    if (!ChuoiHopLe(dong)) {
        InThongBao("Khong duoc de trong hoac chi nhap khoang trang! "
                   "Huy chuc nang.", MAU_DO);
        return false;
    }
    ket_qua = CatKhoangTrang(dong);
    return true;
}

    // Nhap ngay gio. Sai -> bao loi, tra ve false (huy chuc nang)
// Neu gia_tri_cu khac rong thi Enter de giu nguyen.
bool NhapNgayGio(const std::string& loi_nhac, const std::string& gia_tri_cu,
                 std::string& ket_qua) {
    std::string dong;
    if (!NhapDong(loi_nhac, dong)) return false;
    dong = CatKhoangTrang(dong);
    if (dong.empty() && !gia_tri_cu.empty()) {
        ket_qua = gia_tri_cu;
        return true;
    }
    if (!NgayGioHopLe(dong)) {
        InThongBao("Ngay gio phai dung dinh dang dd/mm/yyyy hh:mm "
                   "(vd 01/11/2026 08:00)! Huy chuc nang.", MAU_DO);
        return false;
    }
    ket_qua = dong;
    return true;
}

// Nhap san bay den. Sai -> bao loi, tra ve false (huy chuc nang)
bool NhapSanBay(const std::string& loi_nhac, const std::string& gia_tri_cu,
                std::string& ket_qua) {
    std::string dong;
    if (!NhapDong(loi_nhac, dong)) return false;
    dong = CatKhoangTrang(dong);
    if (dong.empty() && !gia_tri_cu.empty()) {
        ket_qua = gia_tri_cu;
        return true;
    }
           if (!SanBayHopLe(dong)) {
        InThongBao("San bay den khong hop le (khong de trong, khong chua '|', "
                   "toi da 30 ky tu)! Huy chuc nang.", MAU_DO);
        return false;
    }
    ket_qua = dong;
    return true;
}


    void InGheTrongNoiBo(const ChuyenBay& chuyen_bay) {
        std::cout << "Ghe con trong ("
                  << chuyen_bay.danh_sach_ghe_trong.KichThuoc() << "):\n";
        for (int i = 0; i < chuyen_bay.danh_sach_ghe_trong.KichThuoc(); i++) {
            std::cout << chuyen_bay.danh_sach_ghe_trong.Tai(i)
                      << ((i + 1) % kSoGheMotDong == 0 ? "\n" : " ");
        }
        std::cout << "\n";
    }

} // namespace

ChuyenBayManager::ChuyenBayManager(const std::string& ten_file)
    : ten_file_(ten_file), may_bay_(nullptr), so_dong_bo_qua_(0) {}

void ChuyenBayManager::DatMayBay(const MayBayManager* may_bay) {
    may_bay_ = may_bay;
}

bool ChuyenBayManager::TonTaiMayBay(const std::string& so_hieu) const {
    return may_bay_ != nullptr && may_bay_->TonTai(so_hieu);
}

int ChuyenBayManager::SoChoMayBay(const std::string& so_hieu) const {
    return may_bay_ == nullptr ? -1 : may_bay_->LaySoCho(so_hieu);
}

// ===================== Tien ich dung chung =====================

std::string ChuyenBayManager::DuongDanVe(const std::string& ma_ve) const {
    return VeFile::DuongDan(LayThuMuc(ten_file_) + "Ve/", ma_ve);
}

void ChuyenBayManager::CapNhatTrangThai(ChuyenBay& chuyen_bay) {
    if (DaKetThuc(chuyen_bay)) return;
    chuyen_bay.trang_thai = chuyen_bay.danh_sach_ghe_trong.Rong()
                                ? kTrangThaiHetVe : kTrangThaiConVe;
}

const DanhSach<ChuyenBay>& ChuyenBayManager::LayDanhSach() const {
    return ds_chuyen_bay_;
}

int ChuyenBayManager::SoDongBoQua() const { return so_dong_bo_qua_; }

int ChuyenBayManager::TimViTri(const std::string& ma_chuyen_bay) const {
    const std::string ma = ChuyenChuHoa(CatKhoangTrang(ma_chuyen_bay));
    for (int i = 0; i < ds_chuyen_bay_.KichThuoc(); i++) {
        if (ds_chuyen_bay_.Tai(i).ma_chuyen_bay == ma) return i;
    }
    return -1;
}

const ChuyenBay* ChuyenBayManager::TimChuyenBay(
    const std::string& ma_chuyen_bay) const {
    int vi_tri = TimViTri(ma_chuyen_bay);
    return vi_tri == -1 ? nullptr : &ds_chuyen_bay_.Tai(vi_tri);
}

ChuyenBay* ChuyenBayManager::TimChuyenBay(const std::string& ma_chuyen_bay) {
    int vi_tri = TimViTri(ma_chuyen_bay);
    return vi_tri == -1 ? nullptr : &ds_chuyen_bay_.Tai(vi_tri);
}

// ===================== Doc / ghi file =====================

bool ChuyenBayManager::TaoTuDong(const std::string& dong, ChuyenBay& chuyen_bay) const {
    DanhSach<std::string> truong = TachTruong(dong, '|');
    if (truong.KichThuoc() != 5) return false;

    const std::string ma = ChuyenChuHoa(CatKhoangTrang(truong.Tai(0)));
    const std::string so_hieu = ChuyenChuHoa(CatKhoangTrang(truong.Tai(1)));
    const std::string ngay_gio = CatKhoangTrang(truong.Tai(2));
    const std::string san_bay = CatKhoangTrang(truong.Tai(3));
    int trang_thai = 0;

    if (!MaChuyenBayHopLe(ma) || !SanBayHopLe(san_bay)) return false;
    if (TimViTri(ma) != -1) return false;         // ma chuyen bay phai duy nhat
    if (!TonTaiMayBay(so_hieu)) return false;  // may bay phai co trong file
    if (!NgayGioHopLe(ngay_gio)) return false;
    if (!ChuyenSoNguyen(truong.Tai(4), trang_thai) ||
        trang_thai < kTrangThaiHuy || trang_thai > kTrangThaiHoanTat) {
        return false;
    }

    const int so_cho = SoChoMayBay(so_hieu);
    if (so_cho < 1) return false;

    chuyen_bay.ma_chuyen_bay = ma;
    chuyen_bay.so_hieu_may_bay = so_hieu;
    chuyen_bay.ngay_khoi_hanh = ngay_gio;
    chuyen_bay.san_bay_den = san_bay;
    chuyen_bay.trang_thai = trang_thai;

    // Ghe trong: 1 den so cho, roi bo cac ghe da co ve
    for (int so_ghe = 1; so_ghe <= so_cho; so_ghe++) {
        chuyen_bay.danh_sach_ghe_trong.Them(so_ghe);
    }
    for (int so_ghe = 1; so_ghe <= so_cho; so_ghe++) {
        Ve ve;
        const std::string duong_dan_ve =
            DuongDanVe(VeFile::TaoMaVe(ma, so_ghe));
        if (!VeFile::Doc(duong_dan_ve, ma, so_ghe, ve)) continue;
        int vi_tri = TimGheTrong(chuyen_bay, so_ghe);
        chuyen_bay.danh_sach_ghe_trong.Xoa(vi_tri);
        chuyen_bay.danh_sach_ve.Them(ve);
    }
    CapNhatTrangThai(chuyen_bay);  // trang thai phai khop voi so ghe thuc te
    return true;
}
// File ChuyenBay.txt: MaChuyenBay|SoHieuMayBay|NgayKhoiHanh|SanBayDen|TrangThai
bool ChuyenBayManager::TaiDuLieu() {
    DanhSach<std::string> cac_dong;
    if (!FileManager::DocCacDong(ten_file_, cac_dong)) return false;

    ds_chuyen_bay_.XoaTatCa();
    so_dong_bo_qua_ = 0;
    for (const std::string& dong : cac_dong) {
        ChuyenBay chuyen_bay;
        if (!TaoTuDong(dong, chuyen_bay)) {
            ++so_dong_bo_qua_;
            continue;
        }
        ds_chuyen_bay_.Them(chuyen_bay);
    }
    // Sao luu truoc khi LuuDuLieu() ghi de, de khong mat dong bi bo qua
    if (so_dong_bo_qua_ > 0) SaoLuuFile(ten_file_, ten_file_ + ".bak");
    return true;
}

bool ChuyenBayManager::LuuDuLieu() const {
    std::ofstream file(ten_file_);
    if (!file.is_open()) return false;
    for (int i = 0; i < ds_chuyen_bay_.KichThuoc(); i++) {
        const ChuyenBay& cb = ds_chuyen_bay_.Tai(i);
        file << cb.ma_chuyen_bay << "|" << cb.so_hieu_may_bay << "|"
             << cb.ngay_khoi_hanh << "|" << cb.san_bay_den << "|"
             << cb.trang_thai << '\n';
    }
    file.close();
    return !file.fail();
}

// ===================== Quan ly chuyen bay =====================

void ChuyenBayManager::Them() {
    std::string ma;
    if (!NhapKhongRong("Nhap ma chuyen bay: ", ma)) return;
       ma = ChuyenChuHoa(ma);
    if (!MaChuyenBayHopLe(ma)) {
        InThongBao("Ma chuyen bay chi gom chu cai va chu so, dai 1-10 ky tu! "
                   "Huy chuc nang.", MAU_DO);
        return;
    }
    if (TimViTri(ma) != -1) {
        InThongBao("Ma chuyen bay da ton tai!", MAU_DO);
        return;
    }

    std::string so_hieu;
    if (!NhapKhongRong("Nhap so hieu may bay: ", so_hieu)) return;
    so_hieu = ChuyenChuHoa(so_hieu);
    if (!TonTaiMayBay(so_hieu)) {
        InThongBao("May bay khong ton tai trong danh sach may bay!", MAU_DO);
        return;
    }

    std::string ngay_gio;
    if (!NhapNgayGio("Nhap ngay gio khoi hanh (dd/mm/yyyy hh:mm): ", "",
                     ngay_gio)) return;
    std::string san_bay;
    if (!NhapSanBay("Nhap san bay den: ", "", san_bay)) return;

    ChuyenBay chuyen_bay;
    chuyen_bay.ma_chuyen_bay = ma;
    chuyen_bay.so_hieu_may_bay = so_hieu;
    chuyen_bay.ngay_khoi_hanh = ngay_gio;
    chuyen_bay.san_bay_den = san_bay;
    chuyen_bay.trang_thai = kTrangThaiConVe;
    const int so_cho = SoChoMayBay(so_hieu);
    for (int so_ghe = 1; so_ghe <= so_cho; so_ghe++) {
        chuyen_bay.danh_sach_ghe_trong.Them(so_ghe);
    }

    ds_chuyen_bay_.Them(chuyen_bay);
    if (!LuuDuLieu()) {
        ds_chuyen_bay_.Xoa(ds_chuyen_bay_.KichThuoc() - 1);
        InThongBao("Loi ghi file! Khong the them chuyen bay.", MAU_DO);
        return;
    }
    InThongBao("Them chuyen bay thanh cong!", MAU_XANH_LA);
}

void ChuyenBayManager::Sua() {
    std::string ma;
    if (!NhapKhongRong("Nhap ma chuyen bay can sua: ", ma)) return;
    int vi_tri = TimViTri(ma);
    if (vi_tri == -1) {
        InThongBao("Khong tim thay chuyen bay!", MAU_DO);
        return;
    }
    const ChuyenBay ban_cu = ds_chuyen_bay_.Tai(vi_tri);
    if (DaKetThuc(ban_cu)) {
        InThongBao("Khong the sua: chuyen bay da huy hoac da hoan tat!",
                   MAU_DO);
        return;
    }

    std::cout << "Ngay gio khoi hanh hien tai: " << ban_cu.ngay_khoi_hanh
              << "\n";
    std::cout << "San bay den hien tai: " << ban_cu.san_bay_den << "\n";
    std::string ngay_gio;
    if (!NhapNgayGio("Nhap ngay gio moi (Enter de giu nguyen): ",
                     ban_cu.ngay_khoi_hanh, ngay_gio)) return;
    std::string san_bay;
    if (!NhapSanBay("Nhap san bay den moi (Enter de giu nguyen): ",
                    ban_cu.san_bay_den, san_bay)) return;

    if (ngay_gio == ban_cu.ngay_khoi_hanh && san_bay == ban_cu.san_bay_den) {
        InThongBao("Khong co thay doi nao.", MAU_VANG);
        return;
    }
    ds_chuyen_bay_.Tai(vi_tri).ngay_khoi_hanh = ngay_gio;
    ds_chuyen_bay_.Tai(vi_tri).san_bay_den = san_bay;
    if (!LuuDuLieu()) {
        ds_chuyen_bay_.Tai(vi_tri) = ban_cu;
        InThongBao("Loi ghi file! Khong the cap nhat chuyen bay.", MAU_DO);
        return;
    }
    InThongBao("Sua chuyen bay thanh cong!", MAU_XANH_LA);
}

void ChuyenBayManager::Huy() { DoiTrangThai(kTrangThaiHuy); }

void ChuyenBayManager::HoanTat() { DoiTrangThai(kTrangThaiHoanTat); }

void ChuyenBayManager::DoiTrangThai(int trang_thai_moi) {
    const bool la_huy = (trang_thai_moi == kTrangThaiHuy);
    std::string ma;
    if (!NhapKhongRong(la_huy ? "Nhap ma chuyen bay can huy: "
                              : "Nhap ma chuyen bay hoan tat: ", ma)) return;
    int vi_tri = TimViTri(ma);
    if (vi_tri == -1) {
        InThongBao("Khong tim thay chuyen bay!", MAU_DO);
        return;
    }
    const ChuyenBay ban_cu = ds_chuyen_bay_.Tai(vi_tri);
    if (ban_cu.trang_thai == trang_thai_moi) {
        InThongBao(la_huy ? "Chuyen bay da duoc huy truoc do!"
                          : "Chuyen bay da hoan tat truoc do!", MAU_VANG);
        return;
    }
    if (DaKetThuc(ban_cu)) {  // da o trang thai cuoi khac (huy <-> hoan tat)
        InThongBao("Khong the doi trang thai: chuyen bay da huy hoac "
                   "da hoan tat!", MAU_DO);
        return;
    }
    if (!XacNhanYN(std::string(la_huy ? "Ban co chac chan muon huy chuyen bay "
                                      : "Xac nhan hoan tat chuyen bay ")
                   + ban_cu.ma_chuyen_bay + "? (Y/N): ")) {
        InThongBao("Da huy thao tac.", MAU_VANG);
        return;
    }
    ds_chuyen_bay_.Tai(vi_tri).trang_thai = trang_thai_moi;
    if (!LuuDuLieu()) {
        ds_chuyen_bay_.Tai(vi_tri) = ban_cu;
        InThongBao("Loi ghi file! Khong the cap nhat trang thai.", MAU_DO);
        return;
    }
    InThongBao(la_huy ? "Huy chuyen bay thanh cong!"
                      : "Da danh dau chuyen bay hoan tat!", MAU_XANH_LA);
}

// ===================== Dat ve =====================

bool ChuyenBayManager::TaoVe(const std::string& ma_chuyen_bay,
                             const std::string& cmnd,
                             const std::string& ho_ten, int so_ghe,
                             Ve& ve_moi, std::string& thong_bao_loi) {
    const std::string ma = ChuyenChuHoa(CatKhoangTrang(ma_chuyen_bay));
    const std::string cmnd_sach = CatKhoangTrang(cmnd);
    const std::string ho_ten_sach = CatKhoangTrang(ho_ten);

    if (!ChuoiHopLe(ma) || !ChuoiHopLe(cmnd_sach) || !ChuoiHopLe(ho_ten_sach)) {
        thong_bao_loi = "Khong duoc de trong hoac chi nhap khoang trang!";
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

    ChuyenBay* chuyen_bay = TimChuyenBay(ma);
    if (chuyen_bay == nullptr) {
        thong_bao_loi = "Khong tim thay chuyen bay!";
        return false;
    }
    if (!KiemTraChoDatVe(*chuyen_bay, thong_bao_loi)) return false;

    const int vi_tri_ghe = TimGheTrong(*chuyen_bay, so_ghe);
    if (vi_tri_ghe == -1) {
        thong_bao_loi = "Ghe so " + std::to_string(so_ghe) +
                        " khong ton tai hoac da co nguoi dat!";
        return false;
    }
    for (int i = 0; i < chuyen_bay->danh_sach_ve.KichThuoc(); i++) {
        if (chuyen_bay->danh_sach_ve.Tai(i).cmnd == cmnd_sach) {
            thong_bao_loi = "Khach hang nay da co ve tren chuyen bay!";
            return false;
        }
    }

    Ve ve;
    ve.ma_ve = VeFile::TaoMaVe(chuyen_bay->ma_chuyen_bay, so_ghe);
    ve.ma_chuyen_bay = chuyen_bay->ma_chuyen_bay;
    ve.cmnd = cmnd_sach;
    ve.ho_ten = ho_ten_sach;
    ve.so_ghe = so_ghe;

    // Ghi file ve truoc; neu loi o buoc sau thi hoan tac lai
    if (!VeFile::Ghi(DuongDanVe(ve.ma_ve), ve)) {
        thong_bao_loi = "Loi ghi file ve! Khong the dat ve.";
        return false;
    }
    const ChuyenBay ban_cu = *chuyen_bay;
    chuyen_bay->danh_sach_ve.Them(ve);
    chuyen_bay->danh_sach_ghe_trong.Xoa(vi_tri_ghe);
    CapNhatTrangThai(*chuyen_bay);
    if (!LuuDuLieu()) {
        *chuyen_bay = ban_cu;
        VeFile::Xoa(DuongDanVe(ve.ma_ve));
        thong_bao_loi = "Loi ghi file chuyen bay! Khong the dat ve.";
        return false;
    }
    ve_moi = ve;
    return true;
}

bool ChuyenBayManager::TraVe(const std::string& ma_ve,
                             Ve& ve_da_tra,
                             std::string& thong_bao_loi) {
    const std::string ma_can_tim = ChuyenChuHoa(CatKhoangTrang(ma_ve));
    if (ma_can_tim.empty()) {
        thong_bao_loi = "Ma ve khong duoc de trong!";
        return false;
    }

    ChuyenBay* chuyen_bay = nullptr;
    int vi_tri_ve = -1;
    for (int i = 0; i < ds_chuyen_bay_.KichThuoc() && vi_tri_ve == -1; ++i) {
        ChuyenBay& cb = ds_chuyen_bay_.Tai(i);
        for (int j = 0; j < cb.danh_sach_ve.KichThuoc(); ++j) {
            if (ChuyenChuHoa(cb.danh_sach_ve.Tai(j).ma_ve) == ma_can_tim) {
                chuyen_bay = &cb;
                vi_tri_ve = j;
                break;
            }
        }
    }
    if (chuyen_bay == nullptr) {
        thong_bao_loi = "Khong tim thay ma ve trong he thong!";
        return false;
    }
    // Chuyen bay bi huy van duoc phep tra ve; chi cam tra ve khi da hoan tat.
    if (chuyen_bay->trang_thai == kTrangThaiHoanTat) {
        thong_bao_loi = "Khong the tra ve: chuyen bay da hoan tat!";
        return false;
    }

    const ChuyenBay ban_cu = *chuyen_bay;
    const Ve ve = chuyen_bay->danh_sach_ve.Tai(vi_tri_ve);
    const std::string duong_dan_ve = DuongDanVe(ve.ma_ve);

    // Xoa file ve truoc; neu cac buoc cap nhat sau do that bai thi ghi lai ve.
    if (!VeFile::Xoa(duong_dan_ve)) {
        thong_bao_loi = "Khong the xoa file ve. Ve chua duoc tra!";
        return false;
    }

    chuyen_bay->danh_sach_ve.Xoa(vi_tri_ve);
    int vi_tri_chen = 0;
    while (vi_tri_chen < chuyen_bay->danh_sach_ghe_trong.KichThuoc() &&
           chuyen_bay->danh_sach_ghe_trong.Tai(vi_tri_chen) < ve.so_ghe) {
        ++vi_tri_chen;
    }
    if (!chuyen_bay->danh_sach_ghe_trong.Chen(vi_tri_chen, ve.so_ghe)) {
        *chuyen_bay = ban_cu;
        VeFile::Ghi(duong_dan_ve, ve);
        thong_bao_loi = "Khong the cap nhat danh sach ghe trong; da hoan tac ve.";
        return false;
    }
    CapNhatTrangThai(*chuyen_bay);

    if (!LuuDuLieu()) {
        *chuyen_bay = ban_cu;
        const bool phuc_hoi_ve = VeFile::Ghi(duong_dan_ve, ve);
        const bool phuc_hoi_chuyen_bay = LuuDuLieu();
        thong_bao_loi = "Loi luu chuyen bay, thao tac tra ve da duoc hoan tac";
        if (!phuc_hoi_ve || !phuc_hoi_chuyen_bay) {
            thong_bao_loi += ", nhung can kiem tra lai file du lieu!";
        }
        return false;
    }

    ve_da_tra = ve;
    return true;
}

void ChuyenBayManager::InGheTrong(const ChuyenBay& chuyen_bay) const {
    InGheTrongNoiBo(chuyen_bay);
}

int ChuyenBayManager::DemSoChuyenBay(const std::string& so_hieu_may_bay) const {
    const std::string so_hieu = ChuyenChuHoa(CatKhoangTrang(so_hieu_may_bay));
    int dem = 0;
    for (int i = 0; i < ds_chuyen_bay_.KichThuoc(); ++i) {
        const ChuyenBay& cb = ds_chuyen_bay_.Tai(i);
        if (cb.so_hieu_may_bay == so_hieu &&
            cb.trang_thai == kTrangThaiHoanTat) ++dem;
    }
    return dem;
}

// ===================== RangBuocMayBay =====================

// Tinh ca chuyen da huy/hoan tat vi chuyen bay van tham chieu so hieu may bay
bool ChuyenBayManager::MayBayDangSuDung(const std::string& so_hieu) const {
    for (int i = 0; i < ds_chuyen_bay_.KichThuoc(); i++) {
        if (ds_chuyen_bay_.Tai(i).so_hieu_may_bay == so_hieu) return true;
    }
    return false;
}

int ChuyenBayManager::LaySoGheDaDungToiDa(const std::string& so_hieu) const {
    int so_ghe_toi_da = 0;
    for (int i = 0; i < ds_chuyen_bay_.KichThuoc(); i++) {
        const ChuyenBay& cb = ds_chuyen_bay_.Tai(i);
        if (cb.so_hieu_may_bay != so_hieu) continue;
        for (int j = 0; j < cb.danh_sach_ve.KichThuoc(); j++) {
            if (cb.danh_sach_ve.Tai(j).so_ghe > so_ghe_toi_da) {
                so_ghe_toi_da = cb.danh_sach_ve.Tai(j).so_ghe;
            }
        }
    }
    return so_ghe_toi_da;
}

void ChuyenBayManager::DongBoSoCho(const std::string& so_hieu, int so_cho_moi) {
    for (int i = 0; i < ds_chuyen_bay_.KichThuoc(); i++) {
        ChuyenBay& cb = ds_chuyen_bay_.Tai(i);
        if (cb.so_hieu_may_bay != so_hieu) continue;

        // Ghế trống = các ghế 1..so_cho_moi chưa có vé
        cb.danh_sach_ghe_trong.XoaTatCa();
        for (int ghe = 1; ghe <= so_cho_moi; ghe++) {
            bool da_ban = false;
            for (int j = 0; j < cb.danh_sach_ve.KichThuoc(); j++) {
                if (cb.danh_sach_ve.Tai(j).so_ghe == ghe) {
                    da_ban = true;
                    break;
                }
            }
            if (!da_ban) cb.danh_sach_ghe_trong.Them(ghe);
        }

        // Chỉ đổi giữa "còn vé" và "hết vé"; không đụng chuyến hủy/hoàn tất
        if (cb.trang_thai == kTrangThaiConVe || cb.trang_thai == kTrangThaiHetVe) {
            cb.trang_thai =
                cb.danh_sach_ghe_trong.Rong() ? kTrangThaiHetVe : kTrangThaiConVe;
        }
    }
    LuuDuLieu();
}

bool ChuyenBayManager::CoTheDatVe(const ChuyenBay& chuyen_bay,
                                  std::string& thong_bao_loi) {
    return KiemTraChoDatVe(chuyen_bay, thong_bao_loi);
}

bool ChuyenBayManager::KhachDaCoVe(const ChuyenBay& chuyen_bay,
                                   const std::string& cmnd) {
    for (int i = 0; i < chuyen_bay.danh_sach_ve.KichThuoc(); ++i) {
        if (chuyen_bay.danh_sach_ve.Tai(i).cmnd == cmnd) return true;
    }
    return false;
}
