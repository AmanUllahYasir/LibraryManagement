#include <stdio.h>
#include "library.h"

int main() {
    Book books[MAX_BOOKS];
    int count = loadFromFile(books); // Load saved books
    int choice;

    do {
        printf("\n" GREEN "--- Personal Library Management ---" RESET "\n");
        printf("1. Add Book\n");
        printf("2. View Books\n");
        printf("3. Search Book\n");
        printf("4. Delete Book\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");

        while (scanf("%d", &choice) != 1) {
            printf(RED "Invalid input! Enter a number: " RESET);
            // Clear invalid input
            while (getchar() != '\n');
        }

        switch (choice) {
            case 1: addBook(books, &count); break;
            case 2: viewBooks(books, count); break;
            case 3: searchBook(books, count); break;
            case 4: deleteBook(books, &count); break;
            case 5: saveToFile(books, count); 
                    printf(GREEN "Library saved. Goodbye!\n" RESET); 
                    break;
            default: printf(RED "Invalid choice! Try again.\n" RESET);
        }
    } while (choice != 5);

    return 0;
}
