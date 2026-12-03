
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "restaurant.h"

void displayMenu(struct MenuItem menu[], int count) {
    printf("\n--- RESTAURANT MENU ---\n");
    if (count == 0) {
        printf("Menu is empty!\n");
        return;
    }
    printf("%-5s %-20s %-10s %-10s\n", "ID", "Item Name", "Price (Rs)", "Stock");
    printf("--------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-5d %-20s Rs. %-7.2f %-10d\n", menu[i].id, menu[i].name, menu[i].price, menu[i].stock);
    }
}

void addMenuItem(struct MenuItem menu[], int *count) {
    printf("Enter Item ID: ");
    scanf("%d", &menu[*count].id);
    printf("Enter Item Name: ");
    scanf(" %[^\n]", menu[*count].name);
    printf("Enter Price: ");
    scanf("%f", &menu[*count].price);
    printf("Enter Stock Quantity: ");
    scanf("%d", &menu[*count].stock);
    (*count)++;
    saveMenuToFile(menu, *count);
    printf("Item added successfully!\n");
}

void updateMenuItem(struct MenuItem menu[], int count) {
    int id, found = 0;
    printf("Enter Item ID to update: ");
    scanf("%d", &id);
    for (int i = 0; i < count; i++) {
        if (menu[i].id == id) {
            printf("Enter new price: ");
            scanf("%f", &menu[i].price);
            printf("Enter new stock: ");
            scanf("%d", &menu[i].stock);
            saveMenuToFile(menu, count);
            printf("Item updated successfully!\n");
            found = 1;
            break;
        }
    }
    if (!found) printf("Item ID not found!\n");
}

void deleteMenuItem(struct MenuItem menu[], int *count) {
    int id, found = 0;
    printf("Enter Item ID to delete: ");
    scanf("%d", &id);
    for (int i = 0; i < *count; i++) {
        if (menu[i].id == id) {
            for (int j = i; j < *count - 1; j++) {
                menu[j] = menu[j + 1];
            }
            (*count)--;
            saveMenuToFile(menu, *count);
            printf("Item deleted successfully!\n");
            found = 1;
            break;
        }
    }
    if (!found) printf("Item ID not found!\n");
}

void searchMenuItem(struct MenuItem menu[], int count) {
    char name[50];
    int found = 0;
    printf("Enter item name to search: ");
    scanf(" %[^\n]", name);
    for (int i = 0; i < count; i++) {
        if (strcasecmp(menu[i].name, name) == 0) {
            printf("Found: ID: %d | Name: %s | Price: Rs. %.2f | Stock: %d\n", menu[i].id, menu[i].name, menu[i].price, menu[i].stock);
            found = 1;
            break;
        }
    }
    if (!found) printf("Item not found in menu.\n");
}

void sortMenuByPrice(struct MenuItem menu[], int count) {
    struct MenuItem temp;
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (menu[j].price > menu[j + 1].price) {
                temp = menu[j];
                menu[j] = menu[j + 1];
                menu[j + 1] = temp;
            }
        }
    }
    printf("Menu sorted by price successfully!\n");
    displayMenu(menu, count);
}

void lowStockAlert(struct MenuItem menu[], int count) {
    printf("\n--- LOW STOCK ITEMS (Stock < 5) ---\n");
    int flag = 0;
    for (int i = 0; i < count; i++) {
        if (menu[i].stock < 5) {
            printf("ID: %d | Name: %s | Stock Left: %d\n", menu[i].id, menu[i].name, menu[i].stock);
            flag = 1;
        }
    }
    if (!flag) printf("All items have sufficient stock.\n");
}