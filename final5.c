#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Employee {
    int id;
    char name[50];
    float salary;
};

struct Product {
    int id;
    char name[50];
    float price;
    int quantity;
};

struct Employee employees[100];
struct Product products[100];
int employeeCount = 0;
int productCount = 0;
int isAdmin = 0;

void clearScreen() {
    system("cls");
}

void waitEnter() {
    printf("\nPress Enter to continue...");
    getchar();
    getchar();
}

void getString(char *str, int length) {
    fgets(str, length, stdin);
    str[strcspn(str, "\n")] = 0;
}

int getInt() {
    int value;
    while (scanf("%d", &value) != 1) {
        printf("Invalid input. Please enter a number: ");
        while (getchar() != '\n'); 
    }
    return value;
}

float getFloat() {
    float value;
    while (scanf("%f", &value) != 1) {
        printf("Invalid input. Please enter a number: ");
        while (getchar() != '\n'); 
    }
    return value;
}

int login() {
    char username[20];
    char password[20];

    clearScreen();
    printf("========================================\n");
    printf("        FACTORY MANAGEMENT SYSTEM      \n");
    printf("========================================\n\n");

    printf("Username: ");
    scanf("%19s", username);
    printf("Password: ");
    scanf("%19s", password);

    if (strcmp(username, "admin") == 0 && strcmp(password, "1234") == 0) {
        isAdmin = 1;
        return 1;
    }

    if (strcmp(username, "user") == 0 && strcmp(password, "0000") == 0) {
        isAdmin = 0;
        return 1;
    }

    return 0;
}

void loadData() {
    FILE *file;

    file = fopen("employees.dat", "rb");
    if (file != NULL) {
        fread(&employeeCount, sizeof(int), 1, file);
        if (employeeCount > 100) employeeCount = 100;
        fread(employees, sizeof(struct Employee), employeeCount, file);
        fclose(file);
    }

    file = fopen("products.dat", "rb");
    if (file != NULL) {
        fread(&productCount, sizeof(int), 1, file);
        if (productCount > 100) productCount = 100; 
        fread(products, sizeof(struct Product), productCount, file);
        fclose(file);
    }
}

void saveData() {
    FILE *file;

    file = fopen("employees.dat", "wb");
    if (file != NULL) {
        fwrite(&employeeCount, sizeof(int), 1, file);
        fwrite(employees, sizeof(struct Employee), employeeCount, file);
        fclose(file);
    }

    file = fopen("products.dat", "wb");
    if (file != NULL) {
        fwrite(&productCount, sizeof(int), 1, file);
        fwrite(products, sizeof(struct Product), productCount, file);
        fclose(file);
    }
}

void resetAllData() {
    char confirm;
    printf("Are you sure you want to reset ALL data? This cannot be undone! (y/n): ");
    scanf(" %c", &confirm);
    
    if (confirm == 'y' || confirm == 'Y') {
        employeeCount = 0;
        productCount = 0;
        saveData();
        printf("All data has been reset successfully!\n");
    } else {
        printf("Reset cancelled.\n");
    }
    waitEnter();
}

void employeeMenu();
void productMenu();
void reportsMenu();
void addEmployee();
void viewEmployees();
void searchEmployee();
void updateEmployee();
void deleteEmployee();
void addProduct();
void viewProducts();
void searchProduct();
void updateProduct();
void deleteProduct();
void showTotalSalary();
void showTotalStock();
void sortEmployees();

void mainMenu() {
    int choice;

    while (1) {
        clearScreen();
        printf("========================================\n");
        printf("               MAIN MENU               \n");
        printf("========================================\n");
        printf("User: %s\n\n", isAdmin ? "ADMIN" : "USER");

        printf("1. Employee Management\n");
        printf("2. Product Management\n");
        printf("3. Reports\n");
        if (isAdmin) {
            printf("4. Reset All Data\n");
            printf("5. Exit\n");
        } else {
            printf("4. Exit\n");
        }
        printf("Choice: ");

        choice = getInt();

        if (choice == 1) {
            employeeMenu();
        } else if (choice == 2) {
            productMenu();
        } else if (choice == 3) {
            reportsMenu();
        } else if (isAdmin && choice == 4) {
            resetAllData();
        } else if ((isAdmin && choice == 5) || (!isAdmin && choice == 4)) {
            saveData();
            printf("Goodbye!\n");
            exit(0);
        } else {
            printf("Invalid choice!\n");
            waitEnter();
        }
    }
}

void employeeMenu() {
    int choice;

    while (1) {
        clearScreen();
        printf("========================================\n");
        printf("           EMPLOYEE MANAGEMENT          \n");
        printf("========================================\n\n");

        if (isAdmin) {
            printf("1. Add Employee\n");
            printf("2. View Employees\n");
            printf("3. Search Employee\n");
            printf("4. Update Employee\n");
            printf("5. Delete Employee\n");
            printf("6. Back to Main Menu\n");
        } else {
            printf("1. View Employees\n");
            printf("2. Search Employee\n");
            printf("3. Back to Main Menu\n");
        }

        printf("Choice: ");
        choice = getInt();

        if (isAdmin) {
            if (choice == 1) {
                addEmployee();
            } else if (choice == 2) {
                viewEmployees();
            } else if (choice == 3) {
                searchEmployee();
            } else if (choice == 4) {
                updateEmployee();
            } else if (choice == 5) {
                deleteEmployee();
            } else if (choice == 6) {
                return;
            } else {
                printf("Invalid choice!\n");
                waitEnter();
            }
        } else {
            if (choice == 1) {
                viewEmployees();
            } else if (choice == 2) {
                searchEmployee();
            } else if (choice == 3) {
                return;
            } else {
                printf("Invalid choice!\n");
                waitEnter();
            }
        }
    }
}

void addEmployee() {
    if (employeeCount >= 100) {
        printf("Storage full! Cannot add more employees.\n");
        waitEnter();
        return;
    }

    struct Employee e;

    printf("\n========================================\n");
    printf("             ADD EMPLOYEE              \n");
    printf("========================================\n");
    printf("Enter ID: ");
    e.id = getInt();

    for (int i = 0; i < employeeCount; i++) {
        if (employees[i].id == e.id) {
            printf("Error: ID already exists!\n");
            waitEnter();
            return;
        }
    }

    printf("Enter Name: ");
    getchar(); 
    getString(e.name, 50);

    printf("Enter Salary: ");
    e.salary = getFloat();

    employees[employeeCount] = e;
    employeeCount++;
    saveData();

    printf("Employee added successfully!\n");
    waitEnter();
}

void viewEmployees() {
    if (employeeCount == 0) {
        printf("No employees found in the system.\n");
        waitEnter();
        return;
    }

    printf("\n========================================\n");
    printf("            ALL EMPLOYEES              \n");
    printf("========================================\n");
    printf("ID\tName\t\t\tSalary\n");
    printf("----------------------------------------\n");

    for (int i = 0; i < employeeCount; i++) {
        printf("%d\t%-20s\t%.2f\n", employees[i].id, employees[i].name, employees[i].salary);
    }

    waitEnter();
}

void searchEmployee() {
    if (employeeCount == 0) {
        printf("No employees to search!\n");
        waitEnter();
        return;
    }

    int id;
    printf("Enter Employee ID to search: ");
    id = getInt();

    for (int i = 0; i < employeeCount; i++) {
        if (employees[i].id == id) {
            printf("\n========================================\n");
            printf("           EMPLOYEE FOUND              \n");
            printf("========================================\n");
            printf("ID: %d\n", employees[i].id);
            printf("Name: %s\n", employees[i].name);
            printf("Salary: %.2f\n", employees[i].salary);
            waitEnter();
            return;
        }
    }

    printf("Employee not found!\n");
    waitEnter();
}

void updateEmployee() {
    if (employeeCount == 0) {
        printf("No employees to update!\n");
        waitEnter();
        return;
    }

    int id;
    printf("Enter Employee ID to update: ");
    id = getInt();

    for (int i = 0; i < employeeCount; i++) {
        if (employees[i].id == id) {
            printf("\n========================================\n");
            printf("           UPDATE EMPLOYEE             \n");
            printf("========================================\n");
            printf("Current Name: %s\n", employees[i].name);
            printf("Enter new name: ");
            getchar(); 
            getString(employees[i].name, 50);

            printf("Current Salary: %.2f\n", employees[i].salary);
            printf("Enter new salary: ");
            employees[i].salary = getFloat();

            saveData();
            printf("Employee updated successfully!\n");
            waitEnter();
            return;
        }
    }

    printf("Employee not found!\n");
    waitEnter();
}

void deleteEmployee() {
    if (employeeCount == 0) {
        printf("No employees to delete!\n");
        waitEnter();
        return;
    }

    int id;
    printf("Enter Employee ID to delete: ");
    id = getInt();

    for (int i = 0; i < employeeCount; i++) {
        if (employees[i].id == id) {
            char confirm;
            printf("Are you sure you want to delete %s? (y/n): ", employees[i].name);
            scanf(" %c", &confirm);

            if (confirm == 'y' || confirm == 'Y') {
                for (int j = i; j < employeeCount - 1; j++) {
                    employees[j] = employees[j + 1];
                }
                employeeCount--;
                saveData();
                printf("Employee deleted successfully!\n");
            } else {
                printf("Deletion cancelled.\n");
            }
            waitEnter();
            return;
        }
    }

    printf("Employee not found!\n");
    waitEnter();
}

void productMenu() {
    int choice;

    while (1) {
        clearScreen();
        printf("========================================\n");
        printf("           PRODUCT MANAGEMENT          \n");
        printf("========================================\n\n");

        if (isAdmin) {
            printf("1. Add Product\n");
            printf("2. View Products\n");
            printf("3. Search Product\n");
            printf("4. Update Product\n");
            printf("5. Delete Product\n");
            printf("6. Back to Main Menu\n");
        } else {
            printf("1. View Products\n");
            printf("2. Search Product\n");
            printf("3. Back to Main Menu\n");
        }

        printf("Choice: ");
        choice = getInt();

        if (isAdmin) {
            if (choice == 1) {
                addProduct();
            } else if (choice == 2) {
                viewProducts();
            } else if (choice == 3) {
                searchProduct();
            } else if (choice == 4) {
                updateProduct();
            } else if (choice == 5) {
                deleteProduct();
            } else if (choice == 6) {
                return;
            } else {
                printf("Invalid choice!\n");
                waitEnter();
            }
        } else {
            if (choice == 1) {
                viewProducts();
            } else if (choice == 2) {
                searchProduct();
            } else if (choice == 3) {
                return;
            } else {
                printf("Invalid choice!\n");
                waitEnter();
            }
        }
    }
}

void addProduct() {
    if (productCount >= 100) {
        printf("Storage full! Cannot add more products.\n");
        waitEnter();
        return;
    }

    struct Product p;

    printf("\n========================================\n");
    printf("             ADD PRODUCT               \n");
    printf("========================================\n");
    printf("Enter ID: ");
    p.id = getInt();

    for (int i = 0; i < productCount; i++) {
        if (products[i].id == p.id) {
            printf("Error: ID already exists!\n");
            waitEnter();
            return;
        }
    }

    printf("Enter Name: ");
    getchar(); 
    getString(p.name, 50);

    printf("Enter Price: ");
    p.price = getFloat();

    printf("Enter Quantity: ");
    p.quantity = getInt();

    products[productCount] = p;
    productCount++;
    saveData();

    printf("Product added successfully!\n");
    waitEnter();
}

void viewProducts() {
    if (productCount == 0) {
        printf("No products found in the system.\n");
        waitEnter();
        return;
    }

    printf("\n========================================\n");
    printf("            ALL PRODUCTS               \n");
    printf("========================================\n");
    printf("ID\tName\t\t\tPrice\tQuantity\n");
    printf("----------------------------------------\n");

    for (int i = 0; i < productCount; i++) {
        printf("%d\t%-20s\t%.2f\t%d\n", 
               products[i].id, products[i].name, products[i].price, products[i].quantity);
    }

    waitEnter();
}

void searchProduct() {
    if (productCount == 0) {
        printf("No products to search!\n");
        waitEnter();
        return;
    }

    int id;
    printf("Enter Product ID to search: ");
    id = getInt();

    for (int i = 0; i < productCount; i++) {
        if (products[i].id == id) {
            printf("\n========================================\n");
            printf("           PRODUCT FOUND               \n");
            printf("========================================\n");
            printf("ID: %d\n", products[i].id);
            printf("Name: %s\n", products[i].name);
            printf("Price: %.2f\n", products[i].price);
            printf("Quantity: %d\n", products[i].quantity);
            waitEnter();
            return;
        }
    }

    printf("Product not found!\n");
    waitEnter();
}

void updateProduct() {
    if (productCount == 0) {
        printf("No products to update!\n");
        waitEnter();
        return;
    }

    int id;
    printf("Enter Product ID to update: ");
    id = getInt();

    for (int i = 0; i < productCount; i++) {
        if (products[i].id == id) {
            printf("\n========================================\n");
            printf("           UPDATE PRODUCT              \n");
            printf("========================================\n");
            printf("Current Name: %s\n", products[i].name);
            printf("Enter new name: ");
            getchar();
            getString(products[i].name, 50);

            printf("Current Price: %.2f\n", products[i].price);
            printf("Enter new price: ");
            products[i].price = getFloat();

            printf("Current Quantity: %d\n", products[i].quantity);
            printf("Enter new quantity: ");
            products[i].quantity = getInt();

            saveData();
            printf("Product updated successfully!\n");
            waitEnter();
            return;
        }
    }

    printf("Product not found!\n");
    waitEnter();
}

void deleteProduct() {
    if (productCount == 0) {
        printf("No products to delete!\n");
        waitEnter();
        return;
    }

    int id;
    printf("Enter Product ID to delete: ");
    id = getInt();

    for (int i = 0; i < productCount; i++) {
        if (products[i].id == id) {
            char confirm;
            printf("Are you sure you want to delete %s? (y/n): ", products[i].name);
            scanf(" %c", &confirm);

            if (confirm == 'y' || confirm == 'Y') {
                for (int j = i; j < productCount - 1; j++) {
                    products[j] = products[j + 1];
                }
                productCount--;
                saveData();
                printf("Product deleted successfully!\n");
            } else {
                printf("Deletion cancelled.\n");
            }
            waitEnter();
            return;
        }
    }

    printf("Product not found!\n");
    waitEnter();
}

void reportsMenu() {
    int choice;

    while (1) {
        clearScreen();
        printf("========================================\n");
        printf("                REPORTS                \n");
        printf("========================================\n\n");
        printf("1. Total Salary Expense\n");
        printf("2. Total Stock Value\n");
        printf("3. Employees Sorted by Salary\n");
        printf("4. Back to Main Menu\n");
        printf("Choice: ");

        choice = getInt();

        if (choice == 1) {
            showTotalSalary();
        } else if (choice == 2) {
            showTotalStock();
        } else if (choice == 3) {
            sortEmployees();
        } else if (choice == 4) {
            return;
        } else {
            printf("Invalid choice!\n");
            waitEnter();
        }
    }
}

void showTotalSalary() {
    float total = 0;

    for (int i = 0; i < employeeCount; i++) {
        total += employees[i].salary;
    }

    printf("\n========================================\n");
    printf("         TOTAL SALARY EXPENSE          \n");
    printf("========================================\n");
    printf("Total Salary Expense: $%.2f\n", total);
    waitEnter();
}

void showTotalStock() {
    float total = 0;

    for (int i = 0; i < productCount; i++) {
        total += products[i].price * products[i].quantity;
    }

    printf("\n========================================\n");
    printf("          TOTAL STOCK VALUE           \n");
    printf("========================================\n");
    printf("Total Stock Value: $%.2f\n", total);
    waitEnter();
}

void sortEmployees() {
    if (employeeCount == 0) {
        printf("No employees to sort!\n");
        waitEnter();
        return;
    }

    struct Employee temp[100];
    memcpy(temp, employees, sizeof(struct Employee) * employeeCount);

    for (int i = 0; i < employeeCount - 1; i++) {
        for (int j = 0; j < employeeCount - i - 1; j++) {
            if (temp[j].salary < temp[j + 1].salary) {
                struct Employee swap = temp[j];
                temp[j] = temp[j + 1];
                temp[j + 1] = swap;
            }
        }
    }

    printf("\n========================================\n");
    printf("     EMPLOYEES BY SALARY (HIGHEST)     \n");
    printf("========================================\n");
    printf("ID\tName\t\t\tSalary\n");
    printf("----------------------------------------\n");

    for (int i = 0; i < employeeCount; i++) {
        printf("%d\t%-20s\t%.2f\n", temp[i].id, temp[i].name, temp[i].salary);
    }

    waitEnter();
}

int main() {
    loadData();

    if (login()) {
        printf("Login successful!\n");
        waitEnter();
        mainMenu();
    } else {
        printf("Login failed!\n");
    }

    return 0;
}