#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char name[50];
    char department[30];
    float marks;
} Student;
void addStudent();
void viewStudents();
void searchStudent();
void updateStudent();
void deleteStudent();
void sortStudents();
void generateReport();
int main() {
    int choice;
    while (1) {
        printf("\n--- Student Information System ---\n");
        printf("1. Add Student\n");
        printf("2. View Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Sort Students\n");
        printf("7. Generate Report\n");
        printf("8. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
switch (choice) {
            case 1: addStudent(); break;
            case 2: viewStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: sortStudents(); break;
            case 7: generateReport(); break;
            case 8: exit(0);
            default: printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}
// Function to add a student
void addStudent() {
    FILE *file = fopen("students.dat", "ab");
    if (file == NULL) {
        printf("Error opening file!\n");
        return;
    }
Student student;
    printf("Enter Student ID: ");
    scanf("%d", &student.id);
    printf("Enter Name: ");
    scanf(" %[^\n]s", student.name);
    printf("Enter Department: ");
    scanf(" %[^\n]s", student.department);
    printf("Enter Marks: ");
    scanf("%f", &student.marks);

    fwrite(&student, sizeof(Student), 1, file);
    fclose(file);
    printf("Student added successfully!\n");
}
// Function to view all students
void viewStudents() {
    FILE *file = fopen("students.dat", "rb");
    if (file == NULL) {
        printf("No records found.\n");
        return;
    }

    Student student;
    printf("\n--- Student Records ---\n");
    while (fread(&student, sizeof(Student), 1, file)) {
        printf("ID: %d | Name: %s | Department: %s | Marks: %.2f\n", 
               student.id, student.name, student.department, student.marks);
    }
    fclose(file);
}
// Function to search for a student
void searchStudent() {
    FILE *file = fopen("students.dat", "rb");
    if (file == NULL) {
        printf("No records found.\n");
        return;
    }

    int id, found = 0;
    printf("Enter Student ID to search: ");
    scanf("%d", &id);

    Student student;
    while (fread(&student, sizeof(Student), 1, file)) {
        if (student.id == id) {
            printf("ID: %d | Name: %s | Department: %s | Marks: %.2f\n", 
                   student.id, student.name, student.department, student.marks);
            found = 1;
            break;
        }
    }
  fclose(file);

    if (!found) printf("Student not found!\n");
}

// Function to update a student's details
void updateStudent() {
    FILE *file = fopen("students.dat", "rb+");
    if (file == NULL) {
        printf("No records found.\n");
        return;
    }

    int id, found = 0;
    printf("Enter Student ID to update: ");
    scanf("%d", &id);
Student student;
    while (fread(&student, sizeof(Student), 1, file)) {
        if (student.id == id) {
            printf("Enter New Name: ");
            scanf(" %[^\n]s", student.name);
            printf("Enter New Department: ");
            scanf(" %[^\n]s", student.department);
            printf("Enter New Marks: ");
            scanf("%f", &student.marks);

            fseek(file, -sizeof(Student), SEEK_CUR);
            fwrite(&student, sizeof(Student), 1, file);
            printf("Student updated successfully!\n");
            found = 1;
            break;
        }
    }
  fclose(file);

    if (!found) printf("Student not found!\n");
}

// Function to delete a student
void deleteStudent() {
    FILE *file = fopen("students.dat", "rb");
    if (file == NULL) {
        printf("No records found.\n");
        return;
    }

    int id, found = 0;
    printf("Enter Student ID to delete: ");
    scanf("%d", &id);
    FILE *tempFile = fopen("temp.dat", "wb");
    Student student;
    while (fread(&student, sizeof(Student), 1, file)) {
        if (student.id != id) {
            fwrite(&student, sizeof(Student), 1, tempFile);
        } else {
            found = 1;
        }
    }
    fclose(file);
    fclose(tempFile);

    remove("students.dat");
    rename("temp.dat", "students.dat");

    if (found) printf("Student deleted successfully!\n");
    else printf("Student not found!\n");
}
// Function to sort students by marks
void sortStudents() {
    FILE *file = fopen("students.dat", "rb");
    if (file == NULL) {
        printf("No records found.\n");
        return;
    }

    Student students[100];
    int count = 0;

    while (fread(&students[count], sizeof(Student), 1, file)) {
        count++;
    }
    fclose(file);

    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (students[j].marks < students[j + 1].marks) {
                Student temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
 }

    printf("\n--- Sorted Students by Marks (Descending) ---\n");
    for (int i = 0; i < count; i++) {
        printf("ID: %d | Name: %s | Department: %s | Marks: %.2f\n", 
               students[i].id, students[i].name, students[i].department, students[i].marks);
    }
}
// Function to generate a report
void generateReport() {
    FILE *file = fopen("students.dat", "rb");
    if (file == NULL) {
        printf("No records found.\n");
        return;
    }
     float totalMarks = 0;
    int count = 0;
    Student student;

    while (fread(&student, sizeof(Student), 1, file)) {
        totalMarks += student.marks;
        count++;
    }
    fclose(file);

    printf("\n--- Report ---\n");
    printf("Total Students: %d\n", count);
    printf("Average Marks: %.2f\n", (count > 0 ? totalMarks / count : 0));
}






