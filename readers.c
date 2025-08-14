// Library
// Author: Áron Domonkos
// Year: 2025

#include "../include/library.h"

void add_reader(Reader *readers[], int *reader_count, int *reader_capacity) {
    if (*reader_count >= *reader_capacity) {
        *reader_capacity *= 2;
        readers = (Reader **)realloc(readers, (*reader_capacity) * sizeof(Reader *));
        if (!readers) {
            perror("Memory expansion error!");
            return;
        }
    }

    Reader *new_reader = (Reader *)malloc(sizeof(Reader));
    if (!new_reader) {
        perror("Memory allocation error!");
        return;
    }

    printf("Reader's name: ");
    if (scanf(" %99[^\n]", new_reader->name) != 1) {
        printf("Invalid input.\n");
        free(new_reader);
        return;
    }
    printf("Address: ");
    if (scanf(" %199[^\n]", new_reader->address) != 1) {
        printf("Invalid input.\n");
        free(new_reader);
        return;
    }
    printf("Phone: ");
    if (scanf(" %19[^\n]", new_reader->phone) != 1) {
        printf("Invalid input.\n");
        free(new_reader);
        return;
    }

    readers[(*reader_count)++] = new_reader;
}

void modify_reader(Reader *readers[], int reader_count) {
    char name[100];
    printf("Name of reader to modify: ");
    scanf(" %99[^\n]", name);
    for (int i = 0; i < reader_count; i++) {
        if (strcmp(readers[i]->name, name) == 0) {
            printf("New address: "); scanf(" %199[^\n]", readers[i]->address);
            printf("New phone: "); scanf(" %19s", readers[i]->phone);
            return;
        }
    }
    printf("Reader not found.\n");
}

void delete_reader(Reader *readers[], int *reader_count) {
    char name[100];
    printf("Name of reader to delete: ");
    scanf(" %99[^\n]", name);
    for (int i = 0; i < *reader_count; i++) {
        if (strcmp(readers[i]->name, name) == 0) {
            free(readers[i]);
            readers[i] = readers[--(*reader_count)];
            printf("Reader deleted.\n");
            return;
        }
    }
    printf("Reader not found.\n");
}