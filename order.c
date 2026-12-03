#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "restaurant.h"

void viewCart(struct CartItem cart[], int cartCount) {
    printf("\n--- CURRENT CART ---\n");
    if (cartCount == 0) {
        printf("Cart is empty.\n");
        return;
    }
    printf("%-5s %-20s %-10s %-5s %-10s\n", "ID", "Item Name", "Price", "Qty", "Total");
    printf("--------------------------------------------------\n");
    for (int i = 0; i < cartCount; i++) {
        printf("%-5d %-20s Rs. %-7.2f %-5d Rs. %.2f\n", cart[i].id, cart[i].name, cart[i].price, cart[i].qty, cart[i].price * cart[i].qty);
    }
}

void addToCart(struct CartItem cart[], int *cartCount, struct MenuItem menu[], int count, int id, int qty) {
    int foundIndex = -1;
    for (int i = 0; i < count; i++) {
        if (menu[i].id == id) {
            foundIndex = i;
            break;
        }
    }
    if (foundIndex == -1) {
        printf("Item ID not found in menu!\n");
        return;
    }
    if (menu[foundIndex].stock < qty) {
        printf("Sorry! Insufficient stock available.\n");
        return;
    }
    
    cart[*cartCount].id = menu[foundIndex].id;
    strcpy(cart[*cartCount].name, menu[foundIndex].name);
    cart[*cartCount].price = menu[foundIndex].price;
    cart[*cartCount].qty = qty;
    menu[foundIndex].stock -= qty;
    (*cartCount)++;
    printf("Item added to cart successfully!\n");
}

void removeFromCart(struct CartItem cart[], int *cartCount, int id) {
    int found = 0;
    for (int i = 0; i < *cartCount; i++) {
        if (cart[i].id == id) {
            for (int j = i; j < *cartCount - 1; j++) {
                cart[j] = cart[j + 1];
            }
            (*cartCount)--;
            printf("Item removed from cart.\n");
            found = 1;
            break;
        }
    }
    if (!found) printf("Item not found in cart.\n");
}

void modifyCart(struct CartItem cart[], int cartCount, int id, int newQty) {
    for (int i = 0; i < cartCount; i++) {
        if (cart[i].id == id) {
            cart[i].qty = newQty;
            printf("Cart updated successfully!\n");
            return;
        }
    }
    printf("Item not found in cart.\n");
}

float calculateSubtotal(struct CartItem cart[], int cartCount) {
    float subtotal = 0;
    for (int i = 0; i < cartCount; i++) {
        subtotal += cart[i].price * cart[i].qty;
    }
    return subtotal;
}

float applyDiscount(float subtotal, int discountCode) {
    if (discountCode == 101) {
        printf("Discount applied: 10%%\n");
        return subtotal * 0.90;
    } else if (discountCode == 202) {
        printf("Discount applied: 20%%\n");
        return subtotal * 0.80;
    }
    return subtotal;
}

float calculateTax(float amount) {
    return amount * 0.05; // 5% GST
}

void generateBill(struct CartItem cart[], int cartCount, float discount, float tax) {
    float subtotal = calculateSubtotal(cart, cartCount);
    float finalTotal = subtotal - (subtotal - discount) + tax; 
    // Simplified bill printing
    printf("\n================ BILL ================\n");
    viewCart(cart, cartCount);
    printf("--------------------------------------\n");
    printf("Subtotal: Rs. %.2f\n", subtotal);
    printf("Tax (5%): Rs. %.2f\n", tax);
    printf("Total Amount: Rs. %.2f\n", subtotal + tax);
    printf("======================================\n");
    saveOrderHistory(cart, cartCount, subtotal + tax);
}

void saveOrderHistory(struct CartItem cart[], int cartCount, float total) {
    FILE *file = fopen("sales_history.txt", "a");
    if (file == NULL) return;
    fprintf(file, "Order Total: Rs. %.2f\n", total);
    fclose(file);
}

void viewOrderHistory() {
    FILE *file = fopen("sales_history.txt", "r");
    if (file == NULL) {
        printf("No sales history found.\n");
        return;
    }
    char ch;
    printf("\n--- SALES HISTORY ---\n");
    while ((ch = fgetc(file)) != EOF) {
        putchar(ch);
    }
    fclose(file);
}