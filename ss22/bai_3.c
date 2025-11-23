#include <stdio.h>
#include <string.h>

typedef struct {
    int ngay;
    int thang;
    int nam;
} Date;

typedef struct {
    char maSV[20];
    char hoTen[50];
    Date ngaySinh;
    char diaChi[100];
    char dienThoai[15];
} SinhVien;

void nhap1SV(SinhVien *sv) {
    getchar(); // clear buffer
    printf("Nhap ma sinh vien: ");
    fgets(sv->maSV, sizeof(sv->maSV), stdin);
    sv->maSV[strcspn(sv->maSV, "\n")] = 0;

    printf("Nhap ho va ten: ");
    fgets(sv->hoTen, sizeof(sv->hoTen), stdin);
    sv->hoTen[strcspn(sv->hoTen, "\n")] = 0;

    printf("Nhap ngay sinh (ngay thang nam): ");
    scanf("%d %d %d", &sv->ngaySinh.ngay, &sv->ngaySinh.thang, &sv->ngaySinh.nam);
    getchar();

    printf("Nhap dia chi: ");
    fgets(sv->diaChi, sizeof(sv->diaChi), stdin);
    sv->diaChi[strcspn(sv->diaChi, "\n")] = 0;

    printf("Nhap dien thoai: ");
    fgets(sv->dienThoai, sizeof(sv->dienThoai), stdin);
    sv->dienThoai[strcspn(sv->dienThoai, "\n")] = 0;
}

void nhapDanhSach(SinhVien ds[], int *n, int max) {
    printf("Nhap so luong sinh vien: ");
    scanf("%d", n);

    if (*n > max) {
        printf("Vuot qua kich thuoc toi da!\n");
        *n = max;
    }

    for (int i = 0; i < *n; i++) {
        printf("\n--- Nhap sinh vien %d ---\n", i + 1);
        nhap1SV(&ds[i]);
    }
}

void hienThi1SV(SinhVien sv) {
    printf("MaSV: %s | Ho ten: %s | Ngay sinh: %02d/%02d/%04d | Dia chi: %s | Dien thoai: %s\n",
           sv.maSV, sv.hoTen, sv.ngaySinh.ngay, sv.ngaySinh.thang, sv.ngaySinh.nam,
           sv.diaChi, sv.dienThoai);
}

void hienThiDanhSach(SinhVien ds[], int n) {
    if (n == 0) {
        printf("Danh sach rong!\n");
        return;
    }

    printf("\n===== DANH SACH SINH VIEN =====\n");
    for (int i = 0; i < n; i++) {
        hienThi1SV(ds[i]);
    }
}

void themSinhVien(SinhVien ds[], int *n, int max) {
    if (*n >= max) {
        printf("Danh sach da day!\n");
        return;
    }

    printf("=== Nhap sinh vien moi ===\n");
    nhap1SV(&ds[*n]);
    (*n)++;
}

int timSVTheoMa(SinhVien ds[], int n, char ma[]) {
    for (int i = 0; i < n; i++) {
        if (strcmp(ds[i].maSV, ma) == 0)
            return i;
    }
    return -1;
}

void xoaSinhVien(SinhVien ds[], int *n) {
    char ma[20];
    getchar();
    printf("Nhap ma sinh vien can xoa: ");
    fgets(ma, sizeof(ma), stdin);
    ma[strcspn(ma, "\n")] = 0;

    int pos = timSVTheoMa(ds, *n, ma);
    if (pos == -1) {
        printf("Khong tim thay sinh vien!\n");
        return;
    }

    for (int i = pos; i < *n - 1; i++)
        ds[i] = ds[i + 1];

    (*n)--;
    printf("Da xoa sinh vien!\n");
}

void capNhatSinhVien(SinhVien ds[], int n) {
    char ma[20];
    getchar();
    printf("Nhap ma sinh vien can cap nhat: ");
    fgets(ma, sizeof(ma), stdin);
    ma[strcspn(ma, "\n")] = 0;

    int pos = timSVTheoMa(ds, n, ma);
    if (pos == -1) {
        printf("Khong tim thay sinh vien!\n");
        return;
    }

    printf("=== Cap nhat thong tin ===\n");
    nhap1SV(&ds[pos]);
    printf("Cap nhat thanh cong!\n");
}

void sapXepTheoTen(SinhVien ds[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (strcmp(ds[i].hoTen, ds[j].hoTen) > 0) {
                SinhVien temp = ds[i];
                ds[i] = ds[j];
                ds[j] = temp;
            }
        }
    }
    printf("Da sap xep xong!\n");
}

void timKiemSinhVien(SinhVien ds[], int n) {
    char ma[20];
    getchar();
    printf("Nhap ma sinh vien can tim: ");
    fgets(ma, sizeof(ma), stdin);
    ma[strcspn(ma, "\n")] = 0;

    int pos = timSVTheoMa(ds, n, ma);
    if (pos == -1) {
        printf("Khong tim thay sinh vien!\n");
        return;
    }

    printf("Thong tin sinh vien:\n");
    hienThi1SV(ds[pos]);
}

int main() {
    int max;
    printf("Nhap so luong sinh vien toi da: ");
    scanf("%d", &max);

    SinhVien ds[max];
    int n = 0;
    int chon;

    do {
        printf("\n=========== MENU ===========\n");
        printf("1. Nhap danh sach sinh vien\n");
        printf("2. Hien thi danh sach\n");
        printf("3. Them sinh vien\n");
        printf("4. Xoa sinh vien theo ma\n");
        printf("5. Cap nhat sinh vien theo ma\n");
        printf("6. Sap xep sinh vien theo ho ten A-Z\n");
        printf("7. Tim kiem sinh vien theo ma\n");
        printf("8. Thoat\n");
        printf("Lua chon: ");
        scanf("%d", &chon);

        switch (chon) {
            case 1: nhapDanhSach(ds, &n, max); break;
            case 2: hienThiDanhSach(ds, n); break;
            case 3: themSinhVien(ds, &n, max); break;
            case 4: xoaSinhVien(ds, &n); break;
            case 5: capNhatSinhVien(ds, n); break;
            case 6: sapXepTheoTen(ds, n); break;
            case 7: timKiemSinhVien(ds, n); break;
            case 8: printf("Thoat chuong trinh!\n"); break;
            default: printf("Lua chon khong hop le!\n");
        }

    } while (chon != 8);

    return 0;
}

