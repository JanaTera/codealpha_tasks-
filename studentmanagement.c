
#include <stdio.h>
#include <stdlib.h>

struct Student
{
    int id;
    char name[50];
    float gpa;
};

// Function to add a student
void addStudent()
{
    struct Student s;

    FILE *fp = fopen("students.dat", "ab");

    if (fp == NULL)
    {
        printf("Error opening file!\n");
        return;
    }

    printf("Enter Student ID: ");
    scanf("%d", &s.id);

    printf("Enter Student Name: ");
    scanf(" %49[^\n]", s.name);

    printf("Enter Student GPA: ");
    scanf("%f", &s.gpa);

    fwrite(&s, sizeof(struct Student), 1, fp);

    fclose(fp);

    printf("\nStudent added successfully!\n");
}

// Function to display all students
void displayStudents()
{
    struct Student s;

    FILE *fp = fopen("students.dat", "rb");

    if (fp == NULL)
    {
        printf("\nNo student records found!\n");
        return;
    }

    printf("\n===== STUDENT RECORDS =====\n");

    int count = 0;

    while (fread(&s, sizeof(struct Student), 1, fp) == 1)
    {
        printf("\nStudent ID: %d\n", s.id);
        printf("Student Name: %s\n", s.name);
        printf("Student GPA: %.2f\n", s.gpa);
        count++;
    }

    if (count == 0)
        printf("No records available.\n");

    fclose(fp);
}

// Function to search for a student
void searchStudent()
{
    struct Student s;
    int id, found = 0;

    FILE *fp = fopen("students.dat", "rb");

    if (fp == NULL)
    {
        printf("\nNo student records found!\n");
        return;
    }

    printf("Enter Student ID to search: ");
    scanf("%d", &id);

    while (fread(&s, sizeof(struct Student), 1, fp) == 1)
    {
        if (s.id == id)
        {
            printf("\nStudent Found!\n");
            printf("ID: %d\n", s.id);
            printf("Name: %s\n", s.name);
            printf("GPA: %.2f\n", s.gpa);

            found = 1;
            break;
        }
    }

    if (!found)
        printf("\nStudent not found!\n");

    fclose(fp);
}

// Function to update student information
void updateStudent()
{
    struct Student s;
    int id, found = 0;

    FILE *fp = fopen("students.dat", "rb+");

    if (fp == NULL)
    {
        printf("\nNo student records found!\n");
        return;
    }

    printf("Enter Student ID to update: ");
    scanf("%d", &id);

    while (fread(&s, sizeof(struct Student), 1, fp) == 1)
    {
        if (s.id == id)
        {
            printf("Enter New Name: ");
            scanf(" %49[^\n]", s.name);

            printf("Enter New GPA: ");
            scanf("%f", &s.gpa);

            fseek(fp, -(long)sizeof(struct Student), SEEK_CUR);

            fwrite(&s, sizeof(struct Student), 1, fp);

            found = 1;
            printf("\nStudent updated successfully!\n");
            break;
        }
    }

    if (!found)
        printf("\nStudent not found!\n");

    fclose(fp);
}

// Function to delete a student
void deleteStudent()
{
    struct Student s;
    int id, found = 0;

    FILE *fp = fopen("students.dat", "rb");

    if (fp == NULL)
    {
        printf("\nNo student records found!\n");
        return;
    }

    FILE *temp = fopen("temp.dat", "wb");

    if (temp == NULL)
    {
        printf("Error creating temporary file!\n");
        fclose(fp);
        return;
    }

    printf("Enter Student ID to delete: ");
    scanf("%d", &id);

    while (fread(&s, sizeof(struct Student), 1, fp) == 1)
    {
        if (s.id == id)
        {
            found = 1;
        }
        else
        {
            fwrite(&s, sizeof(struct Student), 1, temp);
        }
    }

    fclose(fp);
    fclose(temp);

    if (found)
    {
        remove("students.dat");
        rename("temp.dat", "students.dat");

        printf("\nStudent deleted successfully!\n");
    }
    else
    {
        remove("temp.dat");
        printf("\nStudent not found!\n");
    }
}

// Main function
int main()
{
    int choice;

    do
    {
        printf("\n================================\n");
        printf("     STUDENT MANAGEMENT SYSTEM\n");
        printf("================================\n");

        printf("1. Add Student\n");
        printf("2. Delete Student\n");
        printf("3. Update Student\n");
        printf("4. Search Student\n");
        printf("5. Display All Students\n");
        printf("6. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                addStudent();
                break;

            case 2:
                deleteStudent();
                break;

            case 3:
                updateStudent();
                break;

            case 4:
                searchStudent();
                break;

            case 5:
                displayStudents();
                break;

            case 6:
                printf("\nThank you for using the system!\n");
                break;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }

    } while (choice != 6);

    return 0;
}
