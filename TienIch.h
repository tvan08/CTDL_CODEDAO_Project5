#ifndef TIENICH_H
#define TIENICH_H
#include <string>
#include "Data.h"

// Bo khoang trang dau va cuoi chuoi
std::string CatKhoangTrang(const std::string& chuoi);

// Chuyen chu thuong thanh chu hoa
std::string ChuyenChuHoa(const std::string& chuoi);

// Chuoi hop le: khong rong, khong chi toan khoang trang
bool ChuoiHopLe(const std::string& chuoi);

// Ho ten hop le: khong rong, toi da 50 ky tu, chi gom chu cai (ke ca chu co
// dau UTF-8) va dau cach, co it nhat mot chu cai
bool HoTenHopLe(const std::string& ho_ten);

// Chuoi khong rong va chi gom cac chu so 0-9
bool ChuoiToanChuSo(const std::string& chuoi);

// Chuyen chuoi thanh so nguyen
bool ChuyenSoNguyen(const std::string& chuoi, int& ket_qua);

// Tach chuoi thanh cac truong theo ky tu phan cach (giu ca truong rong)
DanhSach<std::string> TachTruong(const std::string& dong, char phan_cach);

// Nhap mot dong; tra ve false khi het du lieu nhap
bool NhapDong(const std::string& loi_nhac, std::string& dong);

// Nhap so nguyen trong khoang [tu, den], nhap sai yeu cau nhap lai
// Tra ve false khi het du lieu nhap
bool NhapSoTrongKhoang(const std::string& loi_nhac, int tu, int den, int& ket_qua);

// Hoi xac nhan (Y/N)
bool XacNhanYN(const std::string& loi_nhac);
// CMND (9 chu so) hoac can cuoc cong dan (12 chu so)
bool KiemTraCmnd(const std::string& cmnd);

// Ngay gio dung dinh dang "dd/mm/yyyy hh:mm" va la ngay gio co that
bool NgayGioHopLe(const std::string& ngay_gio);

// Truong ghi vao file: khong rong, khong chi toan khoang trang va khong chua
// ky tu phan cach '|'
bool TruongFileHopLe(const std::string& chuoi);

// Số hiệu máy bay: 1-15 ký tự, chỉ chữ cái và chữ số
bool SoHieuHopLe(const std::string& so_hieu, std::string& thong_bao);

// Thu muc chua file (gom dau '/' hoac '\\' o cuoi); chuoi rong neu ten file
// khong co thu muc
std::string LayThuMuc(const std::string& duong_dan);
#endif // TIENICH_H
