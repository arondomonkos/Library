// Library
// Author: Áron Domonkos
// Year: 2025

#ifndef LIBRARY_H
#define LIBRARY_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Book structure
typedef struct {
    char title[100];
    char author[100];
    int year;
    char topic[50];
    char isbn[20];
    int available;
} Book;

// Reader structure
typedef struct {
    char name[100];
    char address[200];
    char phone[20];
} Reader;

// Loan structure
typedef struct {
    char book_isbn[20];
    char reader_name[100];
    char loan_date[11];
    char return_date[11]; // Return date (YYYY-MM-DD), empty if not returned yet
} Loan;

// Book management functions
void add_book(Book *books[], int *book_count, int *book_capacity);
void edit_book(Book *books[], int book_count);
void delete_book(Book *books[], int *book_count);
void search_book(Book *books[], int book_count, Loan *loans[], int loan_count);

// Reader management functions
void add_reader(Reader *readers[], int *reader_count, int *reader_capacity);
void edit_reader(Reader *readers[], int reader_count);
void delete_reader(Reader *readers[], int *reader_count);

// Loan management functions
void add_loan(Loan *loans[], int *loan_count, Book *books[], int book_count, Reader *readers[], int reader_count);
void return_book(Loan *loans[], int loan_count, Book *books[], int book_count);
void list_loans(Loan *loans[], int loan_count, const char *reader_name);

// Data handling functions
void save_data(Book *books[], int book_count, Reader *readers[], int reader_count, Loan *loans[], int loan_count);
void load_data(Book *books[], int *book_count, Reader *readers[], int *reader_count, Loan *loans[], int *loan_count);

// Free all allocated memory
void free_memory(Book *books[], int book_count, Reader *readers[], int reader_count, Loan *loans[], int loan_count);

#endif