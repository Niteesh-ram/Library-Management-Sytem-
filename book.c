#include <stdio.h>
#include <string.h>
#include "lms.h"

/* Author: niteeshram.v | ID: v26ce3v2 */

struct Book books[MAX_BOOKS];
int bookCount = 0;

void trim(char *str) {
    str[strcspn(str, "\n")] = '\0';
}

void clearInputBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

int readInt(const char *prompt) {
    int val;
    while (1) {
        printf("%s", prompt);
        if (scanf("%d", &val) == 1) {
            clearInputBuffer();
            return val;
        }
        printf("Invalid input! Enter a number.\n");
        clearInputBuffer();
    }
}

static char lower_ch(char c) {
    if (c >= 'A' && c <= 'Z') {
        return (char)(c + ('a' - 'A'));
    }
    return c;
}

int equalsIgnoreCase(const char *a, const char *b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (lower_ch(a[i]) != lower_ch(b[i])) {
            return 0;
        }
        i++;
    }
    return a[i] == b[i];
}

int containsIgnoreCase(const char *text, const char *pattern) {
    int i, j;
    if (pattern[0] == '\0') {
        return 1;
    }
    for (i = 0; text[i] != '\0'; i++) {
        j = 0;
        while (text[i + j] != '\0' && pattern[j] != '\0' &&
               lower_ch(text[i + j]) == lower_ch(pattern[j])) {
            j++;
        }
        if (pattern[j] == '\0') {
            return 1;
        }
    }
    return 0;
}

static void book_table_top(void) {
    printf("\n+------+---------------------------+----------------------+-----+\n");
    printf("| ID   | Title                     | Author               | Qty |\n");
    printf("+------+---------------------------+----------------------+-----+\n");
}

static void book_table_row(const struct Book *b) {
    printf("| %-4d | %-25.25s | %-20.20s | %-3d |\n",
           b->id, b->title, b->author, b->qty);
}

static void book_table_bottom(void) {
    printf("+------+---------------------------+----------------------+-----+\n");
}

void addBook(void) {
    struct Book b;

    if (bookCount >= MAX_BOOKS) {
        printf("Book list is full!\n");
        return;
    }

    b.id = readInt("\nEnter Book ID: ");
    if (b.id <= 0) {
        printf("Book ID must be positive.\n");
        return;
    }

    for (int i = 0; i < bookCount; i++) {
        if (books[i].id == b.id) {
            printf("Book ID already exists!\n");
            return;
        }
    }

    printf("Enter Title: ");
    fgets(b.title, sizeof(b.title), stdin);
    trim(b.title);

    printf("Enter Author: ");
    fgets(b.author, sizeof(b.author), stdin);
    trim(b.author);

    b.qty = readInt("Enter Quantity: ");
    if (b.qty < 0) {
        printf("Quantity cannot be negative.\n");
        return;
    }

    books[bookCount++] = b;
    printf("Book added successfully!\n");
}

void updateBook(void) {
    char choice[8], name[50];
    int id, idx = -1;

    printf("\nUpdate Book Details\n");
    printf("A. By Book ID\n");
    printf("B. By Book Name\n");
    printf("C. Back to Main Menu\n");
    printf("Choice: ");
    fgets(choice, sizeof(choice), stdin);
    trim(choice);

    if (choice[0] == 'C' || choice[0] == 'c') {
        return;
    } else if (choice[0] == 'A' || choice[0] == 'a') {
        id = readInt("Enter Book ID: ");
        for (int i = 0; i < bookCount; i++) {
            if (books[i].id == id) {
                idx = i;
                break;
            }
        }
    } else if (choice[0] == 'B' || choice[0] == 'b') {
        printf("Enter Book Name: ");
        fgets(name, sizeof(name), stdin);
        trim(name);
        for (int i = 0; i < bookCount; i++) {
            if (equalsIgnoreCase(books[i].title, name)) {
                idx = i;
                break;
            }
        }
    } else {
        printf("Invalid choice!\n");
        return;
    }

    if (idx == -1) {
        printf("Book not found!\n");
        return;
    }

    printf("Enter New Title: ");
    fgets(books[idx].title, sizeof(books[idx].title), stdin);
    trim(books[idx].title);

    printf("Enter New Author: ");
    fgets(books[idx].author, sizeof(books[idx].author), stdin);
    trim(books[idx].author);

    books[idx].qty = readInt("Enter New Quantity: ");
    if (books[idx].qty < 0) {
        printf("Quantity cannot be negative.\n");
        return;
    }

    printf("Book updated successfully!\n");
}

void removeBook(void) {
    char choice[8], name[50];
    int id, idx = -1;

    printf("\nRemove Book\n");
    printf("A. By Book ID\n");
    printf("B. By Book Name\n");
    printf("C. Back to Main Menu\n");
    printf("Choice: ");
    fgets(choice, sizeof(choice), stdin);
    trim(choice);

    if (choice[0] == 'C' || choice[0] == 'c') {
        return;
    } else if (choice[0] == 'A' || choice[0] == 'a') {
        id = readInt("Enter Book ID: ");
        for (int i = 0; i < bookCount; i++) {
            if (books[i].id == id) {
                idx = i;
                break;
            }
        }
    } else if (choice[0] == 'B' || choice[0] == 'b') {
        printf("Enter Book Name: ");
        fgets(name, sizeof(name), stdin);
        trim(name);
        for (int i = 0; i < bookCount; i++) {
            if (equalsIgnoreCase(books[i].title, name)) {
                idx = i;
                break;
            }
        }
    } else {
        printf("Invalid choice!\n");
        return;
    }

    if (idx == -1) {
        printf("Book not found!\n");
        return;
    }

    for (int j = idx; j < bookCount - 1; j++) {
        books[j] = books[j + 1];
    }
    bookCount--;
    printf("Book removed successfully!\n");
}

void searchBook(void) {
    char choice[8], query[50];
    int id, found = 0;

    printf("\nSearch Book\n");
    printf("A. By Book ID\n");
    printf("B. By Book Name\n");
    printf("C. By Author Name\n");
    printf("D. Back to Main Menu\n");
    printf("Choice: ");
    fgets(choice, sizeof(choice), stdin);
    trim(choice);

    if (choice[0] == 'D' || choice[0] == 'd') {
        return;
    } else if (choice[0] == 'A' || choice[0] == 'a') {
        id = readInt("Enter Book ID: ");
        for (int i = 0; i < bookCount; i++) {
            if (books[i].id == id) {
                if (!found) book_table_top();
                book_table_row(&books[i]);
                found = 1;
            }
        }
    } else if (choice[0] == 'B' || choice[0] == 'b') {
        printf("Enter Book Name: ");
        fgets(query, sizeof(query), stdin);
        trim(query);
        for (int i = 0; i < bookCount; i++) {
            if (containsIgnoreCase(books[i].title, query)) {
                if (!found) book_table_top();
                book_table_row(&books[i]);
                found = 1;
            }
        }
    } else if (choice[0] == 'C' || choice[0] == 'c') {
        printf("Enter Author Name: ");
        fgets(query, sizeof(query), stdin);
        trim(query);
        for (int i = 0; i < bookCount; i++) {
            if (containsIgnoreCase(books[i].author, query)) {
                if (!found) book_table_top();
                book_table_row(&books[i]);
                found = 1;
            }
        }
    } else {
        printf("Invalid choice!\n");
        return;
    }

    if (found) {
        book_table_bottom();
    } else {
        printf("No matching book found.\n");
    }
}

void viewAllBooks(void) {
    if (bookCount == 0) {
        printf("\nNo books available.\n");
        return;
    }

    book_table_top();
    for (int i = 0; i < bookCount; i++) {
        book_table_row(&books[i]);
    }
    book_table_bottom();
}
