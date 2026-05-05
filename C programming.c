#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int roll;
    char name[50];
    float sub[3];
    float total;
} Student;

const char *FILE_NAME = "students.dat";

void addRecord() {
    FILE *fp = fopen(FILE_NAME, "ab");
    if (!fp) {
        printf("File error!\n");
        return;
    }

    Student s;
    printf("\nEnter Roll Number: ");
    scanf("%d", &s.roll);
    getchar(); // clear buffer
    printf("Enter Name: ");
    fgets(s.name, sizeof(s.name), stdin);
    s.name[strcspn(s.name, "\n")] = 0; // remove newline

    s.total = 0;
    for (int i = 0; i < 3; i++) {
        printf("Enter marks for subject %d: ", i + 1);
        scanf("%f", &s.sub[i]);
        s.total += s.sub[i];
    }

    fwrite(&s, sizeof(Student), 1, fp);
    fclose(fp);
    printf("Record added successfully.\n");
}

void displayRecords() {
    FILE *fp = fopen(FILE_NAME, "rb");
    if (!fp) {
        printf("No records found.\n");
        return;
    }

    Student s;
    printf("\n%-10s %-20s %-8s %-8s %-8s %-8s\n", 
           "Roll", "Name", "Sub1", "Sub2", "Sub3", "Total");
    printf("----------------------------------------------------------------\n");

    while (fread(&s, sizeof(Student), 1, fp)) {
        printf("%-10d %-20s %-8.2f %-8.2f %-8.2f %-8.2f\n",
               s.roll, s.name, s.sub[0], s.sub[1], s.sub[2], s.total);
    }
    fclose(fp);
}

void rankList() {
    FILE *fp = fopen(FILE_NAME, "rb");
    if (!fp) {
        printf("No records found.\n");
        return;
    }

    fseek(fp, 0, SEEK_END);
    int count = ftell(fp) / sizeof(Student);
    if (count == 0) {
        printf("No records to rank.\n");
        fclose(fp);
        return;
    }

    rewind(fp);
    Student *arr = malloc(count * sizeof(Student));
    fread(arr, sizeof(Student), count, fp);
    fclose(fp);

    // Sort descending by total
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (arr[j].total > arr[i].total) {
                Student temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }

    printf("\n--- Rank List ---\n");
    printf("%-5s %-10s %-20s %-8s\n", "Rank", "Roll", "Name", "Total");
    printf("---------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-5d %-10d %-20s %-8.2f\n", 
               i + 1, arr[i].roll, arr[i].name, arr[i].total);
    }

    free(arr);
}

int main() {
    int choice;
    do {
        printf("\n=== Student Record Menu ===\n");
        printf("1. Add student record\n");
        printf("2. Display all student records\n");
        printf("3. Generate rank list\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addRecord(); break;
            case 2: displayRecords(); break;
            case 3: rankList(); break;
            case 4: printf("Exiting...\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while (choice!= 4);

    return 0;
}
