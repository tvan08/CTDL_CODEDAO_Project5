#ifndef KHACHCHOMANAGER_H
#define KHACHCHOMANAGER_H

#include "Data.h"
#include <string>

// Quan ly danh sach khach dang cho duoc admin xu ly dat ve.
class KhachChoManager {
public:
    explicit KhachChoManager(const std::string& ten_file);

    bool TaiDuLieu();
    bool LuuDuLieu() const;

    const DanhSach<KhachHang>& LayDanhSach() const;
    DanhSach<KhachHang>& LayDanhSach();
    const KhachHang* TimTheoStt(int stt) const;
    int TimViTriTheoStt(int stt) const;
    bool Xoa(int vi_tri);

    // Khach dang ky yeu cau cho mot chuyen bay; cung CMND duoc dang ky nhieu chuyen bay,
    // nhung khong duoc trung cung mot chuyen bay. Gan STT tu tang,
    // them vao cuoi danh sach cho va ghi file. That bai thi danh sach va file
    // giu nguyen, thong_bao_loi chua ly do.
    bool ThemKhach(const std::string& cmnd, const std::string& ho_ten,
                   const std::string& ma_chuyen_bay, KhachHang& khach_moi,
                   std::string& thong_bao_loi);

private:
    DanhSach<KhachHang> ds_khach_cho_;
    std::string ten_file_;
    int stt_tiep_theo_;
    bool LuuSttTiepTheo(int stt) const;
};

#endif // KHACHCHOMANAGER_H