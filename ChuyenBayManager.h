#ifndef CHUYENBAYMANAGER_H
#define CHUYENBAYMANAGER_H
#include "Data.h"
#include <string>
#include "MayBayManager.h"

// Quan ly chuyen bay: doc/ghi ChuyenBay.txt, them/sua/huy/hoan tat chuyen bay
// va tao/tra ve. Ke thua RangBuocMayBay de MayBayManager kiem tra khi sua/xoa
// may bay.
//
// Dinh dang ChuyenBay.txt:
//   MaChuyenBay|SoHieuMayBay|dd/mm/yyyy hh:mm|SanBayDen|TrangThai
// File ve (moi ve 1 file, ten file = ma ve) nam cung thu muc voi
// ChuyenBay.txt; doc/ghi/xoa file ve xem VeFile.h.
class ChuyenBayManager : public RangBuocMayBay {
public:
    explicit ChuyenBayManager(const std::string& ten_file);

    // Phai goi truoc TaiDuLieu(); may_bay phai da TaiDuLieu() (MayBay.txt) va
    // song den het chuong trinh.
    void DatMayBay(const MayBayManager* may_bay);

    // Doc ChuyenBay.txt va cac file ve. Dong sai dinh dang hoac vi pham rang
    // buoc se bi bo qua (dem trong SoDongBoQua()) va file goc duoc sao luu ra
    // ChuyenBay.txt.bak truoc khi bi ghi de. Tra ve false neu khong mo duoc file.
    bool TaiDuLieu();
    bool LuuDuLieu() const;

    const DanhSach<ChuyenBay>& LayDanhSach() const;
    // So dong cua ChuyenBay.txt bi bo qua trong lan TaiDuLieu() gan nhat
    int SoDongBoQua() const;

    // Tra ve nullptr neu khong co chuyen bay (ma duoc so sanh theo chu hoa).
    const ChuyenBay* TimChuyenBay(const std::string& ma_chuyen_bay) const;
    ChuyenBay* TimChuyenBay(const std::string& ma_chuyen_bay);

    // ---- Quan ly chuyen bay (nhap/xuat tren man hinh) ----
    void Them();
    void Sua();
    void Huy();
    void HoanTat();

    // ---- Dat ve ----
    // Khach dang ky vao danh sach cho qua Menu::DatVe (KhachChoManager); ve chi
    // duoc tao khi admin xu ly dat ve bang TaoVe() duoi day.
    //
    // Xu ly dat ve (khong nhap/xuat): kiem tra rang buoc, tao ve, ghi file ve,
    // bo ghe khoi danh sach ghe trong, cap nhat trang thai va ghi lai
    // ChuyenBay.txt. Thanh cong thi ve_moi la ve vua tao; that bai thi
    // thong_bao_loi chua ly do va du lieu khong bi thay doi.
    // Duoc admin goi khi xu ly dat ve cho khach trong danh sach cho.

    bool TaoVe(const std::string& ma_chuyen_bay, const std::string& cmnd,
               const std::string& ho_ten, int so_ghe, Ve& ve_moi,
               std::string& thong_bao_loi);
    // Chuyen bay con nhan dat ve khong (chua huy, chua hoan tat, con ghe trong)
    static bool CoTheDatVe(const ChuyenBay& chuyen_bay, std::string& thong_bao_loi);
    // CMND nay da co ve tren chuyen bay chua
    static bool KhachDaCoVe(const ChuyenBay& chuyen_bay, const std::string& cmnd);
    // Tra ve theo ma ve; that bai thi co gang khoi phuc ca bo nho va file.
    bool TraVe(const std::string& ma_ve, Ve& ve_da_tra,
               std::string& thong_bao_loi);

    // ---- Thong ke TV4 ----
    void InGheTrong(const ChuyenBay& chuyen_bay) const;
    int DemSoChuyenBay(const std::string& so_hieu_may_bay) const;

    // ---- Tien ich dung chung voi TV4 (tra ve, thong ke) ----
    // Duong dan day du cua file ve (de truyen cho VeFile::Doc/Ghi/Xoa)
    std::string DuongDanVe(const std::string& ma_ve) const;
    // Het ghe -> het ve, con ghe -> con ve; khong doi neu da huy/hoan tat.
    static void CapNhatTrangThai(ChuyenBay& chuyen_bay);

    // ---- Cai dat RangBuocMayBay ----
    bool MayBayDangSuDung(const std::string& so_hieu) const override;
    int LaySoGheDaDungToiDa(const std::string& so_hieu) const override;

    void DongBoSoCho(const std::string& so_hieu, int so_cho_moi) override;
private:
    int TimViTri(const std::string& ma_chuyen_bay) const;
    bool TonTaiMayBay(const std::string& so_hieu) const;
    // So cho cua may bay, -1 neu khong co may bay
    int SoChoMayBay(const std::string& so_hieu) const;
    // Phan tich 1 dong cua ChuyenBay.txt, kiem tra rang buoc, tao danh sach
    // ghe trong va nap cac ve da co. Tra ve false neu dong khong hop le.
    bool TaoTuDong(const std::string& dong, ChuyenBay& chuyen_bay) const;
    // Dung chung cho Huy() va HoanTat()
    void DoiTrangThai(int trang_thai_moi);

    DanhSach<ChuyenBay> ds_chuyen_bay_;
    std::string ten_file_;
    const MayBayManager* may_bay_;
    int so_dong_bo_qua_;
};

#endif // CHUYENBAYMANAGER_H
