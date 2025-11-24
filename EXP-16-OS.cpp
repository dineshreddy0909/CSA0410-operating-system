#include <stdio.h>
#include <stdlib.h>

struct Employee {
    int id;
    char name[20];
    float salary;
};

int main() {
    FILE *fp;
    struct Employee emp;
    int n, pos;

    fp = fopen("employee.dat", "wb+");
    if (!fp) {
        printf("Error opening file!\n");
        return 1;
    }

    printf("Enter number of employees: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("\nEnter Employee %d details:\n", i + 1);
        printf("ID: ");
        scanf("%d", &emp.id);
        printf("Name: ");
        scanf("%s", emp.name);
        printf("Salary: ");
        scanf("%f", &emp.salary);
        fwrite(&emp, sizeof(emp), 1, fp);
    }

    printf("\nEnter record number to update (starting from 0): ");
    scanf("%d", &pos);

    // Move file pointer to the specific record position
    fseek(fp, pos * sizeof(emp), SEEK_SET);

    printf("\nEnter new details for record %d:\n", pos);
    printf("ID: ");
    scanf("%d", &emp.id);
    printf("Name: ");
    scanf("%s", emp.name);
    printf("Salary: ");
    scanf("%f", &emp.salary);

    // Update record
    fwrite(&emp, sizeof(emp), 1, fp);

    // Rewind file pointer to beginning to read updated records
    rewind(fp);

    printf("\nUpdated Employee Records:\n");
    printf("---------------------------\n");

    while (fread(&emp, sizeof(emp), 1, fp))
        printf("ID: %d\tName: %s\tSalary: %.2f\n", emp.id, emp.name, emp.salary);

    fclose(fp);
    return 0;
}

