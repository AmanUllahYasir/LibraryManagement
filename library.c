#include <stdio.h>
#include <string.h>
#include "library.h"

// Helper function to clear input buffer
void clearInputBuffer() {
    while (getchar() != '\n');
}

// Add a new book
void addBook(Book books[], int *count) {
    if (*count >= MAX_BOOKS) {
        printf(RED "Library is full! Cannot add more books.\n" RESET);
        return;
    }

    printf("Enter book title: ");
    clearInputBuffer();
    fgets(books[*count].title, MAX_TITLE, stdin);
    books[*count].title[strcspn(books[*count].title, "\n")] = 0;

    printf("Enter author name: ");
    fgets(books[*count].author, MAX_AUTHOR, stdin);
    books[*count].author[strcspn(books[*count].author, "\n")] = 0;

    printf("Enter publication year: ");
    while (scanf("%d", &books[*count].year) != 1) {
        printf(RED "Invalid input! Enter a number: " RESET);
        clearInputBuffer();
    }

    (*count)++;
    printf(GREEN "Book added successfully!\n" RESET);

    sortBooksByTitle(books, *count); // Automatically sort after adding
}

// View all books
void viewBooks(Book books[], int count) {
    if (count == 0) {
        printf(YELLOW "No books in the library.\n" RESET);
        return;
    }

    printf("\n--- Library Books ---\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s by %s (%d)\n", i + 1, books[i].title, books[i].author, books[i].year);
    }
}

// Search books by title or author
void searchBook(Book books[], int count) {
    if (count == 0) {
        printf(YELLOW "No books to search.\n" RESET);
        return;
    }

    char keyword[MAX_TITLE];
    printf("Enter title or author to search: ");
    clearInputBuffer();
    fgets(keyword, MAX_TITLE, stdin);
    keyword[strcspn(keyword, "\n")] = 0;

    int found = 0;
    for (int i = 0; i < count; i++) {
        if (strstr(books[i].title, keyword) || strstr(books[i].author, keyword)) {
            printf("%d. %s by %s (%d)\n", i + 1, books[i].title, books[i].author, books[i].year);
            found = 1;
        }
    }

    if (!found) printf(RED "No matching books found.\n" RESET);
}

// Delete a book by index
void deleteBook(Book books[], int *count) {
    if (*count == 0) {
        printf(YELLOW "No books to delete.\n" RESET);
        return;
    }

    int index;
    viewBooks(books, *count);
    printf("Enter book number to delete: ");
    while (scanf("%d", &index) != 1 || index < 1 || index > *count) {
        printf(RED "Invalid input! Enter a valid book number: " RESET);
        clearInputBuffer();
    }

    for (int i = index - 1; i < *count - 1; i++) {
        books[i] = books[i + 1];
    }
    (*count)--;
    printf(GREEN "Book deleted successfully!\n" RESET);
}

// Save books to file
void saveToFile(Book books[], int count) {
    FILE *file = fopen(FILE_NAME, "wb");
    if (!file) {
        printf(RED "Error saving file.\n" RESET);
        return;
    }

    fwrite(&count, sizeof(int), 1, file);
    fwrite(books, sizeof(Book), count, file);
    fclose(file);
}

// Load books from file
int loadFromFile(Book books[]) {
    FILE *file = fopen(FILE_NAME, "rb");
    int count = 0;

    if (file) {
        fread(&count, sizeof(int), 1, file);
        fread(books, sizeof(Book), count, file);
        fclose(file);
    }

    return count;
}

// Sort books alphabetically by title
void sortBooksByTitle(Book books[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (strcmp(books[i].title, books[j].title) > 0) {
                Book temp = books[i];
                books[i] = books[j];
                books[j] = temp;
            }
        }
    }
}
