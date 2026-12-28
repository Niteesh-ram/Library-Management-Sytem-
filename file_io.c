#include <stdio.h>
#include "lms.h"

/* Author: niteeshram.v | ID: v26ce3v2 */

void saveData(void) {
    FILE *fb = fopen("books.dat", "wb");
    FILE *fi = fopen("issues.dat", "wb");

    if (fb != NULL) {
        fwrite(&bookCount, sizeof(int), 1, fb);
        if (bookCount > 0) {
            fwrite(books, sizeof(struct Book), (size_t)bookCount, fb);
        }
        fclose(fb);
    }
    if (fi != NULL) {
        fwrite(&issueCount, sizeof(int), 1, fi);
        if (issueCount > 0) {
            fwrite(issues, sizeof(struct Issue), (size_t)issueCount, fi);
        }
        fclose(fi);
    }
    printf("Data saved to files!\n");
}

void loadData(void) {
    FILE *fb = fopen("books.dat", "rb");
    FILE *fi = fopen("issues.dat", "rb");

    if (fb != NULL) {
        if (fread(&bookCount, sizeof(int), 1, fb) == 1 &&
            bookCount >= 0 && bookCount <= MAX_BOOKS) {
            if (bookCount > 0 && fread(books, sizeof(struct Book), (size_t)bookCount, fb) != (size_t)bookCount) {
                bookCount = 0;
            }
        } else {
            bookCount = 0;
        }
        fclose(fb);
    }
    if (fi != NULL) {
        if (fread(&issueCount, sizeof(int), 1, fi) == 1 &&
            issueCount >= 0 && issueCount <= MAX_ISSUES) {
            if (issueCount > 0 && fread(issues, sizeof(struct Issue), (size_t)issueCount, fi) != (size_t)issueCount) {
                issueCount = 0;
            }
        } else {
            issueCount = 0;
        }
        fclose(fi);
    }
}
