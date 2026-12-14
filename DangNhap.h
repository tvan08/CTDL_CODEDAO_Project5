#ifndef DANGNHAP_H
#define DANGNHAP_H
#include <string>
#include "Data.h"

enum class KetQuaDangNhap {
    ThanhCong,
    HuyBoESC,     // nguoi dung bam ESC -> thoat chuong trinh
    SaiQuaSoLan   // nhap sai 3 lan -> thoat chuong trinh
};

class DangNhapManager {
public:
    explicit DangNhapManager(const DanhSach<Admin>& ds_admin);

    // Hien man hinh dang nhap, cho phep nhap sai toi da 3 lan hoac bam ESC de
    // thoat he thong
    KetQuaDangNhap DangNhap() const;

private:
    // Kiem tra tai khoan co ton tai trong danh sach Admin.txt khong
    bool KiemTraTaiKhoan(const std::string& ten_dang_nhap,
                         const std::string& mat_khau) const;

    // Ve khung "DANG NHAP HE THONG"
    void VeKhungDangNhap() const;

    // Doc 1 phim (khong hien len man hinh, khong can Enter)
    static int DocPhim();

    // Nhap chuoi tung phim, an_mat_khau = true thi hien dau *
    // Tra ve false neu bam ESC
    static bool NhapChuoiAnToan(std::string& ket_qua, bool an_mat_khau);

    const DanhSach<Admin>& ds_admin_;
};

#endif  // DANGNHAP_H
