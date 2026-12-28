#ifndef LMS_H
#define LMS_H

/* Library Management System (LMS) in C
 * niteeshram.v | v26ce3v2
 */

#define MAX_BOOKS 100
#define MAX_ISSUES 100

#define ADMIN_USER "v26ce3v2"
#define ADMIN_PASS "Niteesh@13"
#define MAX_LOGIN_ATTEMPTS 3

#define FINE_PER_DAY 5
#define DUE_DAYS 7

struct Book {
    int id;
    char title[50];
    char author[50];
    int qty;
};

struct Issue {
    int issueId;
    int bookId;
    char bookTitle[50];
    int userId;
    char userName[50];
    char issueDate[12];
    char dueDate[12];
    char returnDate[12];
    int fine;
    int returned; /* 0 = not returned, 1 = returned */
};

extern struct Book books[MAX_BOOKS];
extern int bookCount;

extern struct Issue issues[MAX_ISSUES];
extern int issueCount;

void trim(char *str);
void clearInputBuffer(void);
int readInt(const char *prompt);
int equalsIgnoreCase(const char *a, const char *b);
int containsIgnoreCase(const char *text, const char *pattern);

void getTodayDate(char *buf, int bufSize);
void getDatePlusDays(char *buf, int bufSize, int days);
int daysBetweenDates(const char *fromDate, const char *toDate);

int adminLogin(void);

void addBook(void);
void updateBook(void);
void removeBook(void);
void searchBook(void);
void viewAllBooks(void);

void issueBook(void);
void returnBook(void);
void listIssuedBooks(void);

void saveData(void);
void loadData(void);

#endif
