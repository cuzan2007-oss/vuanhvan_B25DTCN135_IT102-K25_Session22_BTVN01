#include <stdio.h>
#include <string.h>

typedef struct {
    char name[50];
    char phoneNumber[15];
    char email[50];
} Contact;

void addContact(Contact contacts[], int *count, int max) {
    if (*count >= max) {
        printf("Danh ba da day!\n");
        return;
    }

    printf("Nhap ten: ");
    getchar();
    fgets(contacts[*count].name, 50, stdin);
    contacts[*count].name[strcspn(contacts[*count].name, "\n")] = 0;

    printf("Nhap so dien thoai: ");
    fgets(contacts[*count].phoneNumber, 15, stdin);
    contacts[*count].phoneNumber[strcspn(contacts[*count].phoneNumber, "\n")] = 0;

    printf("Nhap email: ");
    fgets(contacts[*count].email, 50, stdin);
    contacts[*count].email[strcspn(contacts[*count].email, "\n")] = 0;

    (*count)++;
    printf("Them lien he thanh cong!\n");
}

void showContacts(Contact contacts[], int count) {
    if (count == 0) {
        printf("Danh ba rong!\n");
        return;
    }

    printf("\n--- Danh sach lien he ---\n");
    for (int i = 0; i < count; i++) {
        printf("Lien he %d:\n", i + 1);
        printf("  Ten  : %s\n", contacts[i].name);
        printf("  SDT  : %s\n", contacts[i].phoneNumber);
        printf("  Email: %s\n", contacts[i].email);
    }
}

void searchContact(Contact contacts[], int count) {
    char keyword[50];
    printf("Nhap ten can tim: ");
    getchar();
    fgets(keyword, 50, stdin);
    keyword[strcspn(keyword, "\n")] = 0;

    for (int i = 0; i < count; i++) {
        if (strcasecmp(contacts[i].name, keyword) == 0) {
            printf("Tim thay:\n");
            printf("  Ten  : %s\n", contacts[i].name);
            printf("  SDT  : %s\n", contacts[i].phoneNumber);
            printf("  Email: %s\n", contacts[i].email);
            return;
        }
    }

    printf("Khong tim thay lien he!\n");
}

void deleteContact(Contact contacts[], int *count) {
    char keyword[50];
    printf("Nhap ten lien he can xoa: ");
    getchar();
    fgets(keyword, 50, stdin);
    keyword[strcspn(keyword, "\n")] = 0;

    for (int i = 0; i < *count; i++) {
        if (strcasecmp(contacts[i].name, keyword) == 0) {
            for (int j = i; j < *count - 1; j++) {
                contacts[j] = contacts[j + 1];
            }
            (*count)--;
            printf("Xoa thanh cong!\n");
            return;
        }
    }

    printf("Khong tim thay lien he de xoa!\n");
}

int main() {
    int max;
    printf("Nhap so luong lien he toi da: ");
    scanf("%d", &max);

    Contact contacts[max];  

    int count = 0, choice;

    do {
        printf("\n===== MENU =====\n");
        printf("1. Them lien he moi\n");
        printf("2. Hien thi tat ca lien he\n");
        printf("3. Tim kiem theo ten\n");
        printf("4. Xoa lien he theo ten\n");
        printf("5. Thoat\n");
        printf("Lua chon: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addContact(contacts, &count, max); break;
            case 2: showContacts(contacts, count); break;
            case 3: searchContact(contacts, count); break;
            case 4: deleteContact(contacts, &count); break;
            case 5: printf("Thoat...\n"); break;
            default: printf("Lua chon khong hop le!\n");
        }

    } while (choice != 5);

    return 0;
}

