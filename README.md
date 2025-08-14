# Library

A modular C program for managing a small-scale library system. The application handles book records, reader registration, and borrowing operations through dynamic memory structures and persistent file storage.

## Features

- Add, modify, delete books and readers
- Search books by title, author, or ISBN
- Register, modify, and remove readers
- Record and return book borrowings
- List borrowings for a specific reader
- Persistent data storage between runs
- Modular structure with memory management

## File Structure

- `main.c` – Main menu logic and program entry point
- `books.c` – Functions for managing books
- `readers.c` – Functions for managing readers
- `loans.c` – Functions for managing loans
- `datamanager.c` – Functions for loading and saving data, memory freeing
- `library.h` – Shared data structures and function prototypes
- `data.txt` – Stores all persistent library data

## Compilation

To compile the program, use a C compiler like `gcc`:

```bash
gcc main.c books.c readers.c loans.c datamanager.c -o library_program
```

## Usage

Run the compiled executable. The menu allows users to:

1. Add new book
2. Modify book
3. Delete book
4. Search for book
5. Add new reader
6. Modify reader
7. Delete reader
8. Add borrowing
9. Return book
10. List a reader’s borrowings
11. Exit and save

All data is saved automatically to `data.txt` upon exiting.

## Notes

- The program uses dynamic memory allocation for flexible data handling.
- Robust input validation and error messages are included.
- Data persists between sessions through file-based saving/loading.
---
Developed by Áron Domonkos, 2025.