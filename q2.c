#include <stdio.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define CART 40

// Function to get customer details
void getCustomerDetails(char customer_name[50], char customer_id[11]) {
    printf("\nPlease enter your name: ");
    fgets(customer_name, 50, stdin);
    customer_name[strcspn(customer_name, "\n")] = '\0';
    
    printf("\nPlease enter your CNIC: ");
    fgets(customer_id, 11, stdin);
    customer_id[strcspn(customer_id, "\n")] = '\0';
}

// Function to display all products
void displayProducts(char productcode[MAX_PRODUCTS][10], int quantity[MAX_PRODUCTS], char productname[MAX_PRODUCTS][50], float price[MAX_PRODUCTS], int pcounter) {
    printf("\nAvailable Products:\n");
    printf("ID\tName\t\tQuantity\tPrice\n");
    for (int i = 0; i < pcounter; i++) {
        printf("%s\t%s\t%d\t\t%.2f\n", productcode[i], productname[i], quantity[i], price[i]);
    }
}

// Function to update inventory
void updateInventory(char productcode[MAX_PRODUCTS][10], int quantity[], int pcounter) {
    char id[10];
    int newQuantity;

    printf("Enter product ID to update: ");
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = '\0';

    printf("Enter new quantity: ");
    scanf("%d", &newQuantity);
    getchar(); // Clear newline character

    for (int i = 0; i < pcounter; i++) {
        if (strcmp(productcode[i], id) == 0) {
            quantity[i] = newQuantity;
            printf("Inventory has been updated for product ID %s.\n", id);
            return;
        }
    }
    printf("Product ID could not be found!\n");
}

// Function to add items to the cart
void addToCart(char productcode[MAX_PRODUCTS][10], char productname[MAX_PRODUCTS][50], int quantity[MAX_PRODUCTS], float price[MAX_PRODUCTS], int pcounter, char cartIDs[CART][10], int cartQuantities[CART], int *cartCount) {
    char id[10];
    int qty;

    do {
        printf("\nEnter product ID to add to the cart (or type 'exit' to finish): ");
        fgets(id, sizeof(id), stdin);
        id[strcspn(id, "\n")] = '\0';

        if (strcmp(id, "exit") == 0) {
            break;
        }

        printf("Enter quantity: ");
        scanf("%d", &qty);
        getchar(); // Clear newline character

        for (int i = 0; i < pcounter; i++) {
            if (strcmp(productcode[i], id) == 0) {
                if (quantity[i] >= qty) {
                    strcpy(cartIDs[*cartCount], id);
                    cartQuantities[*cartCount] = qty;
                    (*cartCount)++;
                    quantity[i] -= qty; // Update inventory
                    printf("Added %d of %s to cart successfully.\n", qty, productname[i]);
                } else {
                    printf("Error: Less quantity in stock!\n");
                }
                break;
            }
        }
    } while (1);
}

// Function to show the invoice
void showInvoice(char cartIDs[CART][10], int cartQuantities[CART], char productname[MAX_PRODUCTS][50], float price[MAX_PRODUCTS], int cartCount) {
    printf("\nInvoice:\n");
    printf("ID\tName\t\tQuantity\tPrice\t\tTotal\n");
    float total = 0;

    for (int i = 0; i < cartCount; i++) {
        for (int j = 0; j < MAX_PRODUCTS; j++) {
            if (strcmp(cartIDs[i], productname[j]) == 0) {
                float itemTotal = cartQuantities[i] * price[j];
                printf("%s\t%s\t%d\t\t%.2f\t%.2f\n", cartIDs[i], productname[j], cartQuantities[i], price[j], itemTotal);
                total += itemTotal;
                break;
            }
        }
    }

    int EidCustomer;
    printf("Do you have a discount voucher of Eid2025? (1 for Yes, 0 for No): ");
    scanf("%d", &EidCustomer);
    
    if (EidCustomer == 1) {
        float discount = total * 0.25;
        printf("Discount: %.2f\n", discount);
        total -= discount;
    }

    printf("Total Amount: %.2f\n", total);
}

int main() {
    char customer_name[50];
    char customer_id[11];
    char productcode[MAX_PRODUCTS][10] = {"001", "002", "003"};
    int quantity[MAX_PRODUCTS] = {50, 100, 80};
    char productname[MAX_PRODUCTS][50] = {"Apple", "Banana", "Orange"};
    float price[MAX_PRODUCTS] = {0.5, 0.3, 0.4};
    int pcounter = 3;

    char cartIDs[CART][10];
    int cartQuantities[CART] = {0};
    int cartCount = 0;

    

    int choice;
    do {
        printf("\nMenu:\n");
        printf("1. enter your details\n");
        printf("2. View Products\n");
        printf("3. Add to Cart\n");
        printf("4. Update Inventory\n");
        printf("5. Show Invoice\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Clear newline character

        switch (choice) {
            case 1:
                getCustomerDetails(customer_name, customer_id); // Get customer details
                break;
            case 2:
                displayProducts(productcode, quantity, productname, price, pcounter);
                break;
            case 3:
                addToCart(productcode, productname, quantity, price, pcounter, cartIDs, cartQuantities, &cartCount);
                break;
            case 4:
                updateInventory(productcode, quantity, pcounter);
                break;
            case 5:
                showInvoice(cartIDs, cartQuantities, productname, price, cartCount);
                break;
            case 6:
                printf("Exiting the program. Thank you!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 6);

    return 0;
}