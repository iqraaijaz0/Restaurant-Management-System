#include <stdio.h>
#include <stdlib.h>
#include "restaurant.h"

int main() {
    struct MenuItem menu[100];
    struct CartItem cart[50];
    int menuCount = 0;
    int cartCount = 0;
    int choice;

    loadMenuFromFile(menu, &menuCount);

    while (1) {
        displayWelcomeBanner();
        printf("1. View Menu\n");
        printf("2. Add Item to Cart\n");
        printf("3. View Cart & Checkout\n");
        printf("4. Admin Panel\n");
        printf("5. Staff Panel\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayMenu(menu, menuCount);
                break;
            case 2: {
                int id, qty;
                displayMenu(menu, menuCount);
                printf("Enter Item ID to buy: ");
                scanf("%d", &id);
                printf("Enter Quantity: ");
                scanf("%d", &qty);
                addToCart(cart, &cartCount, menu, menuCount, id, qty);
                break;
            }
            case 3:
                if (cartCount == 0) {
                    printf("Your cart is empty!\n");
                } else {
                    generateBill(cart, cartCount, 0, calculateTax(calculateSubtotal(cart, cartCount)));
                    cartCount = 0; // Clear cart after billing
                }
                break;
            case 4:
                if (adminLogin()) {
                    int adminChoice;
                    do {
                        printf("\n--- ADMIN PANEL ---\n");
                        printf("1. Add Menu Item\n");
                        printf("2. Update Menu Item\n");
                        printf("3. Delete Menu Item\n");
                        printf("4. View Sales Report\n");
                        printf("5. Low Stock Alert\n");
                        printf("6. Back to Main Menu\n");
                        printf("Enter choice: ");
                        scanf("%d", &adminChoice);

                        switch (adminChoice) {
                            case 1: addMenuItem(menu, &menuCount); break;
                            case 2: updateMenuItem(menu, menuCount); break;
                            case 3: deleteMenuItem(menu, &menuCount); break;
                            case 4: dailySalesReport(); break;
                            case 5: lowStockAlert(menu, menuCount); break;
                        }
                    } while (adminChoice != 6);
                }
                break;
            case 5:
                if (staffLogin()) {
                    int staffChoice;
                    do {
                        printf("\n--- STAFF PANEL ---\n");
                        printf("1. View Menu\n");
                        printf("2. Search Item\n");
                        printf("3. Sort Menu by Price\n");
                        printf("4. Back to Main Menu\n");
                        printf("Enter choice: ");
                        scanf("%d", &staffChoice);

                        switch (staffChoice) {
                            case 1: displayMenu(menu, menuCount); break;
                            case 2: searchMenuItem(menu, menuCount); break;
                            case 3: sortMenuByPrice(menu, menuCount); break;
                        }
                    } while (staffChoice != 4);
                }
                break;
            case 6:
                saveMenuToFile(menu, menuCount);
                printf("Exiting program. Thank you!\n");
                exit(0);
            default:
                printf("Invalid choice! Try again.\n");
        }
    }
    return 0;
}