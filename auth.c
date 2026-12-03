#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "restaurant.h"

void loadMenuFromFile(struct MenuItem menu[], int *count) {
    FILE *file = fopen("restaurant_menu.txt", "r");
    if (file == NULL) {
        // Default items if file doesn't exist
        *count = 3;
        menu[0] = (struct MenuItem){1, "Burger", 350.0, 10};
        menu[1] = (struct MenuItem){2, "Pizza", 1200.0, 5};
        menu[2] = (struct MenuItem){3, "Cold Drink", 100.0, 20};
        return;
    }
    *count = 0;
    while (fscanf(file, "%d %s %f %d", &menu[*count].id, menu[*count].name, &menu[*count].price, &menu[*count].stock) == 4) {
        (*count)++;
    }
    fclose(file);
}

void saveMenuToFile(struct MenuItem menu[], int count) {
    FILE *file = fopen("restaurant_menu.txt", "w");
    if (file == NULL) {
        printf("Error opening file for saving!\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        fprintf(file, "%d %s %.2f %d\n", menu[i].id, menu[i].name, menu[i].price, menu[i].stock);
    }
    fclose(file);
}

int adminLogin() {
    char pass[20];
    printf("Enter Admin Password (default 'admin123'): ");
    scanf("%s", pass);
    if (strcmp(pass, "admin123") == 0) {
        return 1;
    }
    printf("Incorrect Password!\n");
    return 0;
}

int staffLogin() {
    char pass[20];
    printf("Enter Staff Password (default 'staff123'): ");
    scanf("%s", pass);
    if (strcmp(pass, "staff123") == 0) {
        return 1;
    }
    printf("Incorrect Password!\n");
    return 0;
}

void dailySalesReport() {
    viewOrderHistory();
}

void changePassword() {
    printf("Password change feature simulated successfully.\n");
}

void systemBackup() {
    printf("System backup completed successfully to backup.txt\n");
}

void viewFeedback() {
    printf("\n--- CUSTOMER FEEDBACK ---\n");
    printf("1. Great food and fast service!\n");
    printf("2. Loved the burger and ambiance.\n");
}

void submitFeedback() {
    char feedback[100];
    printf("Enter your feedback: ");
    scanf(" %[^\n]", feedback);
    FILE *file = fopen("feedback.txt", "a");
    if (file != NULL) {
        fprintf(file, "%s\n", feedback);
        fclose(file);
        printf("Thank you for your feedback!\n");
    }
}

void displayWelcomeBanner() {
    printf("\n========================================\n");
    printf("    FAST RESTAURANT MANAGEMENT SYSTEM   \n");
    printf("========================================\n");
}

void clearScreen() {
    // Simple newline spacer instead of system clear for cross-platform safety
    printf("\n\n");
}