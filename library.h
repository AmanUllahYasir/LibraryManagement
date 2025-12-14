#ifndef LIBRARY_H
#define LIBRARY_H

#define MAX_TITLE 100
#define MAX_AUTHOR 50
#define MAX_BOOKS 100
#define FILE_NAME "books.dat"

// ANSI color codes for terminal
#define RED "\x1b[31m"
#define GREEN "\x1b[32m"
#define YELLOW "\x1b[33m"
#define RESET "\x1b[0m"

typedef struct {
    char title[MAX_TITLE];
    char author[MAX_AUTHOR];
    int year;
} Book;

// Function prototypes
void addBook(Book books[], int *count);
void viewBooks(Book books[], int count);
void searchBook(Book books[], int count);
void deleteBook(Book books[], int *count);
void saveToFile(Book books[], int count);
int loadFromFile(Book books[]);
void sortBooksByTitle(Book books[], int count);

#endif
