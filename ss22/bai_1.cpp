#include <stdio.h>

struct Student {
    char name[50];
    int age;
    float grade;
};

int main() {
    struct Student students[100];
    int count = 0;
    int choice;

    do {
        printf("\n===== MENU =====\n");
        printf("1. Nhap thong tin hoc sinh\n");
        printf("2. Hien thi thong tin hoc sinh\n");
        printf("3. Tinh diem trung binh cua tat ca hoc sinh\n");
        printf("0. Thoat\n");
        printf("Nhap lua chon: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1: {
                printf("\nNhap so luong hoc sinh muon them: ");
                int n;
                scanf("%d", &n);

                for (int i = 0; i < n; i++) {
                    printf("\n--- Hoc sinh %d ---\n", count + 1);

                    printf("Nhap ten: ");
                    getchar(); 
                    fgets(students[count].name, sizeof(students[count].name), stdin);

                    printf("Nhap tuoi: ");
                    scanf("%d", &students[count].age);

                    printf("Nhap diem: ");
                    scanf("%f", &students[count].grade);

                    count++;
                }
                break;
            }

            case 2: {
                printf("\n--- DANH SACH HOC SINH ---\n");
                if (count == 0) {
                    printf("Chua co hoc sinh nao!\n");
                } else {
                    for (int i = 0; i < count; i++) {
                        printf("\nHoc sinh %d:\n", i + 1);
                        printf("Ten: %s", students[i].name);
                        printf("Tuoi: %d\n", students[i].age);
                        printf("Diem: %.2f\n", students[i].grade);
                    }
                }
                break;
            }

            case 3: {
                if (count == 0) {
                    printf("\nChua co du lieu de tinh diem trung binh!\n");
                } else {
                    float sum = 0;
                    for (int i = 0; i < count; i++) {
                        sum += students[i].grade;
                    }
                    printf("\nDiem trung binh cua tat ca hoc sinh: %.2f\n", sum / count);
                }
                break;
            }

            case 0:
                printf("Thoat chuong trinh...\n");
                break;

            default:
                printf("Lua chon khong hop le!\n");
        }

    } while (choice !=4);
}
