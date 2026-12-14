#ifndef MAYBAYMANAGER_H
#define MAYBAYMANAGER_H
#include "Data.h"
#include <string>

// Giao dien rang buoc ma phan chuyen bay phai cai dat de MayBayManager
// Kiem tra khi sua/xoa may bay (lop chuyen bay ke thua va cai dat 2 ham)
class RangBuocMayBay {
    public:
    virtual ~RangBuocMayBay() {}
    // May bay co dang duoc chuyen bay nao su dung khong?
    virtual bool MayBayDangSuDung(const std::string& so_hieu) const = 0;
    // So thu tu ghe lon nhat da co ve tren cac chuyen bay
    // (0 neu chua co ve nao)
    virtual int LaySoGheDaDungToiDa(const std::string& so_hieu) const = 0;

    virtual void DongBoSoCho(const std::string& so_hieu, int so_cho_moi) = 0;
};

// Quan ly danh sach may bay: Xem, Them, Sua, Xoa va Luu file
class MayBayManager{
public:
    explicit MayBayManager(const std::string& ten_file);

    bool TaiDuLieu();
    bool LuuDuLieu() const;
    void HienThi() const;
    void Them();
    void Sua();
    void Xoa();

    // Ham dung chung co cac chuc nang khac (chuyen bay, thong ke)
    bool TonTai(const std::string& so_hieu) const;
    // Tra ve so cho cua may bay, hoac -1 neu khong ton tai
    int LaySoCho(const std::string& so_hieu) const;
    const DanhSach<MayBay>& LayDanhSach() const;

    // Truyen doi tuong rang buoc (thuong la lop quan ly chuyen bay) trong main
    // Neu chua dat, viec sua/xoa may bay khong kiem tra rang buoc nay
    void DatRangBuoc(RangBuocMayBay* rang_buoc);

private:
    // Tra ve vi tri may bay trong danh sach, -1 neu khong tim thay
    // so_hieu phai la chuoi da chuan hoa (cat khoang trang, chu hoa)
    int TimViTri(const std::string& so_hieu) const;

    // Kiem tra cac rang buoc khi sua may bay cu thanh may bay moi
    // In thong bao loi va tra ve false neu khong hop le
    bool KiemTraSua(const MayBay& cu, const MayBay& moi) const;

    DanhSach<MayBay> ds_may_bay_;
    std::string ten_file_;
    RangBuocMayBay* rang_buoc_;
};

#endif // MAYBAYMANAGER_H