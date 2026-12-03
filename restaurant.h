#ifndef RESTAURANT_H
#define RESTAURANT_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct MenuItem {
    int id;
    char name[50];
    float price;
    int stock;
};

struct CartItem {
    int id;
    char name[50];
    float price;
    int qty;
};

// Function Declarations
void loadMenuFromFile(struct MenuItem menu[], int *count);
void saveMenuToFile(struct MenuItem menu[], int count);
void displayMenu(struct MenuItem menu[], int count);
void addMenuItem(struct MenuItem menu[], int *count);
void updateMenuItem(struct MenuItem menu[], int count);
void deleteMenuItem(struct MenuItem menu[], int *count);
void searchMenuItem(struct MenuItem menu[], int count);
void sortMenuByPrice(struct MenuItem menu[], int count);
void lowStockAlert(struct MenuItem menu[], int count);

void viewCart(struct CartItem cart[], int cartCount);
void addToCart(struct CartItem cart[], int *cartCount, struct MenuItem menu[], int count, int id, int qty);
void removeFromCart(struct CartItem cart[], int *cartCount, int id);
void modifyCart(struct CartItem cart[], int cartCount, int id, int newQty);
float calculateSubtotal(struct CartItem cart[], int cartCount);
float applyDiscount(float subtotal, int discountCode);
float calculateTax(float amount);
void generateBill(struct CartItem cart[], int cartCount, float discount, float tax);
void saveOrderHistory(struct CartItem cart[], int cartCount, float total);
void viewOrderHistory();

int adminLogin();
int staffLogin();
void dailySalesReport();
void changePassword();
void systemBackup();
void viewFeedback();
void submitFeedback();
void displayWelcomeBanner();
void clearScreen();

#endif
