#include <stdio.h>
#include <string.h>

// Defining max student capacity constant
#define MAX_STUDENTS 100

typedef struct {
  float subject[3];
} Marks;

typedef struct {
  char name[50];
  int admissionNo;
  int age;
  Marks marks; // nested struct
  float average;
  char grade;
} Student;

// Create array for storing student records && student counter variable
Student students[MAX_STUDENTS];
int studentCount = 0;

void addStudent();
void displayStudents();
void searchStudent();
void updateStudent();
char calculateGrade(float avg);
void bestStudent();
void printStudent(Student *s);
void deleteStudent();
void sortStudents();
void saveToFile();
void loadFromFile();

int main() {
  loadFromFile();
  int choice;

  do {
    printf("\n===== STUDENT MANAGEMENT SYSTEM =====\n");
    printf("1. Add Student\n");
    printf("2. Display Students\n");
    printf("3. Search Student\n");
    printf("4. Update Student\n");
    printf("5. Best Performing Student\n");
    printf("6. Delete Student\n");
    printf("7. Sort Students by Average\n");
    printf("8. Exit\n");

    printf("Enter choice: ");
    if (scanf("%d", &choice) != 1) {
      printf("Invalid input. Please enter a number.\n");
      while (getchar() != '\n')
        ; // flush buffer
      choice = 0;
      continue; // skip switch and reprint the menu
    }

    switch (choice) {
    case 1:
      addStudent();
      break;

    case 2:
      displayStudents();
      break;

    case 3:
      searchStudent();
      break;

    case 4:
      updateStudent();
      break;

    case 5:
      bestStudent();
      break;

    case 6:
      deleteStudent();
      break;

    case 7:
      sortStudents();
      break;

    case 8:
      saveToFile();
      printf("Exiting program...\n");
      break;

    default:
      printf("Invalid choice!\n");
    }

  } while (choice != 8);

  return 0;
}

// Grade calculation logic
char calculateGrade(float avg) {
  if (avg >= 70) {
    return 'A';
  } else if (avg >= 60) {
    return 'B';
  } else if (avg >= 50) {
    return 'C';
  } else if (avg >= 40) {
    return 'D';
  } else {
    return 'E';
  }
}

void printStudent(Student *s) {
  printf("\n-------------------------\n");
  printf("Name:             %s\n", s->name);
  printf("Admission Number: %d\n", s->admissionNo);
  printf("Age:              %d\n", s->age);
  printf("Marks:            ");
  for (int j = 0; j < 3; j++) {
    printf("%.2f ", s->marks.subject[j]);
  }
  printf("\nAverage:          %.2f\n", s->average);
  printf("Grade:            %c\n", s->grade);
  printf("-------------------------\n");
}

// Adding students
void addStudent() {
  if (studentCount >= MAX_STUDENTS) {
    printf("Student capacity reached!\n");
    return;
  }

  Student *s = &students[studentCount];

  printf("\nEnter student name: ");
  scanf(" %[^\n]", s->name);

  printf("Enter admission number: ");
  scanf("%d", &s->admissionNo);

  // Duplicate Checking
  for (int i = 0; i < studentCount; i++) {
    if (students[i].admissionNo == s->admissionNo) {
      printf("Admission number already exists!\n");
      return;
    }
  }

  // age validation
  do {
    printf("Enter age: ");
    scanf("%d", &s->age);
    if (s->age < 10 || s->age > 100)
      printf("Invalid age. Enter between 10 and 100.\n");
  } while (s->age < 10 || s->age > 100);

  float total = 0;

  for (int i = 0; i < 3; i++) {
    float mark;
    printf("Enter marks for subject %d: ", i + 1);

    // Number input validation
    if (scanf("%f", &mark) != 1) {
      printf("Invalid input. Please enter a number.\n");
      while (getchar() != '\n')
        ;  // flush buffer
      i--; // retry same subject
      continue;
    }

    // Checking if the marks are valid
    if (mark < 0 || mark > 100) {
      printf("Invalid marks. Enter between 0 and 100.\n");
      i--; // retry same subject
      continue;
    }

    s->marks.subject[i] = mark; // Only write if the mark is valid
    total += mark;
  }

  s->average = total / 3;
  s->grade = calculateGrade(s->average);

  studentCount++;

  printf("\nStudent added successfully!\n");
}

// Displaying students
void displayStudents() {
  if (studentCount == 0) {
    printf("\nNo students available.\n");
    return;
  }

  printf("\n===== STUDENT RECORDS =====\n");

  for (int i = 0; i < studentCount; i++) {
    printf("\nStudent %d", i + 1);
    printStudent(&students[i]);
  }
}

// Searching for students
void searchStudent() {
  if (studentCount == 0) {
    printf("\nNo students available.\n");
    return;
  }

  int choice;
  int found = 0;

  printf("\nSearch by:\n");
  printf("1. Admission Number\n");
  printf("2. Name\n");
  printf("Enter Choice: ");
  scanf("%d", &choice);

  if (choice == 1) {
    int admissionNo;
    printf("\nEnter admission number: ");
    scanf("%d", &admissionNo);

    for (int i = 0; i < studentCount; i++) {
      if (students[i].admissionNo == admissionNo) {
        printStudent(&students[i]);
        found = 1;
        break;
      }
    }
  } else if (choice == 2) {
    char name[50];
    printf("\nEnter student name: ");
    scanf(" %[^\n]", name);

    for (int i = 0; i < studentCount; i++) {
      if (strstr(students[i].name, name) != NULL) {
        printStudent(&students[i]);
        found = 1; // no break as it may match multiple students
      }
    }

  } else {
    printf("Invalid choice.\n");
    return;
  }

  if (!found) {
    printf("\nStudent not found.\n");
  }
}

// Updating students
void updateStudent() {
  if (studentCount == 0) {
    printf("\nNo students available.\n");
    return;
  }

  int admissionNo;
  int found = 0;

  printf("\nEnter admission number to update: ");
  scanf("%d", &admissionNo);

  for (int i = 0; i < studentCount; i++) {
    if (students[i].admissionNo == admissionNo) {
      float total = 0;

      printf("\nUpdating marks for %s\n", students[i].name);

      for (int j = 0; j < 3; j++) {
        float mark;
        printf("Enter new marks for subject %d: ", j + 1);

        // Number input validation
        if (scanf("%f", &mark) != 1) {
          printf("Invalid input. Please enter a number.\n");
          while (getchar() != '\n')
            ;  // flush buffer
          j--; // retry same subject
          continue;
        }

        if (mark < 0 || mark > 100) {
          printf("Invalid marks. Enter between 0 and 100.\n");
          j--;
          continue;
        }

        students[i].marks.subject[j] = mark;
        total += mark;
      }

      students[i].average = total / 3;
      students[i].grade = calculateGrade(students[i].average);

      printf("\nStudent record updated successfully!\n");
      found = 1;
      break;
    }
  }

  if (!found) {
    printf("\nStudent not found.\n");
  }
}

// Finding the best student
void bestStudent() {
  if (studentCount == 0) {
    printf("\nNo students available.\n");
    return;
  }

  int bestIndex = 0;

  for (int i = 1; i < studentCount; i++) {
    if (students[i].average > students[bestIndex].average) {
      bestIndex = i;
    }
  }

  printf("\n===== BEST PERFORMING STUDENT =====\n");
  printStudent(&students[bestIndex]);
}

// Deleting a student
void deleteStudent() {
  if (studentCount == 0) {
    printf("\nNo students available.\n");
    return;
  }

  int admissionNo;
  int found = 0;

  printf("\nEnter admission number to delete: ");
  scanf("%d", &admissionNo);

  for (int i = 0; i < studentCount; i++) {
    if (students[i].admissionNo == admissionNo) {

      char confirm;
      printf("Are you sure you want to delete %s? (y,n): ", students[i].name);
      scanf(" %c", &confirm);

      if (confirm != 'y' && confirm != 'Y') {
        printf("Deletion cancelled.\n");
        return;
      }

      // Shifting happens after confirmation
      for (int j = i; j < studentCount - 1; j++) {
        students[j] = students[j + 1];
      }

      studentCount--;

      printf("\nStudent deleted successfully!\n");

      found = 1;
      break;
    }
  }

  if (!found) {
    printf("\nStudent not found.\n");
  }
}

// Sorting Students
void sortStudents() {
  if (studentCount == 0) {
    printf("\nNo students available.\n");
    return;
  }

  int order;
  printf("\nSort by:\n");
  printf("1. Highest average first\n");
  printf("2. Lowest average first\n");
  printf("Enter choice: ");
  scanf("%d", &order);

  if (order != 1 && order != 2) {
    printf("Invalid choice.\n");
    return;
  }

  Student temp;

  for (int i = 0; i < studentCount - 1; i++) {
    for (int j = i + 1; j < studentCount; j++) {

      // Flip the comparison based on order
      int shouldSwap = (order == 1) ? students[j].average > students[i].average
                                    : students[j].average < students[i].average;

      if (shouldSwap) {
        temp = students[i];
        students[i] = students[j];
        students[j] = temp;
      }
    }
  }

  printf("\nStudents sorted successfully!\n");
  displayStudents();
}

// Saving to file
void saveToFile() {
  FILE *file = fopen("students.txt", "w");

  if (file == NULL) {
    printf("Error opening file.\n");
    return;
  }

  for (int i = 0; i < studentCount; i++) {
    fprintf(file,
            "%s|%d|%d|%.2f|%.2f|%.2f|%.2f|%c\n", // delimiter to separate fields
            students[i].name, students[i].admissionNo, students[i].age,
            students[i].marks.subject[0], students[i].marks.subject[1],
            students[i].marks.subject[2], students[i].average,
            students[i].grade);
  }

  fclose(file);

  printf("\nRecords saved to file successfully!\n");
}

// Loading from File
void loadFromFile() {
  FILE *file = fopen("students.txt", "r");

  if (file == NULL) {
    return;
  }

  studentCount = 0; // reset before loading

  while (
      studentCount < MAX_STUDENTS &&
      fscanf(file, "%[^|]|%d|%d|%f|%f|%f|%f|%c\n", students[studentCount].name,
             &students[studentCount].admissionNo, &students[studentCount].age,
             &students[studentCount].marks.subject[0],
             &students[studentCount].marks.subject[1],
             &students[studentCount].marks.subject[2],
             &students[studentCount].average,
             &students[studentCount].grade) == 8) {
    studentCount++;
  }

  fclose(file);
}
