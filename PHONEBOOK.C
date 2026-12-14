#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void showHomeScreen();
void addContact();
void viewContactDetails(int index);
void searchContact();
void deleteContactByIndex(int targetIndex);
void clearInputBuffer();
void getCurrentDateTime(char *timeStr, char *dateStr);

int main() {
    int choice;

    while (1) {
        system("cls");
        showHomeScreen();

        printf("\n  Kya karna chahte hain? Option likhein:\n");
        printf("  (Contact No. dabaye details ke liye) | 0: Naya Add | 99: Search | -1: Exit\n");
        printf("  Aapki choice: ");

        if (scanf("%d", &choice) != 1) {
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        if (choice == -1) {
            printf("\n  Phone Book band ho rahi hai. Dhanyavaad!\n");
            break;
        } else if (choice == 0) {
            addContact();
        } else if (choice == 99) {
            searchContact();
        } else if (choice > 0) {
            viewContactDetails(choice);
        }
    }
    return 0;
}

void getCurrentDateTime(char *timeStr, char *dateStr) {
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    strftime(timeStr, 25, "%I:%M %p", tm_info);
    strftime(dateStr, 25, "%d-%b-%Y", tm_info);
}

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void showHomeScreen() {
    char *timeStr = (char *)malloc(30);
    char *dateStr = (char *)malloc(30);
    getCurrentDateTime(timeStr, dateStr);

    FILE *fp = fopen("contacts.txt", "r");
    char *line = (char *)malloc(200);
    int count = 0;

    // Full Terminal Width Box (96 characters wide)
    printf("\n  .------------------------------------------------------------------------------------------------.\n");
    printf("  |  %-15s                        %-25s                  [5G] [100%%]  |\n", timeStr, dateStr);
    printf("  |------------------------------------------------------------------------------------------------|\n");
    printf("  |  < Back                                  MY CONTACTS                                      (+)  |\n");
    printf("  |------------------------------------------------------------------------------------------------|\n");
    printf("  |  [ Search contacts... (Type 99)                                                              ] |\n");
    printf("  |------------------------------------------------------------------------------------------------|\n");

    if (fp != NULL) {
        while (fgets(line, 200, fp)) {
            line[strcspn(line, "\n")] = 0;
            char *name = strtok(line, "|");
            char *phone = strtok(NULL, "|");
            if (name != NULL && phone != NULL) {
                count++;
                printf("  |  (%d) %-44s  |  %-41s |\n", count, name, phone);
                printf("  |  --------------------------------------------------------------------------------------------  |\n");
            }
        }
        fclose(fp);
    }

    if (count == 0) {
        printf("  |                                                                                                |\n");
        printf("  |                                 Abhi koi contact save nahi hai.                                |\n");
        printf("  |                            Naya number jodne ke liye 0 dabaye.                                 |\n");
        printf("  |                                                                                                |\n");
    }

    printf("  |------------------------------------------------------------------------------------------------|\n");
    printf("  |       (+) Add New: 0          |          (?) Search: 99          |          Exit: -1           |\n");
    printf("  '------------------------------------------------------------------------------------------------'\n");

    free(timeStr);
    free(dateStr);
    free(line);
}

void viewContactDetails(int targetIndex) {
    FILE *fp = fopen("contacts.txt", "r");
    if (fp == NULL) return;

    char *line = (char *)malloc(200);
    int count = 0, found = 0;
    char *name = NULL, *phone = NULL, *email = NULL;

    while (fgets(line, 200, fp)) {
        count++;
        if (count == targetIndex) {
            line[strcspn(line, "\n")] = 0;
            name = strtok(line, "|");
            phone = strtok(NULL, "|");
            email = strtok(NULL, "|");
            found = 1;
            break;
        }
    }
    fclose(fp);

    if (!found) {
        printf("\n  [!] Yeh contact number maujood nahi hai. Enter dabaye...");
        free(line);
        getchar();
        return;
    }

    int subChoice;
    system("cls");
    printf("\n  .------------------------------------------------------------------------------------------------.\n");
    printf("  |  < Back                                CONTACT PROFILE                                         |\n");
    printf("  |------------------------------------------------------------------------------------------------|\n");
    printf("  |                                                                                                |\n");
    printf("  |   Naam         : %-77s |\n", name ? name : "N/A");
    printf("  |   Phone Number : %-77s |\n", phone ? phone : "N/A");
    printf("  |   Email ID     : %-77s |\n", email ? email : "N/A");
    printf("  |                                                                                                |\n");
    printf("  |------------------------------------------------------------------------------------------------|\n");
    printf("  |          1: Is Contact ko Delete karein          |          0: Wapas Back jayein               |\n");
    printf("  '------------------------------------------------------------------------------------------------'\n");
    printf("  Apni choice likhein: ");

    if (scanf("%d", &subChoice) == 1) {
        clearInputBuffer();
        if (subChoice == 1) {
            deleteContactByIndex(targetIndex);
        }
    } else {
        clearInputBuffer();
    }
    free(line);
}

void addContact() {
    FILE *fp = fopen("contacts.txt", "a");
    if (fp == NULL) return;

    char *name = (char *)malloc(60);
    char *phone = (char *)malloc(30);
    char *email = (char *)malloc(60);

    printf("\n  --- Naya Contact Jodein ---\n");
    printf("  Naam likhein: ");
    fgets(name, 60, stdin);
    name[strcspn(name, "\n")] = 0;

    printf("  Phone Number likhein: ");
    fgets(phone, 30, stdin);
    phone[strcspn(phone, "\n")] = 0;

    printf("  Email likhein: ");
    fgets(email, 60, stdin);
    email[strcspn(email, "\n")] = 0;

    fprintf(fp, "%s|%s|%s\n", name, phone, email);
    fclose(fp);

    free(name);
    free(phone);
    free(email);

    printf("\n  [+] Contact save ho gaya! Enter dabaye...");
    getchar();
}

void searchContact() {
    FILE *fp = fopen("contacts.txt", "r");
    if (fp == NULL) {
        printf("\n  [!] Koi contact nahi hai. Enter dabaye...");
        getchar();
        return;
    }

    char *searchName = (char *)malloc(60);
    char *line = (char *)malloc(200);
    int found = 0;

    printf("\n  Search karne ke liye naam likhein: ");
    fgets(searchName, 60, stdin);
    searchName[strcspn(searchName, "\n")] = 0;

    printf("\n  --- Search Results ---\n");
    while (fgets(line, 200, fp)) {
        line[strcspn(line, "\n")] = 0;
        char *name = strtok(line, "|");
        char *phone = strtok(NULL, "|");
        char *email = strtok(NULL, "|");
        if (name != NULL && strstr(name, searchName) != NULL) {
            printf("  Naam: %s | Phone: %s | Email: %s\n", name, phone, email);
            found = 1;
        }
    }
    fclose(fp);
    free(searchName);
    free(line);

    if (!found) printf("  [!] '%s' naam ka koi contact nahi mila.\n", searchName);
    printf("\n  Wapas home screen par jane ke liye Enter dabaye...");
    getchar();
}

void deleteContactByIndex(int targetIndex) {
    FILE *fp = fopen("contacts.txt", "r");
    FILE *temp = fopen("temp.txt", "w");
    if (fp == NULL || temp == NULL) return;

    char *line = (char *)malloc(200);
    int count = 0;

    while (fgets(line, 200, fp)) {
        count++;
        if (count != targetIndex) {
            fputs(line, temp);
        }
    }

    fclose(fp);
    fclose(temp);
    free(line);

    remove("contacts.txt");
    rename("temp.txt", "contacts.txt");

    printf("\n  [-] Contact delete ho gaya! Enter dabaye...");
    getchar();
}
