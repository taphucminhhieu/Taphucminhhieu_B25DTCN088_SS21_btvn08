#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_SIZE 100
#define ID_LEN 10
#define NAME_LEN 50

struct Product {
    char maSP[ID_LEN];
    char tenSP[NAME_LEN];
    float giaNhap;
    float giaBan;
    int soLuong;
};

void displayMenu();
void clearInputBuffer();
int timIndexTheoMa(struct Product products[], int count, const char *maSP);
void swapProducts(struct Product *a, struct Product *b);

void nhapSoLuongVaThongTin(struct Product products[], int *count, double *doanhThu);
void hienThiDanhSach(struct Product products[], int count);
void nhapSanPham(struct Product products[], int *count, double *doanhThu);
void capNhatThongTin(struct Product products[], int count);
void sapXepSanPham(struct Product products[], int count);
void timKiemSanPham(struct Product products[], int count);
void banSanPham(struct Product products[], int count, double *doanhThu);
void hienThiDoanhThu(double doanhThu);


int main() {
    struct Product products[MAX_SIZE];
    int count = 0; 
    double doanhThu = 0.0;
    int choice;

    do {
        displayMenu();
        printf("\nLua chon cua ban: ");
        if (scanf("%d", &choice) != 1) {
            choice = 0; 
        }
        clearInputBuffer(); 

        switch (choice) {
            case 1: nhapSoLuongVaThongTin(products, &count, &doanhThu); break;
            case 2: hienThiDanhSach(products, count); break;
            case 3: nhapSanPham(products, &count, &doanhThu); break;
            case 4: capNhatThongTin(products, count); break;
            case 5: sapXepSanPham(products, count); break;
            case 6: timKiemSanPham(products, count); break;
            case 7: banSanPham(products, count, &doanhThu); break;
            case 8: hienThiDoanhThu(doanhThu); break;
            case 9: printf("\n--- Chuong trinh ket thuc. Tam biet! ---\n"); break;
            default: printf("\nLoi: Lua chon khong hop le. Vui long chon lai.\n"); break;
        }
        if (choice != 9) {
            printf("\nNhan ENTER de tiep tuc...");
            clearInputBuffer();
        }
    } while (choice != 9);

    return 0;
}

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void displayMenu() {
    printf("\n============== MENU QUAN LY SAN PHAM ==============\n");
    printf("1. Nhap so luong va thong tin san pham.\n");
    printf("2. Hien thi danh sach san pham.\n");
    printf("3. Nhap san pham (them so luong ton kho).\n");
    printf("4. Cap nhat thong tin san pham.\n");
    printf("5. Sap xep san pham theo gia (tang/giam).\n");
    printf("6. Tim kiem san pham.\n");
    printf("7. Ban san pham (nhap so luong can ban).\n");
    printf("8. Doanh thu hien tai.\n");
    printf("9. Thoat\n");
    printf("=====================================================\n");
}

int timIndexTheoMa(struct Product products[], int count, const char *maSP) {
    for (int i = 0; i < count; i++) {
        if (strcmp(products[i].maSP, maSP) == 0) {
            return i;
        }
    }
    return -1;
}

void swapProducts(struct Product *a, struct Product *b) {
    struct Product temp = *a;
    *a = *b;
    *b = temp;
}

void nhapSoLuongVaThongTin(struct Product products[], int *count, double *doanhThu) {
    int n, i;
    printf("Nhap so luong san pham moi ban muon nhap: ");
    if (scanf("%d", &n) != 1 || n < 0) { printf("Nhap khong hop le.\n"); clearInputBuffer(); return; }
    clearInputBuffer(); 

    if (*count + n > MAX_SIZE) {
        printf("Loi: So luong vuot qua kha nang luu tru toi da (%d).\n", MAX_SIZE);
        return;
    }

    for (i = 0; i < n; i++) {
        printf("\n--- Nhap thong tin san pham thu %d ---\n", *count + 1);
        printf("  Ma san pham: "); 
        scanf("%s", products[*count].maSP); clearInputBuffer();
        printf("  Ten san pham: ");
        fgets(products[*count].tenSP, NAME_LEN, stdin);
        products[*count].tenSP[strcspn(products[*count].tenSP, "\n")] = 0; 

        printf("  Gia nhap: ");
        if (scanf("%f", &products[*count].giaNhap) != 1 || products[*count].giaNhap < 0) { printf("Nhap khong hop le.\n"); clearInputBuffer(); return; }
        clearInputBuffer();
        
        printf("  Gia ban: ");
        if (scanf("%f", &products[*count].giaBan) != 1 || products[*count].giaBan < 0) { printf("Nhap khong hop le.\n"); clearInputBuffer(); return; }
        clearInputBuffer();

        printf("  So luong nhap ban dau: ");
        if (scanf("%d", &products[*count].soLuong) != 1 || products[*count].soLuong < 0) { printf("Nhap khong hop le.\n"); clearInputBuffer(); return; }
        clearInputBuffer();
        
        *doanhThu -= products[*count].soLuong * products[*count].giaNhap;

        (*count)++;
    }
    printf("\nDa nhap thanh cong %d san pham moi. Doanh thu giam: %.2lf\n", n, (double)n);
}

void hienThiDanhSach(struct Product products[], int count) {
    if (count == 0) {
        printf("Danh sach san pham rong.\n");
        return;
    }

    printf("\n============================ DANH SACH SAN PHAM =============================\n");
    printf("%-5s|%-10s|%-20s|%-10s|%-10s|%-10s\n", "STT", "MA SP", "TEN SAN PHAM", "GIA NHAP", "GIA BAN", "SO LUONG");
    printf("--------------------------------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-5d|%-10s|%-20s|%-10.2f|%-10.2f|%-10d\n", 
               i + 1, products[i].maSP, products[i].tenSP, products[i].giaNhap, products[i].giaBan, products[i].soLuong);
    }
    printf("================================================================================\n");
}

void nhapSanPham(struct Product products[], int *count, double *doanhThu) {
    char ma[ID_LEN];
    int soLuongThem;
    
    printf("Nhap MA SAN PHAM muon nhap them (tang so luong): ");
    scanf("%s", ma); clearInputBuffer();
    
    int index = timIndexTheoMa(products, *count, ma);

    if (index != -1) {
        printf("Nhap so luong can them cho SP \"%s\" (hien tai: %d): ", products[index].tenSP, products[index].soLuong);
        if (scanf("%d", &soLuongThem) != 1 || soLuongThem <= 0) { printf("Nhap so luong khong hop le.\n"); clearInputBuffer(); return; }
        clearInputBuffer();

        products[index].soLuong += soLuongThem;
        *doanhThu -= soLuongThem * products[index].giaNhap;
        printf("\nDa them thanh cong %d san pham \"%s\". So luong moi: %d.\n", soLuongThem, products[index].tenSP, products[index].soLuong);
        printf("Doanh thu giam: %.2lf\n", (double)soLuongThem * products[index].giaNhap);
    } else {
        printf("Loi: Khong tim thay san pham voi Ma \"%s\". Vui long su dung chuc nang 1 de nhap san pham moi.\n", ma);
    }
}

void capNhatThongTin(struct Product products[], int count) {
    char ma[ID_LEN];
    printf("Nhap MA SAN PHAM muon cap nhat: ");
    scanf("%s", ma); clearInputBuffer();

    int index = timIndexTheoMa(products, count, ma);

    if (index == -1) { printf("Loi: Khong tim thay san pham voi Ma \"%s\".\n", ma); return; }

    printf("\n--- Cap nhat thong tin san pham co Ma \"%s\" ---\n", ma);
    
    printf("  Ten SP moi (hien tai: %s): ", products[index].tenSP);
    fgets(products[index].tenSP, NAME_LEN, stdin);
    products[index].tenSP[strcspn(products[index].tenSP, "\n")] = 0; 
    
    printf("  Gia nhap moi (hien tai: %.2f): ", products[index].giaNhap);
    if (scanf("%f", &products[index].giaNhap) != 1 || products[index].giaNhap < 0) { printf("Nhap khong hop le.\n"); clearInputBuffer(); return; }
    clearInputBuffer();
    
    printf("  Gia ban moi (hien tai: %.2f): ", products[index].giaBan);
    if (scanf("%f", &products[index].giaBan) != 1 || products[index].giaBan < 0) { printf("Nhap khong hop le.\n"); clearInputBuffer(); return; }
    clearInputBuffer();
    
    printf("Cap nhat thong tin san pham thanh cong.\n");
}

void sapXepSanPham(struct Product products[], int count) {
    if (count <= 1) { printf("Khong can sap xep.\n"); return; }
    
    int order;
    printf("Chon kieu sap xep theo GIA BAN (1: Tang dan, 2: Giam dan): ");
    if (scanf("%d", &order) != 1) { printf("Nhap khong hop le.\n"); clearInputBuffer(); return; }
    clearInputBuffer();

    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            int condition;
            if (order == 1) { 
                condition = (products[i].giaBan > products[j].giaBan);
            } else if (order == 2) { 
                condition = (products[i].giaBan < products[j].giaBan);
            } else {
                printf("Loi: Lua chon khong hop le. Sap xep bi huy.\n");
                return;
            }

            if (condition) { swapProducts(&products[i], &products[j]); }
        }
    }
    printf("Da sap xep san pham thanh cong theo gia ban.\n");
    hienThiDanhSach(products, count);
}

void timKiemSanPham(struct Product products[], int count) {
    char ma[ID_LEN];
    printf("Nhap MA SAN PHAM can tim: ");
    scanf("%s", ma); clearInputBuffer();

    int index = timIndexTheoMa(products, count, ma);

    if (index != -1) {
        printf("\n--- Thong tin san pham tim thay ---\n");
        printf("  Ma SP: %s\n", products[index].maSP);
        printf("  Ten SP: %s\n", products[index].tenSP);
        printf("  Gia nhap: %.2f\n", products[index].giaNhap);
        printf("  Gia ban: %.2f\n", products[index].giaBan);
        printf("  So luong ton: %d\n", products[index].soLuong);
    } else {
        printf("Khong tim thay san pham voi Ma \"%s\".\n", ma);
    }
}

void banSanPham(struct Product products[], int count, double *doanhThu) {
    char ma[ID_LEN];
    int soLuongBan;
    
    printf("Nhap MA SAN PHAM muon ban: ");
    scanf("%s", ma); clearInputBuffer();
    
    int index = timIndexTheoMa(products, count, ma);

    if (index == -1) {
        printf("Loi: Khong tim thay san pham voi Ma \"%s\".\n", ma);
        return;
    }
    
    if (products[index].soLuong == 0) {
        printf("San pham \"%s\" da HET HANG.\n", products[index].tenSP);
        return;
    }

    printf("Nhap so luong can ban (hien co: %d): ", products[index].soLuong);
    if (scanf("%d", &soLuongBan) != 1 || soLuongBan <= 0) { printf("Nhap so luong khong hop le.\n"); clearInputBuffer(); return; }
    clearInputBuffer();

    if (soLuongBan > products[index].soLuong) {
        printf("Loi: Khong du hang. Chi con %d san pham.\n", products[index].soLuong);
        return;
    }
    
    double loiNhuan = (products[index].giaBan - products[index].giaNhap) * soLuongBan;
    *doanhThu += loiNhuan;
    products[index].soLuong -= soLuongBan;

    printf("\nBan thanh cong %d san pham \"%s\" voi gia %.2f.\n", soLuongBan, products[index].tenSP, products[index].giaBan);
    printf("Loi nhuan (doanh thu) tang: %.2lf\n", loiNhuan);
    printf("So luong ton kho con lai: %d\n", products[index].soLuong);
}

void hienThiDoanhThu(double doanhThu) {
    printf("\n====================== DOANH THU HIEN TAI ======================\n");
    printf("Tong Doanh thu (loi nhuan thuan) hien tai: %.2lf VND\n", doanhThu);
    printf("================================================================\n");
}
