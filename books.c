// Library
// Author: Áron Domonkos
// Year: 2025

#include "../include/library.h"

void add_book(Book *books[], int *book_count, int *book_capacity) {
    if (*book_count >= *book_capacity) {
        *book_capacity *= 2;
        books = (Book **)realloc(books, (*book_capacity) * sizeof(Book *));
        if (!books) {
            perror("Memory expansion error!");
            return;
        }
    }

    Book *book = (Book *)malloc(sizeof(Book));
    if (!book) {
        perror("Memory allocation error!");
        return;
    }

    printf("Book title: ");
    if (scanf(" %99[^\n]", book->title) != 1) {
        printf("Invalid input. Please try again.\n");
        free(book);
        return;
    }

    printf("Author: ");
    if (scanf(" %99[^\n]", book->author) != 1) {
        printf("Invalid input. Please try again.\n");
        free(book);
        return;
    }

    printf("Year of publication: ");
    if (scanf("%d", &book->year) != 1) {
        printf("Invalid input. Please try again.\n");
        free(book);
        return;
    }

    printf("Genre: ");
    if (scanf(" %49[^\n]", book->genre) != 1) {
        printf("Invalid input. Please try again.\n");
        free(book);
        return;
    }

    printf("ISBN: ");
    if (scanf(" %19[^\n]", book->isbn) != 1) {
        printf("Invalid input. Please try again.\n");
        free(book);
        return;
    }

    book->available = 1;
    books[(*book_count)++] = book;
}

void modify_book(Book *books[], int book_count) {
    char isbn[20];
    printf("ISBN of book to modify: ");
    if (scanf(" %19s", isbn) != 1) {
        printf("Invalid input. Please try again.\n");
        return;
    }
    for (int i = 0; i < book_count; i++) {
        if (strcmp(books[i]->isbn, isbn) == 0) {
            printf("New title: ");
            scanf(" %99[^\n]", books[i]->title);
            printf("New author: ");
            scanf(" %99[^\n]", books[i]->author);
            printf("New year: ");
            scanf("%d", &books[i]->year);
            printf("New genre: ");
            scanf(" %49[^\n]", books[i]->genre);
            return;
        }
    }
    printf("Book not found.\n");
}

void delete_book(Book *books[], int *book_count) {
    char isbn[20];
    printf("ISBN of book to delete: ");
    if (scanf(" %19s", isbn) != 1) {
        printf("Invalid input. Please try again.\n");
        return;
    }
    for (int i = 0; i < *book_count; i++) {
        if (strcmp(books[i]->isbn, isbn) == 0) {
            free(books[i]);
            books[i] = books[--(*book_count)];
            printf("Book deleted.\n");
            return;
        }
    }
    printf("Book not found.\n");
}

void search_book(Book *books[], int book_count, Loan *loans[], int loan_count) {
    char query[100];
    int found = 0;

    printf("Enter title, author, or ISBN to search: ");
    scanf(" %99[^\n]", query);

    printf("Search results:\n");

    for (int i = 0; i < book_count; i++) {
        if (strstr(books[i]->title, query) ||
            strstr(books[i]->author, query) ||
            strstr(books[i]->isbn, query)) {

            printf("\nTitle: %s\n", books[i]->title);
            printf("Author: %s\n", books[i]->author);
            printf("Year: %d\n", books[i]->year);
            printf("Genre: %s\n", books[i]->genre);
            printf("ISBN: %s\n", books[i]->isbn);

            if (books[i]->available) {
                printf("Availability: Available\n");
            } else {
                int loan_found = 0;
                for (int j = 0; j < loan_count; j++) {
                    if (strcmp(books[i]->isbn, loans[j]->book_isbn) == 0) {
                        printf("Availability: Borrowed\n");
                        printf("Borrowed by: %s\n", loans[j]->reader_name);
                        loan_found = 1;
                        break;
                    }
                }
                if (!loan_found) {
                    printf("Availability: Borrowed (no borrower info)\n");
                }
            }

            found++;
        }
    }

    if (found == 0) {
        printf("No results found.\n");
    }
}