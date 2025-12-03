#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>
#include <errno.h>

#define FILENAME "members.dat"
#define MAX_NAME_LEN 100
#define MAX_DATE_LEN 11
#define INITIAL_CAPACITY 10
#define GROWTH_FACTOR 2

typedef struct {
    int id;
    char fullName[MAX_NAME_LEN];
    char batch[20];
    char membershipType[15];
    char registrationDate[MAX_DATE_LEN];
    char dateOfBirth[MAX_DATE_LEN];
    char interest[15];
} Student;

typedef struct {
    Student *records;
    size_t count;
    size_t capacity;
} Database;

void checkAllocation(void* ptr, const char* errorMessage);
void initDatabase(Database *db);
void freeDatabase(Database *db);
void expandDatabase(Database *db);
int findStudentIndex(const Database *db, int id);
bool isIdUnique(const Database *db, int id);
void displayStudent(const Student *s);
void getCurrentDate(char *dateStr);

int loadDatabase(Database *db, const char *filename);
int saveDatabase(const Database *db, const char *filename);
int addStudent(Database *db, const Student *s);
int updateStudent(Database *db, int studentID);
int deleteStudent(Database *db, int studentID);

void displayAllRecords(const Database *db);
void generateReport(const Database *db);
void runStressTest(Database *db);
void showMenu(Database *db);

void checkAllocation(void* ptr, const char* errorMessage) {
    if (ptr == NULL) {
        fprintf(stderr, "FATAL MEMORY ERROR: %s\n", errorMessage);
        perror("System error details");
        exit(EXIT_FAILURE);
    }
}

void initDatabase(Database *db) {
    db->count = 0;
    db->capacity = INITIAL_CAPACITY;
    db->records = (Student*)malloc(db->capacity * sizeof(Student));
    checkAllocation(db->records, "Initial database records allocation failed");
}

void freeDatabase(Database *db) {
    if (db->records != NULL) {
        free(db->records);
        db->records = NULL;
    }
    db->count = 0;
    db->capacity = 0;
}

void expandDatabase(Database *db) {
    size_t new_capacity = db->capacity * GROWTH_FACTOR;
    
    printf("NOTICE: Expanding database capacity from %zu to %zu using realloc.\n", db->capacity, new_capacity);

    Student* new_records = (Student*)realloc(db->records, new_capacity * sizeof(Student));
    checkAllocation(new_records, "Database expansion failed (realloc)");

    db->records = new_records;
    db->capacity = new_capacity;
}

int findStudentIndex(const Database *db, int id) {
    for (size_t i = 0; i < db->count; i++) {
        if (db->records[i].id == id) {
            return (int)i;
        }
    }
    return -1;
}

bool isIdUnique(const Database *db, int id) {
    return findStudentIndex(db, id) == -1;
}

void displayStudent(const Student *s) {
    printf("| %-10d | %-30s | %-10s | %-15s | %-10s | %-10s |\n",
        s->id, s->fullName, s->batch, s->membershipType, s->registrationDate, s->interest);
}

void getCurrentDate(char *dateStr) {
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    sprintf(dateStr, "%04d-%02d-%02d", tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday);
}

int loadDatabase(Database *db, const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        if (errno == ENOENT) {
            printf("NOTICE: Database file '%s' not found. Starting with an empty database.\n", filename);
            return 0;
        }
        perror("Error opening file for reading");
        return -1;
    }

    freeDatabase(db);
    initDatabase(db);

    Student temp;
    size_t records_read = 0;
    while (fread(&temp, sizeof(Student), 1, fp) == 1) {
        if (db->count >= db->capacity) {
            expandDatabase(db);
        }
        db->records[db->count] = temp;
        db->count++;
        records_read++;
    }

    if (ferror(fp)) {
        perror("Error reading from file");
        fclose(fp);
        return -1;
    }

    fclose(fp);
    printf("Successfully loaded %zu records from '%s'.\n", records_read, filename);
    return 0;
}

int saveDatabase(const Database *db, const char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        perror("Error opening file for writing");
        return -1;
    }

    if (fwrite(db->records, sizeof(Student), db->count, fp) != db->count) {
        perror("Error writing all records to file");
        fclose(fp);
        return -1;
    }

    fclose(fp);
    printf("Successfully saved %zu records to '%s'.\n", db->count, filename);
    return 0;
}

int addStudent(Database *db, const Student *s) {
    if (!isIdUnique(db, s->id)) {
        fprintf(stderr, "Error: Student ID %d is already registered.\n", s->id);
        return -1;
    }

    if (db->count >= db->capacity) {
        expandDatabase(db);
    }

    db->records[db->count] = *s;
    db->count++;

    printf("Registration successful for ID %d.\n", s->id);
    return 0;
}

int updateStudent(Database *db, int studentID) {
    int index = findStudentIndex(db, studentID);
    if (index == -1) {
        fprintf(stderr, "Error: Student ID %d not found.\n", studentID);
        return -1;
    }

    Student *s = &db->records[index];
    int choice;
    char buffer[MAX_NAME_LEN];

    printf("\nUpdating Student ID: %d (%s)\n", s->id, s->fullName);
    printf("1. Update Batch (Current: %s)\n", s->batch);
    printf("2. Update Membership Type (Current: %s)\n", s->membershipType);
    printf("3. Update Interest (Current: %s)\n", s->interest);
    printf("Enter choice (1-3): ");

    if (scanf("%d", &choice) != 1) {
        while (getchar() != '\n');
        fprintf(stderr, "Invalid input.\n");
        return -1;
    }
    while (getchar() != '\n'); 

    switch (choice) {
        case 1:
            printf("Enter new Batch (CS, SE, Cyber Security, AI): ");
            if (fgets(buffer, sizeof(buffer), stdin) == NULL) return -1;
            buffer[strcspn(buffer, "\n")] = 0;
            if (strlen(buffer) >= sizeof(s->batch)) {
                fprintf(stderr, "Error: Input too long.\n");
                return -1;
            }
            strcpy(s->batch, buffer);
            printf("Batch updated to: %s\n", s->batch);
            break;
        case 2:
            printf("Enter new Membership Type (IEEE or ACM): ");
            if (fgets(buffer, sizeof(buffer), stdin) == NULL) return -1;
            buffer[strcspn(buffer, "\n")] = 0;
            if (strlen(buffer) >= sizeof(s->membershipType)) {
                fprintf(stderr, "Error: Input too long.\n");
                return -1;
            }
            strcpy(s->membershipType, buffer);
            printf("Membership Type updated to: %s\n", s->membershipType);
            break;
        case 3:
            printf("Enter new Interest (IEEE, ACM, or Both): ");
            if (fgets(buffer, sizeof(buffer), stdin) == NULL) return -1;
            buffer[strcspn(buffer, "\n")] = 0;
            if (strlen(buffer) >= sizeof(s->interest)) {
                fprintf(stderr, "Error: Input too long.\n");
                return -1;
            }
            strcpy(s->interest, buffer);
            printf("Interest updated to: %s\n", s->interest);
            break;
        default:
            fprintf(stderr, "Invalid update option.\n");
            return -1;
    }
    return 0;
}

int deleteStudent(Database *db, int studentID) {
    int index = findStudentIndex(db, studentID);
    if (index == -1) {
        fprintf(stderr, "Error: Student ID %d not found.\n", studentID);
        return -1;
    }

    printf("Deleting record for Student ID: %d (%s)\n", studentID, db->records[index].fullName);

    for (size_t i = index; i < db->count - 1; i++) {
        db->records[i] = db->records[i + 1];
    }

    db->count--;

    printf("Student ID %d successfully deleted.\n", studentID);
    return 0;
}

void displayAllRecords(const Database *db) {
    if (db->count == 0) {
        printf("\nNo records found in the database.\n");
        return;
    }

    printf("\n--- ALL REGISTERED STUDENTS (%zu Records) ---\n", db->count);
    printf("+------------+--------------------------------+------------+-----------------+------------+------------+\n");
    printf("| %-10s | %-30s | %-10s | %-15s | %-10s | %-10s |\n", 
        "ID", "Name", "Batch", "Membership", "Reg. Date", "Interest");
    printf("+------------+--------------------------------+------------+-----------------+------------+------------+\n");
    for (size_t i = 0; i < db->count; i++) {
        displayStudent(&db->records[i]);
    }
    printf("+------------+--------------------------------+------------+-----------------+------------+------------+\n");
}

void generateReport(const Database *db) {
    char targetBatch[20];
    char targetInterest[15];

    printf("\n--- GENERATE BATCH-WISE REPORT ---\n");
    printf("Enter Batch to report (CS, SE, Cyber Security, AI): ");
    if (fgets(targetBatch, sizeof(targetBatch), stdin) == NULL) return;
    targetBatch[strcspn(targetBatch, "\n")] = 0;

    printf("Enter Interest (IEEE, ACM, or Both): ");
    if (fgets(targetInterest, sizeof(targetInterest), stdin) == NULL) return;
    targetInterest[strcspn(targetInterest, "\n")] = 0;

    int reportCount = 0;
    
    printf("\n--- Report: Batch %s, Interest %s ---\n", targetBatch, targetInterest);
    printf("+------------+--------------------------------+------------+-----------------+------------+------------+\n");
    printf("| %-10s | %-30s | %-10s | %-15s | %-10s | %-10s |\n", 
        "ID", "Name", "Batch", "Membership", "Reg. Date", "Interest");
    printf("+------------+--------------------------------+------------+-----------------+------------+------------+\n");

    for (size_t i = 0; i < db->count; i++) {
        if (strcmp(db->records[i].batch, targetBatch) == 0 &&
            strcmp(db->records[i].interest, targetInterest) == 0) {
            displayStudent(&db->records[i]);
            reportCount++;
        }
    }
    printf("+------------+--------------------------------+------------+-----------------+------------+------------+\n");
    printf("Found %d students matching the criteria.\n", reportCount);
}

void runStressTest(Database *db) {
    printf("\n--- RUNNING STRESS TEST ---\n");
    
    printf("1. Adding 20 test records...\n");
    char tempDate[MAX_DATE_LEN];
    getCurrentDate(tempDate);
    
    const char *batches[] = {"CS", "SE", "Cyber Security", "AI"};
    const char *memberships[] = {"IEEE", "ACM", "Both"};
    const char *names[] = {"Ali Khan", "Sara Jamil", "Omar Siddiqui", "Hina Malik", "Fahad Ahmed"};
    
    for (int i = 0; i < 20; i++) {
        Student s;
        s.id = 1000 + i;
        sprintf(s.fullName, "Test Student %d (%s)", i + 1, names[i % 5]);
        strcpy(s.batch, batches[i % 4]);
        strcpy(s.membershipType, memberships[i % 3]);
        strcpy(s.registrationDate, tempDate);
        strcpy(s.dateOfBirth, "2000-01-01");
        strcpy(s.interest, memberships[(i + 1) % 3]);
        addStudent(db, &s);
    }
    printf("Current records: %zu\n", db->count);

    printf("\n2. Updating 5 records (IDs 1005, 1010, 1015, 1001, 1009)...\n");
    int updateIDs[] = {1005, 1010, 1015, 1001, 1009};
    size_t num_update_ids = sizeof(updateIDs) / sizeof(updateIDs[0]);
    for (size_t i = 0; i < num_update_ids; i++) {
        int id = updateIDs[i];
        int index = findStudentIndex(db, id);
        if (index != -1) {
            strcpy(db->records[index].batch, "SE");
            strcpy(db->records[index].membershipType, "IEEE");
            printf("Updated ID %d to Batch SE, Membership IEEE.\n", id);
        }
    }

    printf("\n3. Deleting 5 random records (IDs 1000, 1004, 1019, 1012, 1007)...\n");
    int deleteIDs[] = {1000, 1004, 1019, 1012, 1007};
    size_t num_delete_ids = sizeof(deleteIDs) / sizeof(deleteIDs[0]);
    for (size_t i = 0; i < num_delete_ids; i++) {
        deleteStudent(db, deleteIDs[i]);
    }

    printf("\nStress test complete. Final record count: %zu\n", db->count);
    saveDatabase(db, FILENAME);
}


void registerNewStudent(Database *db) {
    Student s;
    int id;
    char buffer[MAX_NAME_LEN];

    printf("\n--- REGISTER NEW STUDENT ---\n");
    
    do {
        printf("Enter Student ID (Integer): ");
        if (scanf("%d", &id) != 1) {
            while (getchar() != '\n');
            fprintf(stderr, "Invalid input. Please enter a number.\n");
            return;
        }
        while (getchar() != '\n'); 
        s.id = id;
    } while (!isIdUnique(db, s.id) && (fprintf(stderr, "Error: ID %d is already taken. Try again.\n", s.id) || 1));

    printf("Enter Full Name: ");
    if (fgets(buffer, sizeof(buffer), stdin) == NULL) return;
    buffer[strcspn(buffer, "\n")] = 0;
    strcpy(s.fullName, buffer);

    printf("Enter Batch (CS, SE, Cyber Security, AI): ");
    if (fgets(buffer, sizeof(buffer), stdin) == NULL) return;
    buffer[strcspn(buffer, "\n")] = 0;
    strcpy(s.batch, buffer);
    
    printf("Enter Membership Type (IEEE or ACM): ");
    if (fgets(buffer, sizeof(buffer), stdin) == NULL) return;
    buffer[strcspn(buffer, "\n")] = 0;
    strcpy(s.membershipType, buffer);

    printf("Enter Interest (IEEE, ACM, or Both): ");
    if (fgets(buffer, sizeof(buffer), stdin) == NULL) return;
    buffer[strcspn(buffer, "\n")] = 0;
    strcpy(s.interest, buffer);
    
    printf("Enter Date of Birth (YYYY-MM-DD): ");
    if (fgets(buffer, sizeof(buffer), stdin) == NULL) return;
    buffer[strcspn(buffer, "\n")] = 0;
    strcpy(s.dateOfBirth, buffer);
    
    getCurrentDate(s.registrationDate);

    addStudent(db, &s);
}

void showMenu(Database *db) {
    int choice;
    int id;

    do {
        printf("\n====== IEEE/ACM Registration Manager ======\n");
        printf("1. Register New Student\n");
        printf("2. Update Student Record\n");
        printf("3. Delete Student Registration\n");
        printf("4. View All Registrations\n");
        printf("5. Generate Batch-wise Report\n");
        printf("6. Run Stress Test (Adds/Updates/Deletes multiple records)\n");
        printf("7. Exit Program (Save Database)\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            choice = 0;
            while (getchar() != '\n');
        } else {
            while (getchar() != '\n');
        }

        switch (choice) {
            case 1:
                registerNewStudent(db);
                break;
            case 2:
                printf("Enter Student ID to update: ");
                if (scanf("%d", &id) == 1) {
                    while (getchar() != '\n');
                    updateStudent(db, id);
                } else {
                    while (getchar() != '\n');
                    fprintf(stderr, "Invalid ID input.\n");
                }
                break;
            case 3:
                printf("Enter Student ID to delete: ");
                if (scanf("%d", &id) == 1) {
                    while (getchar() != '\n');
                    deleteStudent(db, id);
                } else {
                    while (getchar() != '\n');
                    fprintf(stderr, "Invalid ID input.\n");
                }
                break;
            case 4:
                displayAllRecords(db);
                break;
            case 5:
                generateReport(db);
                break;
            case 6:
                runStressTest(db);
                break;
            case 7:
                printf("Exiting program...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 7);
}

int main() {
    Database db;
    initDatabase(&db);

    if (loadDatabase(&db, FILENAME) == -1) {
        fprintf(stderr, "Failed to load database. Starting with empty records.\n");
    }

    showMenu(&db);

    if (saveDatabase(&db, FILENAME) == -1) {
        fprintf(stderr, "WARNING: Data saving failed on exit.\n");
    }

    freeDatabase(&db);
    printf("Program finished successfully.\n");

    return 0;
}
