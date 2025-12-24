#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX 50
#define FILE_NAME "patients.dat"

#ifdef _WIN32
#define strcasecmp _stricmp
#endif

// Structure
struct Patient {
    int id;
    char name[50];
    int age;
    char diagnosis[100];
};

// Read integer safely
int readInt() {
    int x;
    char buffer[100];
    if (!fgets(buffer, sizeof(buffer), stdin))
        return -1;
    if (sscanf(buffer, "%d", &x) != 1)
        return -1;
    return x;
}

// Validate text (alphabets + spaces only)
int isValidText(const char *text) {
    if (text[0] == '\0')
        return 0;

    for (int i = 0; text[i] != '\0'; i++) {
        if (!isalpha(text[i]) && text[i] != ' ')
            return 0;
    }
    return 1;
}

// Load records
int loadRecords(struct Patient p[]) {
    FILE *fp = fopen(FILE_NAME, "rb");
    int count = 0;
    if (fp) {
        count = fread(p, sizeof(struct Patient), MAX, fp);
        fclose(fp);
    }
    return count;
}

// Save records
void saveRecords(struct Patient p[], int n) {
    FILE *fp = fopen(FILE_NAME, "wb");
    if (fp) {
        fwrite(p, sizeof(struct Patient), n, fp);
        fclose(fp);
    }
}

// Generate sequential ID
int generateID(struct Patient p[], int n) {
    int maxID = 0;
    for (int i = 0; i < n; i++)
        if (p[i].id > maxID)
            maxID = p[i].id;
    return maxID + 1;
}
void clearInput();
int main() {
    struct Patient p[MAX];
    int n, choice, i, searchID;

    n = loadRecords(p);

    printf("=== Hospital Patient Record System ===\n");

    while (1) {
        printf("\n1. Add Patient Record");
        printf("\n2. Display All Records");
        printf("\n3. Search Patient by ID");
        printf("\n4. Search Patient by Diagnosis");
        printf("\n5. Exit");
        printf("\nEnter your choice: ");

        choice = readInt();
        if (choice == -1) {
            printf("Invalid input!\n");
            continue;
        }

        // Add Patient
        if (choice == 1) {
            if (n >= MAX) {
                printf("Record limit reached!\n");
                continue;
            }

            // Name
            printf("Enter Patient Name: ");
            fgets(p[n].name, sizeof(p[n].name), stdin);
            p[n].name[strcspn(p[n].name, "\n")] = '\0';

            if (!isValidText(p[n].name)) {
                printf("Invalid name! Only alphabets and spaces allowed.\n");
                continue;
            }

            // Age
            printf("Enter Patient Age: ");
            p[n].age = readInt();
            if (p[n].age <= 0 || p[n].age > 120) {
                printf("Invalid age!\n");
                continue;
            }

            // Diagnosis
            printf("Enter Diagnosis: ");
            fgets(p[n].diagnosis, sizeof(p[n].diagnosis), stdin);
            p[n].diagnosis[strcspn(p[n].diagnosis, "\n")] = '\0';

            if (!isValidText(p[n].diagnosis)) {
                printf("Invalid diagnosis! Only alphabets and spaces allowed.\n");
                continue;
            }

            // ID generation
            p[n].id = generateID(p, n);
            printf("Generated Patient ID: %d\n", p[n].id);

            n++;
            saveRecords(p, n);
            printf("Record added successfully!\n");
        }

        // Display All
        else if (choice == 2) {
            if (n == 0) {
                printf("No records available.\n");
            } else {
                for (i = 0; i < n; i++) {
                    printf("\nID: %d\nName: %s\nAge: %d\nDiagnosis: %s\n",
                           p[i].id, p[i].name, p[i].age, p[i].diagnosis);
                }
            }
        }

        // Search by ID
        else if (choice == 3) {
            printf("Enter Patient ID: ");
            searchID = readInt();
            if (searchID == -1) {
                printf("Invalid ID!\n");
                continue;
            }

            int found = 0;
            for (i = 0; i < n; i++) {
                if (p[i].id == searchID) {
                    printf("\nID: %d\nName: %s\nAge: %d\nDiagnosis: %s\n",
                           p[i].id, p[i].name, p[i].age, p[i].diagnosis);
                    found = 1;
                    break;
                }
            }
            if (!found)
                printf("No patient found.\n");
        }

        // Search by Diagnosis (NO NUMBERS ALLOWED)
        else if (choice == 4) {
            char diag[100];
            int found = 0;

            printf("Enter Diagnosis: ");
            fgets(diag, sizeof(diag), stdin);
            diag[strcspn(diag, "\n")] = '\0';

            if (!isValidText(diag)) {
                printf("Invalid diagnosis! Only alphabets and spaces allowed.\n");
                continue;
            }

            for (i = 0; i < n; i++) {
                if (strcasecmp(p[i].diagnosis, diag) == 0) {
                    printf("\nID: %d\nName: %s\nAge: %d\nDiagnosis: %s\n",
                           p[i].id, p[i].name, p[i].age, p[i].diagnosis);
                    found = 1;
                }
            }

            if (!found)
                printf("No patients found with this diagnosis.\n");
        }

        // Exit
        else if (choice == 5) {
            saveRecords(p, n);
            printf("Data saved. Exiting...\n");
            break;
        }

        else {
            printf("Invalid choice!\n");
        }
    }
    return 0;
}






