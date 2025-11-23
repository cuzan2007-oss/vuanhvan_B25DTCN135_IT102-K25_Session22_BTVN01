#include <stdio.h>
#include <string.h>

typedef struct {
    int ngay;
    int thang;
    int nam;
} Date;

typedef struct {
    char maDon[20];
    char tenKhach[50];
    Date ngayDat;
    double tongTien;
    char trangThai[20];  
} DonHang;

void nhap1DonHang(DonHang *dh) {
    getchar(); // clear buffer

    printf("Nhap ma don hang: ");
    fgets(dh->maDon, sizeof(dh->maDon), stdin);
    dh->maDon[strcspn(dh->maDon, "\n")] = 0;

    printf("Nhap ten khach hang: ");
    fgets(dh->tenKhach, sizeof(dh->tenKhach), stdin);
    dh->tenKhach[strcspn(dh->tenKhach, "\n")] = 0;

    printf("Nhap ngay dat (ngay thang nam): ");
    scanf("%d %d %d", &dh->ngayDat.ngay, &dh->ngayDat.thang, &dh->ngayDat.nam);
    getchar();

    printf("Nhap tong tien: ");
    scanf("%lf", &dh->tongTien);
    getchar();

    printf("Nhap trang thai (Dang xu ly / Da giao / Huy): ");
    fgets(dh->trangThai, sizeof(dh->trangThai), stdin);
    dh->trangThai[strcspn(dh->trangThai, "\n")] = 0;
}

void hienThi1DonHang(DonHang dh) {
    printf("Ma: %s | Khach: %s | Ngay: %02d/%02d/%04d | Tong tien: %.2lf | Trang thai: %s\n",
           dh.maDon, dh.tenKhach, dh.ngayDat.ngay, dh.ngayDat.thang, dh.ngayDat.nam,
           dh.tongTien, dh.trangThai);
}

void hienThiDanhSach(DonHang ds[], int n) {
    if (n == 0) {
        printf("Danh sach don hang rong!\n");
        return;
    }

    printf("\n===== DANH SACH DON HANG =====\n");
    for (int i = 0; i < n; i++) {
        hienThi1DonHang(ds[i]);
    }
}

int timKiem(DonHang ds[], int n, char ma[]) {
    for (int i = 0; i < n; i++) {
        if (strcmp(ds[i].maDon, ma) == 0)
            return i;
    }
    return -1;
}

void capNhatTrangThai(DonHang ds[], int n) {
    char ma[20];
    getchar();
    printf("Nhap ma don hang can cap nhat: ");
    fgets(ma, sizeof(ma), stdin);
    ma[strcspn(ma, "\n")] = 0;

    int pos = timKiem(ds, n, ma);
    if (pos == -1) {
        printf("Khong tim thay don hang!\n");
        return;
    }

    printf("Nhap trang thai moi (Dang xu ly / Da giao / Huy): ");
    fgets(ds[pos].trangThai, sizeof(ds[pos].trangThai), stdin);
    ds[pos].trangThai[strcspn(ds[pos].trangThai, "\n")] = 0;

    printf("Cap nhat thanh cong!\n");
}

void xoaDonHang(DonHang ds[], int *n) {
    char ma[20];
    getchar();
    printf("Nhap ma don hang can xoa: ");
    fgets(ma, sizeof(ma), stdin);
    ma[strcspn(ma, "\n")] = 0;

    int pos = timKiem(ds, *n, ma);
    if (pos == -1) {
        printf("Khong tim thay don hang!\n");
        return;
    }

    for (int i = pos; i < *n - 1; i++)
        ds[i] = ds[i + 1];

    (*n)--;
    printf("Da xoa don hang!\n");
}

void sapXepDonHang(DonHang ds[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (ds[i].tongTien > ds[j].tongTien) {
                DonHang temp = ds[i];
                ds[i] = ds[j];
                ds[j] = temp;
            }
        }
    }
    printf("Da sap xep theo tong tien (tang dan)!\n");
}

void timKiemDonHang(DonHang ds[], int n) {
    char ma[20];
    getchar();
    printf("Nhap ma don hang can tim: ");
    fgets(ma, sizeof(ma), stdin);
    ma[strcspn(ma, "\n")] = 0;

    int pos = timKiem(ds, n, ma);

    if (pos == -1) {
        printf("Khong tim thay don hang!\n");
        return;
    }

    printf("Thong tin don hang:\n");
    hienThi1DonHang(ds[pos]);
}

int main() {
    int max;
    printf("Nhap so luong don hang toi da: ");
    scanf("%d", &max);

    DonHang ds[max];
    int n = 0;
    int chon;

    do {
        printf("\n========= MENU =========\n");
        printf("1. Nhap don hang moi\n");
        printf("2. Hien thi danh sach don hang\n");
        printf("3. Cap nhat trang thai don hang\n");
        printf("4. Xoa don hang theo ma\n");
        printf("5. Sap xep don hang theo tong tien\n");
        printf("6. Tim kiem don hang theo ma\n");
        printf("7. Thoat\n");
        printf("Lua chon: ");
        scanf("%d", &chon);

        switch (chon) {
            case 1: 
                if (n < max) {
                    nhap1DonHang(&ds[n]);
                    n++;
                } else {
                    printf("Danh sach day!\n");
                }
                break;

            case 2: hienThiDanhSach(ds, n); break;
            case 3: capNhatTrangThai(ds, n); break;
            case 4: xoaDonHang(ds, &n); break;
            case 5: sapXepDonHang(ds, n); break;
            case 6: timKiemDonHang(ds, n); break;
            case 7: printf("Thoat chuong trinh...\n"); break;
            default: printf("Lua chon khong hop le!\n");
        }

    } while (chon != 7);

    return 0;
}


