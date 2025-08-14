// Library
// Author: Áron Domonkos
// Year: 2025

#include "../include/library.h"

int main() {
    Book **books = NULL;
    Reader **readers = NULL;
    Loan **loans = NULL;
    int book_capacity = 10, reader_capacity = 10, loan_capacity = 10;
    int book_count = 0, reader_count = 0, loan_count = 0;
    int choice;

    books = (Book **)malloc(book_capacity * sizeof(Book *));
    readers = (Reader **)malloc(reader_capacity * sizeof(Reader *));
    loans = (Loan **)malloc(loan_capacity * sizeof(Loan *));
    if (!books || !readers || !loans) {
        perror("Memory allocation error!");
        return 1;
    }

    load_data(books, &book_count, readers, &reader_count, loans, &loan_count);

    do {
        printf("\nLibrary menu\n");
        printf("1. Add new book\n2. Modify book\n3. Delete book\n4. Search for book\n");
        printf("5. Add new reader\n6. Modify reader\n7. Delete reader\n");
        printf("8. Borrow a book\n9. Return book\n");
        printf("10. List reader’s borrowings\n");
        printf("11. Exit\nChoose: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please try again.\n");
            while (getchar() != '\n');
            continue;
        }

        switch (choice) {
            case 1:
                add_book(books, &book_count, &book_capacity);
                break;
            case 2:
                modify_book(books, book_count);
                break;
            case 3:
                delete_book(books, &book_count);
                break;
            case 4:
                search_book(books, book_count, loans, loan_count);
                break;
            case 5:
                add_reader(readers, &reader_count, &reader_capacity);
                break;
            case 6:
                modify_reader(readers, reader_count);
                break;
            case 7:
                delete_reader(readers, &reader_count);
                break;
            case 8:
                borrow_book(loans, &loan_count, books, book_count, readers, reader_count);
                break;
            case 9:
                return_book(loans, loan_count, books, book_count);
                break;
            case 10: {
                char reader_name[100];
                printf("Enter reader name: ");
                if (scanf(" %99[^\n]", reader_name) != 1) {
                    printf("Invalid input. Please try again.\n");
                    while (getchar() != '\n');
                    break;
                }
                list_loans(loans, loan_count, reader_name);
                break;
            }
            case 11:
                printf("Saving data...\n");
                save_data(books, book_count, readers, reader_count, loans, loan_count);
                printf("Exit.\n");
                break;
            default:
                printf("Invalid option.\n");
        }
    } while (choice != 11);

    free_memory(books, book_count, readers, reader_count, loans, loan_count);

    return 0;
}