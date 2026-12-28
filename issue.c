#include <stdio.h>
#include <string.h>
#include <time.h>
#include "lms.h"

/* Author: niteeshram.v | ID: v26ce3v2 */

struct Issue issues[MAX_ISSUES];
int issueCount = 0;

void getTodayDate(char *buf, int bufSize) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(buf, (size_t)bufSize, "%Y-%m-%d", t);
}

/* add exact days using struct tm so due date is always +7 days */
void getDatePlusDays(char *buf, int bufSize, int days) {
    time_t now = time(NULL);
    struct tm t = *localtime(&now);
    t.tm_mday += days;
    t.tm_isdst = -1;
    mktime(&t);
    strftime(buf, (size_t)bufSize, "%Y-%m-%d", &t);
}

static int to_midday(const char *dateStr, time_t *out) {
    int y, m, d;
    struct tm tmVal;
    if (sscanf(dateStr, "%d-%d-%d", &y, &m, &d) != 3) {
        return 0;
    }
    memset(&tmVal, 0, sizeof(tmVal));
    tmVal.tm_year = y - 1900;
    tmVal.tm_mon = m - 1;
    tmVal.tm_mday = d;
    tmVal.tm_hour = 12;
    tmVal.tm_isdst = -1;
    *out = mktime(&tmVal);
    return (*out != (time_t)-1);
}

int daysBetweenDates(const char *fromDate, const char *toDate) {
    time_t t1, t2;
    if (!to_midday(fromDate, &t1) || !to_midday(toDate, &t2)) {
        return 0;
    }
    double diff = difftime(t2, t1) / (24.0 * 60.0 * 60.0);
    return (diff >= 0.0) ? (int)(diff + 0.5) : (int)(diff - 0.5);
}

/* 6. Issue Book */
void issueBook(void) {
    int bookId;
    struct Issue rec;

    if (issueCount >= MAX_ISSUES) {
        printf("Issue records full!\n");
        return;
    }

    bookId = readInt("\nEnter Book ID to issue: ");

    for (int i = 0; i < bookCount; i++) {
        if (books[i].id == bookId) {
            if (books[i].qty <= 0) {
                printf("Book out of stock!\n");
                return;
            }

            rec.issueId = issueCount + 1;
            rec.bookId = bookId;
            strcpy(rec.bookTitle, books[i].title);

            rec.userId = readInt("Enter User ID: ");
            if (rec.userId <= 0) {
                printf("User ID must be positive.\n");
                return;
            }

            printf("Enter User Name: ");
            fgets(rec.userName, sizeof(rec.userName), stdin);
            trim(rec.userName);

            getTodayDate(rec.issueDate, sizeof(rec.issueDate));
            getDatePlusDays(rec.dueDate, sizeof(rec.dueDate), DUE_DAYS);
            strcpy(rec.returnDate, "Pending");
            rec.fine = 0;
            rec.returned = 0;

            books[i].qty--;
            issues[issueCount++] = rec;

            printf("Book issued! Issue ID: %d | Issue Date: %s | Due Date: %s\n",
                   rec.issueId, rec.issueDate, rec.dueDate);
            return;
        }
    }
    printf("Book ID not found!\n");
}

/* 7. Return Book */
void returnBook(void) {
    int bookId, userId, lateDays;

    bookId = readInt("\nEnter Book ID: ");
    userId = readInt("Enter User ID: ");

    for (int i = 0; i < issueCount; i++) {
        if (issues[i].bookId == bookId && issues[i].userId == userId && issues[i].returned == 0) {
            getTodayDate(issues[i].returnDate, sizeof(issues[i].returnDate));
            lateDays = daysBetweenDates(issues[i].dueDate, issues[i].returnDate);
            if (lateDays < 0) {
                lateDays = 0;
            }

            issues[i].fine = lateDays * FINE_PER_DAY;
            issues[i].returned = 1;

            for (int j = 0; j < bookCount; j++) {
                if (books[j].id == bookId) {
                    books[j].qty++;
                    break;
                }
            }

            printf("Book returned on %s! Late Days: %d | Fine Amount: Rs.%d\n",
                   issues[i].returnDate, lateDays, issues[i].fine);
            return;
        }
    }
    printf("Active issue record not found.\n");
}

/* 8. List Issued Books (Vertical box format - never wraps) */
void listIssuedBooks(void) {
    if (issueCount == 0) {
        printf("\nNo issued books.\n");
        return;
    }

    for (int i = 0; i < issueCount; i++) {
        printf("\n+---------------+------------------------+\n");
        printf("|              Issued Book %-3d           |\n", i + 1);
        printf("+---------------+------------------------+\n");
        printf("| Book ID       | %-22d |\n", issues[i].bookId);
        printf("| Book Title    | %-22.22s |\n", issues[i].bookTitle);
        printf("| User ID       | %-22d |\n", issues[i].userId);
        printf("| User Name     | %-22.22s |\n", issues[i].userName);
        printf("| Issue Date    | %-22s |\n", issues[i].issueDate);
        printf("| Due Date      | %-22s |\n", issues[i].dueDate);
        printf("| Return Date   | %-22s |\n", issues[i].returnDate);
        printf("| Fine Amount   | Rs.%-19d |\n", issues[i].fine);
        printf("+---------------+------------------------+\n");
    }
    fflush(stdout);
}
