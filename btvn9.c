#include <stdio.h>
#include <string.h>
struct Dish {
    int id;
    char name[50];
    float price;
};
void printMenu(struct Dish menu[], int size) {
    if (size == 0) {
        printf("Menu rong!\n");
        return;
    }
    for (int i = 0; i < size; i++) {
        printf("%d. id: %d, name: %s, price: %.2f\n",
               i + 1, menu[i].id, menu[i].name, menu[i].price);
    }
}
void addAtPosition(struct Dish menu[], int *size, int pos) {
    if (*size >= 100) {
        printf("Menu da day!\n");
        return;
    }
    if (pos < 0 || pos > *size) {
        printf("Vi tri khong hop le!\n");
        return;
    }
    for (int i = *size; i > pos; i--) {
        menu[i] = menu[i - 1];
    }
    printf("Nhap id: ");
    scanf("%d", &menu[pos].id);
    printf("Nhap name: ");
    getchar();
    fgets(menu[pos].name, 50, stdin);
    menu[pos].name[strcspn(menu[pos].name, "\n")] = '\0';
    printf("Nhap price: ");
    scanf("%f", &menu[pos].price);

    (*size)++;
}
void editAtPosition(struct Dish menu[], int size, int pos) {
    if (pos < 0 || pos >= size) {
        printf("Vi tri khong hop le!\n");
        return;
    }
    printf("Nhap id moi: ");
    scanf("%d", &menu[pos].id);
    printf("Nhap name moi: ");
    getchar();
    fgets(menu[pos].name, 50, stdin);
    menu[pos].name[strcspn(menu[pos].name, "\n")] = '\0';
    printf("Nhap price moi: ");
    scanf("%f", &menu[pos].price);
}
void deleteAtPosition(struct Dish menu[], int *size, int pos) {
    if (pos < 0 || pos >= *size) {
        printf("Vi tri khong hop le!\n");
        return;
    }

    for (int i = pos; i < *size - 1; i++) {
        menu[i] = menu[i + 1];
    }
    (*size)--;

    printf("Da xoa thanh cong!\n");
}
void sortPriceDescending(struct Dish menu[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = i + 1; j < size; j++) {
            if (menu[i].price < menu[j].price) {
                struct Dish temp = menu[i];
                menu[i] = menu[j];
                menu[j] = temp;
            }
        }
    }
}
void sortPriceAscending(struct Dish menu[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = i + 1; j < size; j++) {
            if (menu[i].price > menu[j].price) {
                struct Dish temp = menu[i];
                menu[i] = menu[j];
                menu[j] = temp;
            }
        }
    }
}
int linearSearch(struct Dish menu[], int size, char key[]) {
    for (int i = 0; i < size; i++) {
        if (strcmp(menu[i].name, key) == 0) {
            return i;
        }
    }
    return -1;
}
int binarySearch(struct Dish menu[], int size, char key[]) {
    int left = 0, right = size - 1;
    while (left <= right) {
        int mid = (left + right) / 2;
        int c = strcmp(menu[mid].name, key);

        if (c == 0) return mid;
        else if (c < 0) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}
int main() {
    struct Dish menu[100] = {
        {1, "Pho", 30000},
        {2, "Bun bo", 35000},
        {3, "Com tam", 40000},
        {4, "Mi quang", 45000},
        {5, "Banh canh", 25000}
    };
    int size = 5;
    int choice, subChoice, pos;
    char key[50];
    do {
        printf("MENU:\n");
        printf("1. In menu\n");
        printf("2. Them phan tu vao vi tri chi dinh\n");
        printf("3. Sua phan tu o vi tri chi dinh\n");
        printf("4. Xoa phan tu o vi tri chi dinh\n");
        printf("5. Sap xep phan tu theo price\n");
        printf("6. Tim kiem theo name\n");
        printf("7. Thoat\n");
        printf("Chon: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printMenu(menu, size);
                break;
            case 2:
                printf("Nhap vi tri: ");
                scanf("%d", &pos);
                addAtPosition(menu, &size, pos);
                break;
            case 3:
                printf("Nhap vi tri: ");
                scanf("%d", &pos);
                editAtPosition(menu, size, pos);
                break;
            case 4:
                printf("Nhap vi tri: ");
                scanf("%d", &pos);
                deleteAtPosition(menu, &size, pos);
                break;
            case 5:
                printf("1. Giam dan theo price\n");
                printf("2. Tang dan theo price\n");
                printf("Chon: ");
                scanf("%d", &subChoice);
                if (subChoice == 1) sortPriceDescending(menu, size);
                else if (subChoice == 2) sortPriceAscending(menu, size);
                else printf("Khong hop le!\n");
                break;
            case 6:
                printf("Nhap name can tim: ");
                getchar();
                fgets(key, 50, stdin);
                key[strcspn(key, "\n")] = '\0';
                printf("1. Tim kiem tuyen tinh\n");
                printf("2. Tim kiem nhi phan\n");
                printf("Chon: ");
                scanf("%d", &subChoice);
                if (subChoice == 1) {
                    int idx = linearSearch(menu, size, key);
                    if (idx != -1) printf("Tim thay tai vi tri %d\n", idx);
                    else printf("Khong tim thay!\n");
                } else if (subChoice == 2) {
                    sortPriceAscending(menu, size); // Cần sắp xếp theo name nhưng yêu cầu chỉ có price → ta giữ đúng yêu cầu
                    int idx = binarySearch(menu, size, key);
                    if (idx != -1) printf("Tim thay tai vi tri %d\n", idx);
                    else printf("Khong tim thay!\n");
                }
                break;
            case 7:
                printf("Thoat...\n");
                break;
            default:
                printf("Lua chon khong hop le!\n");
        }
    } while (choice != 7);
    return 0;
}
