#ifndef DATA_H
#define DATA_H

#include <string>
#include <cassert>

// Trang thai chuyen bay
const int kTrangThaiHuy = 0;
const int kTrangThaiConVe = 1;
const int kTrangThaiHetVe = 2;
const int kTrangThaiHoanTat = 3;

// So cho toi da cua mot may bay (may bay noi dia)
const int kSoChoToiDa = 500;

// Danh sach dung chung (mang dong cai dat bang template)
// Tu quan ly bo nho: sao chep sau (deep copy) khi gan hoac khoi tao tu
// Danh sach khac
template <typename T>
class DanhSach {
    public:
    DanhSach(): du_lieu_(nullptr), kich_thuoc_(0), dung_luong_(0) {}

    DanhSach(const DanhSach& khac) : du_lieu_(nullptr), kich_thuoc_(0), dung_luong_(0){
        DatDungLuong(khac.kich_thuoc_);
        for (int i = 0; i < khac.kich_thuoc_; ++i) {
            du_lieu_[i] = khac.du_lieu_[i];
        }
        kich_thuoc_ = khac.kich_thuoc_;
    }

    DanhSach& operator=(const DanhSach& khac) {
        if (this != &khac) {
            DanhSach ban_sao(khac);
            HoanDoi(ban_sao); // ban_sao giu du lieu cu va tu giai phong khi het ham
        }
        return *this;
    }

    ~DanhSach() {delete[] du_lieu_; }

    typedef T* iterator;
    typedef const T* const_iterator;
    iterator begin() { return du_lieu_; }
    iterator end() { return du_lieu_ ? du_lieu_ + kich_thuoc_ : nullptr; }
    const_iterator begin() const { return du_lieu_; }
    const_iterator end() const { return du_lieu_ ? du_lieu_ + kich_thuoc_ : nullptr; }

    //Them phan tu vao cuoi danh sach
    void Them(const T& phan_tu){
        T ban_sao = phan_tu; // phong truong hop phan_tu nam trong chinh danh sach
        if (kich_thuoc_ == dung_luong_) {
            DatDungLuong(dung_luong_ == 0 ? 4 : dung_luong_ * 2);
        }
        du_lieu_[kich_thuoc_] = ban_sao;
        ++kich_thuoc_;
    }

    // Chen phan tu tai vi tri (dung de hoan tac khi xoa)
    bool Chen(int vi_tri, const T& phan_tu) {
        if (vi_tri < 0 || vi_tri > kich_thuoc_) return false;
        T ban_sao = phan_tu;
        if (kich_thuoc_ == dung_luong_){
            DatDungLuong(dung_luong_ == 0 ? 4 : dung_luong_ * 2);
        }
        for (int i = kich_thuoc_; i > vi_tri; --i){
            du_lieu_[i] = du_lieu_[i-1];
        }
        du_lieu_[vi_tri] = ban_sao;
        ++kich_thuoc_;
        return true;
    }

    // Xoa phan tu tai vi tri, tra ve false neu vi tri khong hop le
    bool Xoa(int vi_tri) {
        if (vi_tri < 0 || vi_tri >= kich_thuoc_) return false;

        for (int i = vi_tri; i < kich_thuoc_ - 1; ++i) {
            du_lieu_[i] = du_lieu_[i + 1];
        }

        --kich_thuoc_;

        // Giai phong tai nguyen cua phan tu cuoi
        du_lieu_[kich_thuoc_] = T();

        return true;
    }


    void XoaTatCa() {
        delete[] du_lieu_;
        du_lieu_ = nullptr;
        kich_thuoc_ = 0;
        dung_luong_ = 0;
    }

    int KichThuoc() const { return kich_thuoc_; }

    bool Rong() const { return kich_thuoc_ == 0; }

    // Kiem tra vi tri co nam trong danh sach khong
    bool HopLe(int vi_tri) const { return vi_tri >= 0 && vi_tri < kich_thuoc_;}

    // Truy cap phan tu. Dieu kien: HopLe(vi_tri) phai dung.

    T& Tai(int vi_tri) {
        assert(HopLe(vi_tri));
        return du_lieu_[vi_tri];
    }

    const T& Tai(int vi_tri) const {
        assert(HopLe(vi_tri));
        return du_lieu_[vi_tri];
    }

    private:
    // Cap phat lai mang neu dung_luong_moi lon hon dung luong hien tai
    void DatDungLuong(int dung_luong_moi) {
        if (dung_luong_moi <= dung_luong_) return;
        T* mang_moi = new T[dung_luong_moi];
        for (int i = 0; i < kich_thuoc_; ++i) {
            mang_moi[i] = du_lieu_[i];
        }
        delete[] du_lieu_;
        du_lieu_ = mang_moi;
        dung_luong_ = dung_luong_moi;
    }

    // Hoan doi noi dung hai danh sach
    void HoanDoi(DanhSach& khac) {
        T* tam_du_lieu = du_lieu_;
        du_lieu_ = khac.du_lieu_;
        khac.du_lieu_ = tam_du_lieu;

        int tam_kich_thuoc = kich_thuoc_;
        kich_thuoc_ = khac.kich_thuoc_;
        khac.kich_thuoc_ = tam_kich_thuoc;

        int tam_dung_luong = dung_luong_;
        dung_luong_ = khac.dung_luong_;
        khac.dung_luong_ = tam_dung_luong;
    }

    T* du_lieu_;
    int kich_thuoc_;
    int dung_luong_;
};

// Thong tin may bay
struct MayBay {
    std::string so_hieu;
    int so_cho = 0;
};

// Thong tin khach hang
struct KhachHang {
    int stt = 0;
    std::string cmnd;
    std::string ho_ten;
    std::string ma_chuyen_bay; // yeu cau cho mot chuyen bay cu the
};

// Thong tin ve
struct Ve {
    std::string ma_ve;
    std::string ma_chuyen_bay;
    std::string cmnd;
    std::string ho_ten;
    int so_ghe = 0;
};

// Thong tin chuyen bay
// trang_thai: kTrangThaiHuy, kTrangThaiConVe, kTrangThaiHetVe, kTrangThaiHoanTat
struct ChuyenBay {
    std::string ma_chuyen_bay;
    std::string so_hieu_may_bay;
    std::string ngay_khoi_hanh;
    std::string san_bay_den;
    int trang_thai = kTrangThaiConVe;
    DanhSach<Ve> danh_sach_ve;
    DanhSach<int> danh_sach_ghe_trong; //Ghe trong: 1 den so cho
};

// Tai Khoan Nhan Vien
struct Admin {
    std::string ten_dang_nhap;
    std::string mat_khau;
};

#endif // DATA_H
