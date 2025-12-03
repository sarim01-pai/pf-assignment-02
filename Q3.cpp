#include <stdio.h>
#include <string.h>

struct Employee {
    int id;
    char name[50];
    char designation[50];
    float salary;
};

void displayEmployees(struct Employee emp[], int n) {
    printf("\n============================================================\n");
    printf(" ID\t\tName\t\tDesignation\t\tSalary\n");
    printf("============================================================\n");

    for (int i = 0; i < n; i++) {
        printf(" %d\t\t%s\t\t%s\t\t%.2f\n",
               emp[i].id, emp[i].name, emp[i].designation, emp[i].salary);
    }

    printf("============================================================\n\n");
}

void findHighestSalary(struct Employee emp[], int n) {
    int maxIndex = 0;

    for (int i = 1; i < n; i++) {
        if (emp[i].salary > emp[maxIndex].salary) {
            maxIndex = i;
        }
    }

    printf("\nEmployee with Highest Salary:\n");
    printf("---------------------------------------------\n");
    printf("ID: %d\n", emp[maxIndex].id);
    printf("Name: %s\n", emp[maxIndex].name);
    printf("Designation: %s\n", emp[maxIndex].designation);
    printf("Salary: %.2f\n", emp[maxIndex].salary);
    printf("---------------------------------------------\n");
}

void searchEmployee(struct Employee emp[], int n) {
    int choice;

    printf("\nSearch Employee:\n");
    printf("1. Search by ID\n");
    printf("2. Search by Name\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    if (choice == 1) {
        int id, found = 0;
        printf("Enter Employee ID: ");
        scanf("%d", &id);

        for (int i = 0; i < n; i++) {
            if (emp[i].id == id) {
                printf("\nEmployee Found:\n");
                printf("ID: %d\n", emp[i].id);
                printf("Name: %s\n", emp[i].name);
                printf("Designation: %s\n", emp[i].designation);
                printf("Salary: %.2f\n", emp[i].salary);
                found = 1;
                break;
            }
        }

        if (!found)
            printf("No employee found with ID %d\n", id);

    } else if (choice == 2) {
        char name[50];
        int found = 0;

        printf("Enter Employee Name (case-sensitive): ");
        scanf("%s", name);

        for (int i = 0; i < n; i++) {
            if (strcmp(emp[i].name, name) == 0) {
                printf("\nEmployee Found:\n");
                printf("ID: %d\n", emp[i].id);
                printf("Name: %s\n", emp[i].name);
                printf("Designation: %s\n", emp[i].designation);
                printf("Salary: %.2f\n", emp[i].salary);
                found = 1;
                break;
            }
        }

        if (!found)
            printf("No employee found with name %s\n", name);

    } else {
        printf("Invalid choice!\n");
    }
}

void giveBonus(struct Employee emp[], int n, float threshold) {
    for (int i = 0; i < n; i++) {
        if (emp[i].salary < threshold) {
            emp[i].salary = emp[i].salary * 1.10;  // 10% increase
        }
    }
}

int main() {
    int n;

    printf("Enter number of employees: ");
    scanf("%d", &n);

    struct Employee emp[n];

    for (int i = 0; i < n; i++) {
        printf("\nEnter details for Employee %d\n", i + 1);
        printf("ID: ");
        scanf("%d", &emp[i].id);
        printf("Name: ");
        scanf("%s", emp[i].name);
        printf("Designation: ");
        scanf("%s", emp[i].designation);
        printf("Salary: ");
        scanf("%f", &emp[i].salary);
    }

    displayEmployees(emp, n);

    findHighestSalary(emp, n);

    searchEmployee(emp, n);

    printf("\nApplying 10%% bonus to employees with salary below 50,000...\n");
    giveBonus(emp, n, 50000);

    printf("\nUpdated records after bonus:\n");
    displayEmployees(emp, n);

    return 0;
}

