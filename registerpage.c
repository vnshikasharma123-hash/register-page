#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct User {
    char username[50];
    char password[50];
};

struct Item {
    char name[50];
    int qty;
};

struct Item inventory[] = {
    {"Apple", 100},
    {"Banana", 50},
    {"Mango", 75}
};

void registerUser() {
    struct User u;
    FILE *fp;
    char uname[50];

    printf("Enter username: ");
    scanf("%s", u.username);
    printf("Enter password: ");
    scanf("%s", u.password);

    // Check if username exists
    fp = fopen("users.dat", "rb");
    if (fp) {
        struct User temp;
        while (fread(&temp, sizeof(temp), 1, fp)) {
            if (strcmp(temp.username, u.username) == 0) {
                printf("Username already exists!\n");
                fclose(fp);
                return;
            }
        }
        fclose(fp);
    }

    fp = fopen("users.dat", "ab");
    fwrite(&u, sizeof(u), 1, fp);
    fclose(fp);
    printf("Registered successfully!\n");
}

void showInventory() {
    int n = sizeof(inventory) / sizeof(inventory[0]);
    printf("\n--- Inventory ---\n");
    printf("%-20s %s\n", "Item Name", "Qty");
    printf("-------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("%-20s %d\n", inventory[i].name, inventory[i].qty);
    }
}

void loginUser() {
    struct User u;
    FILE *fp;
    int found = 0;

    printf("Enter username: ");
    scanf("%s", u.username);
    printf("Enter password: ");
    scanf("%s", u.password);

    fp = fopen("users.dat", "rb");
    if (!fp) {
        printf("No users registered yet!\n");
        return;
    }

    struct User temp;
    while (fread(&temp, sizeof(temp), 1, fp)) {
        if (strcmp(temp.username, u.username) == 0 &&
            strcmp(temp.password, u.password) == 0) {
            found = 1;
            break;
        }
    }
    fclose(fp);

    if (found) {
        printf("Login successful! Welcome, %s\n", u.username);
        showInventory();
    } else {
        printf("Invalid username or password!\n");
    }
}

int main() {
    int choice;
    do {
        printf("\n===== MENU =====\n");
        printf("1. Register\n");
        printf("2. Login\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: registerUser(); break;
            case 2: loginUser(); break;
            case 3: printf("Goodbye!\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while (choice != 3);

    return 0;
}
