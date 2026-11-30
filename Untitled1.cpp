#include <stdio.h>
#include <string.h>

#define MAX 100

typedef struct {
    char maSV[10];
    char hoTen[50];
    float diemCC, diemGK, diemCK, diemTK;
    char xepLoai[15];
} SinhVien;

void nhapDuLieuMau(SinhVien ds[], int *n);
void nhapDS(SinhVien ds[], int *n);
void xuatDS(SinhVien ds[], int n);
void menu(SinhVien ds[], int *n);
void tinhDiem(SinhVien *sv);
SinhVien* timTheoMa(SinhVien ds[], int n, char ma[]);
void suaSinhVien(SinhVien ds[], int n);
void xoaSinhVien(SinhVien ds[], int *n);
void sapXepGiam(SinhVien ds[], int n);
void thongKe(SinhVien ds[], int n);

int main() {
    SinhVien ds[MAX];
    int n = 0;
    nhapDuLieuMau(ds, &n);
    xuatDS(ds, n);
    menu(ds, &n);
    return 0;
}

void menu(SinhVien ds[], int *n) {
    int chon, i;
    do {
        printf("\n===== MENU QUAN LY DIEM =====\n");
        printf("1. Nhap them sinh vien\n");
        printf("2. Hien thi danh sach\n");
        printf("3. Tinh diem tong ket va xep loai\n");
        printf("4. Tim kiem va sua diem theo ma\n");
        printf("5. Xoa sinh vien theo ma\n");
        printf("6. Sap xep giam dan theo diem TK\n");
        printf("7. Thong ke\n");
        printf("0. Thoat\n");
        printf("Chon chuc nang: ");
        scanf("%d", &chon);

        switch (chon) {
            case 1: nhapDS(ds, n); break;
            case 2: xuatDS(ds, *n); break;
            case 3:
                for (i = 0; i < *n; i++) tinhDiem(&ds[i]);
                printf("Da cap nhat diem va xep loai!\n");
                xuatDS(ds, *n);
                break;
            case 4: suaSinhVien(ds, *n); break;
            case 5: xoaSinhVien(ds, n); break;
            case 6: sapXepGiam(ds, *n); xuatDS(ds, *n); break;
            case 7: thongKe(ds, *n); break;
            case 0: printf("Da thoat chuong trinh!\n"); break;
            default: printf("Lua chon khong hop le!\n");
        }
    } while (chon != 0);
}

void nhapDuLieuMau(SinhVien ds[], int *n) {
    SinhVien mau[40] = {
        {"SV001", "Nguyen Van An",    9, 7, 8}, {"SV002", "Tran Thi Binh",   10, 3, 3},
        {"SV003", "Le Van Cuong",     8, 8, 9}, {"SV004", "Pham Thi Dung",    7, 6, 7},
        {"SV005", "Hoang Van Em",     6, 5, 5}, {"SV006", "Do Thi Hoa",       9, 9, 9},
        {"SV007", "Nguyen Van Hung",  5, 4, 4}, {"SV008", "Bui Thi Lan",      8, 7, 7},
        {"SV009", "Vu Van Nam",       4, 3, 3}, {"SV010", "Pham Thi Mai",    10, 8, 9},
        {"SV011", "Nguyen Thi Ngoc",  8, 6, 7}, {"SV012", "Tran Van Phuc",    7, 8, 8},
        {"SV013", "Le Thi Quynh",     9, 8, 8}, {"SV014", "Pham Van Son",     6, 4, 5},
        {"SV015", "Hoang Thi Thuy",   8, 9, 9}, {"SV016", "Do Van Tuan",      5, 6, 5},
        {"SV017", "Nguyen Thi Van",   9, 7, 8}, {"SV018", "Bui Van Viet",     7, 7, 6},
        {"SV019", "Tran Thi Xuan",   10, 9, 9}, {"SV020", "Le Van Yen",       4, 4, 4},
        {"SV021", "Nguyen Van Bao",   8, 7, 8}, {"SV022", "Pham Thi Chi",     7, 5, 6},
        {"SV023", "Hoang Van Dat",    9, 8, 9}, {"SV024", "Do Thi Ha",        6, 7, 6},
        {"SV025", "Nguyen Van Khang", 8, 8, 8}, {"SV026", "Tran Thi Linh",    9, 6, 7},
        {"SV027", "Le Van Minh",      5, 5, 6}, {"SV028", "Pham Thi Nga",    10, 8, 8},
        {"SV029", "Hoang Van Quan",   7, 6, 5}, {"SV030", "Do Thi Rose",      8, 9, 8},
        {"SV031", "Nguyen Van Tai",   6, 5, 5}, {"SV032", "Tran Thi Uyen",    9, 7, 9},
        {"SV033", "Le Van Vinh",      5, 4, 4}, {"SV034", "Pham Thi Yen",     8, 7, 8},
        {"SV035", "Hoang Van Anh",    7, 8, 7}, {"SV036", "Do Thi Bich",     10,10, 9},
        {"SV037", "Nguyen Van Duy",   4, 3, 4}, {"SV038", "Tran Thi Giang",   6, 6, 6},
        {"SV039", "Le Van Hieu",      9, 8, 8}, {"SV040", "Pham Thi Huong",   7, 7, 7}
    };
    int i;
    *n = 40;
    for (i = 0; i < *n; i++) {
        ds[i] = mau[i];
        tinhDiem(&ds[i]);
    }
}

void nhapDS(SinhVien ds[], int *n) {
    int i, j, them, trung;
    printf("Nhap so sinh vien can them: ");
    scanf("%d", &them);
    while (them <= 0 || *n + them > MAX) {
        printf("Nhap lai so luong (1 - %d): ", MAX - *n);
        scanf("%d", &them);
    }

    for (i = *n; i < *n + them; i++) {
        printf("\n--- Sinh vien %d ---\n", i + 1);
        do {
            trung = 0;
            printf("Ma SV: ");
            scanf("%s", ds[i].maSV);
            for (j = 0; j < i; j++) {
                if (strcmp(ds[i].maSV, ds[j].maSV) == 0) {
                    trung = 1;
                    printf("Ma SV bi trung! Nhap lai.\n");
                    break;
                }
            }
        } while (trung == 1);

        printf("Ho ten: ");
        scanf(" %[^\n]", ds[i].hoTen);

        do {
            printf("Diem chuyen can (0-10): ");
            scanf("%f", &ds[i].diemCC);
        } while (ds[i].diemCC < 0 || ds[i].diemCC > 10);

        do {
            printf("Diem giua ky (0-10): ");
            scanf("%f", &ds[i].diemGK);
        } while (ds[i].diemGK < 0 || ds[i].diemGK > 10);

        do {
            printf("Diem cuoi ky (0-10): ");
            scanf("%f", &ds[i].diemCK);
        } while (ds[i].diemCK < 0 || ds[i].diemCK > 10);

        tinhDiem(&ds[i]);
    }
    *n += them;
}

void xuatDS(SinhVien ds[], int n) {
    int i;
    printf("\n---------------------------------------------------------------------------\n");
    printf("%-4s %-8s %-22s %-6s %-6s %-6s %-6s %-11s\n",
           "STT", "Ma SV", "Ho Ten", "CC", "GK", "CK", "TK", "Xep loai");
    printf("---------------------------------------------------------------------------\n");
    for (i = 0; i < n; i++) {
        printf("%-4d %-8s %-22s %-6.1f %-6.1f %-6.1f %-6.2f %-11s\n",
               i + 1, ds[i].maSV, ds[i].hoTen,
               ds[i].diemCC, ds[i].diemGK, ds[i].diemCK,
               ds[i].diemTK, ds[i].xepLoai);
    }
    printf("---------------------------------------------------------------------------\n");
}

void tinhDiem(SinhVien *sv) {
    sv->diemTK = sv->diemCC * 0.1 + sv->diemGK * 0.3 + sv->diemCK * 0.6;
    if (sv->diemTK >= 8.0) strcpy(sv->xepLoai, "Gioi");
    else if (sv->diemTK >= 6.5) strcpy(sv->xepLoai, "Kha");
    else if (sv->diemTK >= 5.0) strcpy(sv->xepLoai, "Trung binh");
    else if (sv->diemTK >= 4.0) strcpy(sv->xepLoai, "Yeu");
    else strcpy(sv->xepLoai, "Kem");
}

SinhVien* timTheoMa(SinhVien ds[], int n, char ma[]) {
    int i;
    for (i = 0; i < n; i++) {
        if (strcmp(ds[i].maSV, ma) == 0) return &ds[i];
    }
    return NULL;
}

void suaSinhVien(SinhVien ds[], int n) {
    char ma[10];
    SinhVien *sv;
    printf("Nhap ma SV can tim: ");
    scanf("%s", ma);

    sv = timTheoMa(ds, n, ma);
    if (sv == NULL) {
        printf("Khong tim thay sinh vien %s!\n", ma);
        return;
    }

    printf("Tim thay: %s - %s (TK: %.2f - %s)\n", sv->maSV, sv->hoTen, sv->diemTK, sv->xepLoai);
    do {
        printf("Diem CC moi (0-10): ");
        scanf("%f", &sv->diemCC);
    } while (sv->diemCC < 0 || sv->diemCC > 10);

    do {
        printf("Diem GK moi (0-10): ");
        scanf("%f", &sv->diemGK);
    } while (sv->diemGK < 0 || sv->diemGK > 10);

    do {
        printf("Diem CK moi (0-10): ");
        scanf("%f", &sv->diemCK);
    } while (sv->diemCK < 0 || sv->diemCK > 10);

    tinhDiem(sv);
    printf("Da cap nhat! Diem TK moi: %.2f - Xep loai: %s\n", sv->diemTK, sv->xepLoai);
}

void xoaSinhVien(SinhVien ds[], int *n) {
    char ma[10];
    int i, vt = -1;
    printf("Nhap ma SV can xoa: ");
    scanf("%s", ma);

    for (i = 0; i < *n; i++) {
        if (strcmp(ds[i].maSV, ma) == 0) {
            vt = i;
            break;
        }
    }
    if (vt == -1) {
        printf("Khong tim thay sinh vien %s!\n", ma);
        return;
    }

    for (i = vt; i < *n - 1; i++) ds[i] = ds[i + 1];
    (*n)--;
    printf("Da xoa sinh vien %s!\n", ma);
}

void sapXepGiam(SinhVien ds[], int n) {
    int i, j;
    SinhVien temp;
    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (ds[i].diemTK < ds[j].diemTK) {
                temp = ds[i];
                ds[i] = ds[j];
                ds[j] = temp;
            }
        }
    }
    printf("Da sap xep giam dan theo diem tong ket!\n");
}

void thongKe(SinhVien ds[], int n) {
    int i, gioi = 0, kha = 0, tb = 0, yeu = 0, kem = 0;
    float max = ds[0].diemTK;

    for (i = 0; i < n; i++) {
        if (ds[i].diemTK >= 8.0) gioi++;
        else if (ds[i].diemTK >= 6.5) kha++;
        else if (ds[i].diemTK >= 5.0) tb++;
        else if (ds[i].diemTK >= 4.0) yeu++;
        else kem++;
        if (ds[i].diemTK > max) max = ds[i].diemTK;
    }

    printf("\n===== THONG KE =====\n");
    printf("Gioi: %d | Kha: %d | Trung binh: %d | Yeu: %d | Kem: %d\n", gioi, kha, tb, yeu, kem);
    printf("Diem cao nhat (%.2f):\n", max);
    for (i = 0; i < n; i++) {
        if (ds[i].diemTK == max)
            printf("  %s - %s - %.2f\n", ds[i].maSV, ds[i].hoTen, ds[i].diemTK);
    }
    printf("Danh sach hoc lai (TK < 4.0):\n");
    for (i = 0; i < n; i++) {
        if (ds[i].diemTK < 4.0)
            printf("  %s - %s - %.2f\n", ds[i].maSV, ds[i].hoTen, ds[i].diemTK);
    }
}
