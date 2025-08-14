// Library
// Author: Áron Domonkos
// Year: 2025

#include "../include/library.h"

// Free dynamically allocated memory
void free_memory(Book *books[], int book_count, Reader *readers[], int reader_count, Loan *loans[], int loan_count) {
    for (int i = 0; i < book_count; i++) {
        free(books[i]);
    }
    for (int i = 0; i < reader_count; i++) {
        free(readers[i]);
    }
    for (int i = 0; i < loan_count; i++) {
        free(loans[i]);
    }
}

// Save data to file
void save_data(Book *books[], int book_count, Reader *readers[], int reader_count, Loan *loans[], int loan_count) {
    FILE *fp = fopen("data.txt", "w");
    if (fp == NULL) {
        perror("Error saving data");
        return;
    }

    // Save books
    fprintf(fp, "%d\n", book_count);
    for (int i = 0; i < book_count; i++) {
        fprintf(fp, "%s|%s|%d|%s|%s|%d\n",
                books[i]->title,
                books[i]->author,
                books[i]->year,
                books[i]->topic,
                books[i]->isbn,
                books[i]->available);
    }

    // Save readers
    fprintf(fp, "%d\n", reader_count);
    for (int i = 0; i < reader_count; i++) {
        fprintf(fp, "%s|%s|%s\n",
                readers[i]->name,
                readers[i]->address,
                readers[i]->phone);
    }

    // Save loans
    fprintf(fp, "%d\n", loan_count);
    for (int i = 0; i < loan_count; i++) {
        fprintf(fp, "%s|%s|%s|%s\n",
                loans[i]->book_isbn,
                loans[i]->reader_name,
                loans[i]->loan_date,
                loans[i]->return_date);
    }

    fclose(fp);
    printf("Data successfully saved.\n");
}

// Load data from file
void load_data(Book *books[], int *book_count, Reader *readers[], int *reader_count, Loan *loans[], int *loan_count) {
    FILE *fp = fopen("data.txt", "r");
    if (fp == NULL) {
        perror("Error loading data. Creating default file...");
        fp = fopen("data.txt", "w");
        if (fp == NULL) {
            perror("Failed to create default data file!");
            exit(EXIT_FAILURE);
        }
        printf("Default file created successfully.\n");
        fclose(fp);
        *book_count = 0;
        *reader_count = 0;
        *loan_count = 0;
        return;
    }

    // Load books
    fscanf(fp, "%d\n", book_count);
    for (int i = 0; i < *book_count; i++) {
        Book *book = (Book *)malloc(sizeof(Book));
        if (book == NULL) {
            perror("Memory allocation error when loading books!");
            fclose(fp);
            exit(EXIT_FAILURE);
        }
        fscanf(fp, "%99[^|]|%99[^|]|%d|%49[^|]|%19[^|]|%d\n", book->title, book->author, &book->year, book->topic, book->isbn, &book->available);
        books[i] = book;
    }

    // Load readers
    fscanf(fp, "%d\n", reader_count);
    for (int i = 0; i < *reader_count; i++) {
        Reader *reader = (Reader *)malloc(sizeof(Reader));
        if (reader == NULL) {
            perror("Memory allocation error when loading readers!");
            fclose(fp);
            exit(EXIT_FAILURE);
        }
        fscanf(fp, "%99[^|]|%199[^|]|%19[^\n]\n", reader->name, reader->address, reader->phone);
        readers[i] = reader;
    }

    // Load loans
    fscanf(fp, "%d\n", loan_count);
    for (int i = 0; i < *loan_count; i++) {
        Loan *loan = (Loan *)malloc(sizeof(Loan));
        if (loan == NULL) {
            perror("Memory allocation error when loading loans!");
            fclose(fp);
            exit(EXIT_FAILURE);
        }
        fscanf(fp, "%19[^|]|%99[^|]|%10[^|]|%10[^\n]\n", loan->book_isbn, loan->reader_name, loan->loan_date, loan->return_date);
        loans[i] = loan;
    }

    fclose(fp);
    printf("Data successfully loaded.\n");
}