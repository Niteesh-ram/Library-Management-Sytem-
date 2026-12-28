#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lms.h"

/* Author: niteeshram.v | ID: v26ce3v2 */

int adminLogin(void) {
    char username[32];
    char password[32];
    int attempts = 0;

    while (attempts < MAX_LOGIN_ATTEMPTS) {
        printf("Enter Admin Username: ");
        fgets(username, sizeof(username), stdin);
        trim(username);

        printf("Enter Admin Password: ");
        fgets(password, sizeof(password), stdin);
        trim(password);

        if (strcmp(username, ADMIN_USER) == 0 && strcmp(password, ADMIN_PASS) == 0) {
            printf("Login successful!\n");
            return 1;
        }

        attempts++;
        printf("Invalid credentials! Attempts left: %d\n", MAX_LOGIN_ATTEMPTS - attempts);
    }

    printf("Access denied.\n");
    return 0;
}

int main(void) {
    int choice;

    if (!adminLogin()) {
        return 1;
    }

    loadData();

    while (1) {
        printf("\n+----------------------------------------+\n");
        printf("|         Book Management Menu           |\n");
        printf("|----------------------------------------|\n");
        printf("|Name:Niteesh ram.V           Id:V26CEV2 |\n");
        printf("|----------------------------------------|\n");
        printf("| 1. Add New Book                        |\n");
        printf("| 2. Update Book Details                 |\n");
        printf("| 3. Remove Book                         |\n");
        printf("| 4. Search Book                         |\n");
        printf("| 5. View All Books                      |\n");
        printf("| 6. Issue Book                          |\n");
        printf("| 7. Return Book                         |\n");
        printf("| 8. List Issued Books                   |\n");
        printf("| 9. Save                                |\n");
        printf("| 10. Exit                               |\n");
        printf("+----------------------------------------+\n");
        choice = readInt("Enter choice: ");

        switch (choice) {
            case 1: addBook(); break;
            case 2: updateBook(); break;
            case 3: removeBook(); break;
            case 4: searchBook(); break;
            case 5: viewAllBooks(); break;
            case 6: issueBook(); break;
            case 7: returnBook(); break;
            case 8: listIssuedBooks(); break;
            case 9: saveData(); break;
            case 10:
                saveData();
                printf("Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice! Try 1 to 10.\n");
        }
    }
    return 0;
}
