#include "MayBayManager.h"
#include "FileManager.h"
#include "GiaoDien.h"
#include "TienIch.h"
#include <iostream>
#include <iomanip>
#include <cctype>

namespace {
    std::string ChuanHoaSoHieu(const std::string& so_hieu){
        return ChuyenChuHoa(CatKhoangTrang(so_hieu));
    }


    // Doc va kiem tra so cho tu mot dong nhap. Sai thi bao loi va tra ve false
    // (huy chuc nang dang thuc hien, theo yeu cau cua de bai)
    bool KiemTraSoCho(const std::string& dong, int& ket_qua) {
        int gia_tri = 0;
        if (!ChuyenSoNguyen(dong, gia_tri) || gia_tri < 1 || gia_tri > kSoChoToiDa) {
            GiaoDien::InThongBao(
                "So cho phai la so nguyen tu 1 den " + std::to_string(kSoChoToiDa) + "!",
                MauSac::Do);
            return false;
        }
        ket_qua = gia_tri;
        return true;
    }

    // Nhap so cho moi, nhan Enter de giu nguyen gia tri hien tai
    // Tra ve false khi het du lieu nhap hoac nhap sai
    bool NhapSoChoMoi(int hien_tai, int& ket_qua) {
        std::string dong;
        if (!NhapDong("Nhap so cho moi (Enter de giu nguyen): ", dong)) return false;
        dong = CatKhoangTrang(dong);
        if (dong.empty()) {
            ket_qua = hien_tai;
            return true;
        }
        return KiemTraSoCho(dong, ket_qua);
    }
} // namespace

MayBayManager::MayBayManager(const std::string& ten_file)
    : ten_file_(ten_file), rang_buoc_(nullptr) {}

bool MayBayManager::TaiDuLieu() {
    int so_dong_bo_qua = 0;

    if (!FileManager::DocMayBay(
        ten_file_, ds_may_bay_, so_dong_bo_qua)) {
        return false;
    }

    if (so_dong_bo_qua > 0) {
        GiaoDien::InThongBao(
            "Bo qua " + std::to_string(so_dong_bo_qua) +
            " dong loi. Hay kiem tra file MayBay.txt.bak",
            MauSac::Vang
        );
        GiaoDien::DungDeTiepTuc();

    }

    return true;
}

bool MayBayManager::LuuDuLieu() const{
    return FileManager::GhiMayBay(ten_file_, ds_may_bay_);
}

int MayBayManager::TimViTri(const std::string& so_hieu) const{
    for (int i = 0; i < ds_may_bay_.KichThuoc(); i++){
        if (ds_may_bay_.Tai(i).so_hieu == so_hieu) return i;
    }
    return -1;
}

bool MayBayManager::TonTai(const std::string& so_hieu) const{
    return TimViTri(ChuanHoaSoHieu(so_hieu)) !=-1;
}

int MayBayManager::LaySoCho(const std::string& so_hieu) const{
    int vi_tri = TimViTri(ChuanHoaSoHieu(so_hieu));
    if (vi_tri == -1) return -1;
    return ds_may_bay_.Tai(vi_tri).so_cho;
}

const DanhSach<MayBay>& MayBayManager::LayDanhSach() const{
    return ds_may_bay_;
}

void MayBayManager::DatRangBuoc(RangBuocMayBay* rang_buoc){
    rang_buoc_ = rang_buoc;
}

void MayBayManager::HienThi()const {
    if (ds_may_bay_.Rong()){
        GiaoDien::InThongBao("Danh sach may bay rong!", MauSac::Vang);
        return;
    }

    std::cout<<"\n";
    GiaoDien::DatMau(MauSac::XanhNgoc);
    std::cout<<std::left<<std::setw(6)<<"STT"<<std::setw(15)<<"So Hieu"
             <<std::setw(10)<<"So Cho"<<"\n";
    GiaoDien::DatMau(MauSac::MacDinh);
    std::cout<<std::string(31, '-')<<"\n";
    for (int i = 0; i < ds_may_bay_.KichThuoc(); i++){
        const MayBay& may_bay = ds_may_bay_.Tai(i);
        std::cout<<std::left<<std::setw(6)<<(i+1)<<std::setw(15)<<may_bay.so_hieu
                 <<std::setw(10)<<may_bay.so_cho<<"\n";
    }
    std::cout<<"Tong so may bay: "<<ds_may_bay_.KichThuoc()<<"\n";
}

// Them may bay
void MayBayManager::Them(){
    if (!ds_may_bay_.Rong()) HienThi(); // cho nguoi dung thay cac so hieu da co
    std::cout<<"\n";
    std::string so_hieu;
    if (!NhapDong("Nhap so hieu may bay: ", so_hieu)) return;
    so_hieu = ChuanHoaSoHieu(so_hieu);

    std::string thong_bao;
    if (!SoHieuHopLe(so_hieu, thong_bao)) {
        GiaoDien::InThongBao(thong_bao, MauSac::Do);
        return;
    }
    if (TimViTri(so_hieu) != -1){
        GiaoDien::InThongBao("So hieu da ton tai!", MauSac::Do);
        return;
    }

    std::string dong_so_cho;
    if (!NhapDong("Nhap so cho (1-" + std::to_string(kSoChoToiDa) + "): ", dong_so_cho)) return;
    int so_cho = 0;
    if (!KiemTraSoCho(CatKhoangTrang(dong_so_cho), so_cho)) return;

    MayBay may_bay;
    may_bay.so_hieu = so_hieu;
    may_bay.so_cho = so_cho;
    ds_may_bay_.Them(may_bay);

    if (!LuuDuLieu()){
        ds_may_bay_.Xoa(ds_may_bay_.KichThuoc() - 1);
        GiaoDien::InThongBao("Loi ghi file! Khong the them may bay.", MauSac::Do);
        return;
    }
    GiaoDien::InThongBao("Them may bay thanh cong!", MauSac::XanhLa);
}

bool MayBayManager::KiemTraSua(const MayBay& cu, const MayBay& moi) const{
    const bool doi_so_hieu = (moi.so_hieu != cu.so_hieu);

    if (doi_so_hieu){
        if (TimViTri(moi.so_hieu) != -1){
            GiaoDien::InThongBao("So hieu moi da ton tai!", MauSac::Do);
            return false;
        }
        if (rang_buoc_ != nullptr && rang_buoc_ ->MayBayDangSuDung(cu.so_hieu)){
            GiaoDien::InThongBao(
                "Khong the doi so hieu: may bay dang duoc chuyen bay su dung!", MauSac::Do);
            return false;
        }
    }

    if (moi.so_cho != cu.so_cho && rang_buoc_ != nullptr) {

        int ghe_da_dung = rang_buoc_->LaySoGheDaDungToiDa(cu.so_hieu);

        if (moi.so_cho < ghe_da_dung) {

            GiaoDien::InThongBao(
                "Khong the giam so cho: da co ve o ghe so " + std::to_string(ghe_da_dung) +
                ", so cho moi phai >= " + std::to_string(ghe_da_dung) + "!",
                MauSac::Do);

            return false;
        }
    }
    return true;
}

void MayBayManager::Sua(){
    if (ds_may_bay_.Rong()) {
        HienThi();
        return;
    }
    HienThi(); // cho nguoi dung xem so hieu can sua
    std::cout<<"\n";
    std::string so_hieu;
    if (!NhapDong("Nhap so hieu may bay can sua: ", so_hieu)) return;
    so_hieu = ChuanHoaSoHieu(so_hieu);

    int vi_tri = TimViTri(so_hieu);
    if (vi_tri == -1){
        GiaoDien::InThongBao("Khong tim thay may bay!", MauSac::Do);
        return;
    }

    const MayBay cu = ds_may_bay_.Tai(vi_tri);
    MayBay moi = cu;
    std::cout<<"So hieu hien tai: "<< cu.so_hieu<<"\n";
    std::cout<<"So cho hien tai: "<< cu.so_cho<<"\n";

    std::string so_hieu_moi;
    if (!NhapDong("Nhap so hieu moi (Enter de giu nguyen):  ", so_hieu_moi)) return;

    so_hieu_moi = ChuanHoaSoHieu(so_hieu_moi);
    if (!so_hieu_moi.empty()){
        std::string thong_bao;
        if (!SoHieuHopLe(so_hieu_moi, thong_bao)){
            GiaoDien::InThongBao(thong_bao, MauSac::Do);
            return;
        }
        moi.so_hieu = so_hieu_moi;
    }
    if (!NhapSoChoMoi(cu.so_cho, moi.so_cho)) return;

    if (moi.so_hieu == cu.so_hieu && moi.so_cho == cu.so_cho){
        GiaoDien::InThongBao("Khong co thay doi nao.", MauSac::Vang);
        return;
    }
    if (!KiemTraSua(cu, moi)) return;

    ds_may_bay_.Tai(vi_tri) = moi;
    if (!LuuDuLieu()) {
        ds_may_bay_.Tai(vi_tri) = cu;
        GiaoDien::InThongBao("Loi ghi file! Khong the cap nhat may bay.", MauSac::Do);
        return;
    }
    if (rang_buoc_ != nullptr && moi.so_cho != cu.so_cho) {
        rang_buoc_->DongBoSoCho(moi.so_hieu, moi.so_cho);
    }
    GiaoDien::InThongBao("Sua may bay thanh cong!", MauSac::XanhLa);
}

// Xoa may bay
void MayBayManager::Xoa() {
    if (ds_may_bay_.Rong()) {
        HienThi();
        return;
    }
    HienThi(); // cho nguoi dung xem so hieu can xoa
    std::cout<<"\n";
    std::string so_hieu;
    if (!NhapDong("Nhap so hieu may bay can xoa: ", so_hieu)) return;
    so_hieu = ChuanHoaSoHieu(so_hieu);

    int vi_tri = TimViTri(so_hieu);
    if (vi_tri == -1){
        GiaoDien::InThongBao("Khong tim thay may bay!", MauSac::Do);
        return;
    }

    if (rang_buoc_ != nullptr && rang_buoc_ ->MayBayDangSuDung(so_hieu)){
        GiaoDien::InThongBao(
            "Khong the xoa: may bay dang duoc su dung boi chuyen bay!", MauSac::Do);
        return;
    }

    if (!XacNhanYN("Ban co chac chan muon xoa may bay " + so_hieu + "? (Y/N): ")){
        GiaoDien::InThongBao("Da huy thao tac xoa.", MauSac::Vang);
        return;
    }

    const MayBay may_bay_cu = ds_may_bay_.Tai(vi_tri);
    ds_may_bay_.Xoa(vi_tri);

    if (!LuuDuLieu()){
        ds_may_bay_.Chen(vi_tri, may_bay_cu); // Hoan tac lai thong tin may bay
        GiaoDien::InThongBao("Loi ghi file! Khong the xoa may bay.", MauSac::Do);
        return;
    }
    GiaoDien::InThongBao("Xoa may bay thanh cong!", MauSac::XanhLa);
}
