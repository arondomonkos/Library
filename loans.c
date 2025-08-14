// Library
// Author: Áron Domonkos
// Year: 2025

#include "../include/library.h"

void add_loan(Loan *loans[], int *loan_count, Book *books[], int book_count, Reader *readers[], int reader_count) {
    char book_isbn[20];
    char reader_name[100];

    printf("ISBN of the book to loan: ");
    scanf(" %19s", book_isbn);
    getchar();

    printf("Reader's name: ");
    fgets(reader_name, sizeof(reader_name), stdin);
    reader_name[strcspn(reader_name, "\n")] = 0;

    int book_index = -1;
    for (int i = 0; i < book_count; i++) {
        if (strcmp(books[i]->isbn, book_isbn) == 0) {
            book_index = i;
            break;
        }
    }

    if (book_index == -1) {
        printf("Book not found!\n");
        return;
    }

    if (books[book_index]->available == 0) {
        printf("Book is currently not available!\n");
        return;
    }

    int reader_index = -1;
    for (int i = 0; i < reader_count; i++) {
        if (strcmp(readers[i]->name, reader_name) == 0) {
            reader_index = i;
            break;
        }
    }

    if (reader_index == -1) {
        printf("Reader not found! Loan failed.\n");
        return;
    }

    Loan *loan = (Loan *)malloc(sizeof(Loan));
    if (loan == NULL) {
        perror("Memory allocation error when adding loan.");
        return;
    }
    strcpy(loan->reader_name, reader_name);
    strcpy(loan->book_isbn, book_isbn);

    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    sprintf(loan->loan_date, "%04d-%02d-%02d", t->tm_year + 1900, t->tm_mon + 1, t->tm_mday);

    strcpy(loan->return_date, "");

    loans[*loan_count] = loan;
    (*loan_count)++;

    books[book_index]->available = 0;

    printf("Loan successfully added\n");
}

void return_book(Loan *loans[], int loan_count, Book *books[], int book_count) {
    char isbn[20];
    printf("ISBN of the book to return: ");
    scanf(" %19s", isbn);

    for (int i = 0; i < loan_count; i++) {
        if (strcmp(loans[i]->book_isbn, isbn) == 0 && loans[i]->return_date[0] == '\0') {
            printf("Return date (YYYY-MM-DD): ");
            scanf(" %10s", loans[i]->return_date);

            for (int j = 0; j < book_count; j++) {
                if (strcmp(books[j]->isbn, isbn) == 0) {
                    books[j]->available = 1;
                    printf("Book successfully returned.\n");
                    return;
                }
            }
        }
    }
    printf("Loan not found.\n");
}

void list_loans(Loan *loans[], int loan_count, const char *reader_name) {
    int found = 0;
    printf("Loans for reader: %s\n", reader_name);
    for (int i = 0; i < loan_count; i++) {
        if (strcmp(loans[i]->reader_name, reader_name) == 0) {
            printf("ISBN: %s, Loan date: %s, Return date: %s\n",
                   loans[i]->book_isbn,
                   loans[i]->loan_date,
                   loans[i]->return_date);
            found = 1;
        }
    }
    if (!found) {
        printf("No books currently loaned to this reader.\n");
    }
}