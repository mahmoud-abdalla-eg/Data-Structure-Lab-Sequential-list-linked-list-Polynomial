#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 10

typedef struct {
    char title[50];
    char author[50];
    float price;
} Book;

typedef struct {
    Book books[MAX_SIZE];
    int length;
} SeqList;

SeqList Create() {
    SeqList L;
    L.length = 0;
    return L;
}

void InitList(SeqList *L) {
    printf("Enter the number of books: ");
    int n;
    scanf("%d", &n);
    getchar();  
    
    for (int i = 0; i < n; i++) {
        printf("Enter book %d details:\n", i + 1);
        printf("Title: ");
        fgets(L->books[i].title, sizeof(L->books[i].title), stdin);
        L->books[i].title[strcspn(L->books[i].title, "\n")] = '\0';  
        printf("Author: ");
        fgets(L->books[i].author, sizeof(L->books[i].author), stdin);
        L->books[i].author[strcspn(L->books[i].author, "\n")] = '\0'; 
        
        printf("Price (in RMB): ");
        scanf("%f", &L->books[i].price);
        getchar();  
        
        L->length++;
    }
}

void Destroy(SeqList *L) {
    L->length = 0;
    printf("List destroyed.\n");
}

void Expand(SeqList *L) {
    if (L->length >= MAX_SIZE) {
        printf("List is full, expanding...\n");
    }
}

int ListLength(SeqList *L) {
    return L->length;
}

void DispList(SeqList *L) {
    if (L->length == 0) {
        printf("The list is empty.\n");
    } else {
        for (int i = 0; i < L->length; i++) {
            printf("Book %d: %s by %s\n", i + 1, L->books[i].title, L->books[i].author);
            printf("Price: %.2f RMB\n\n", L->books[i].price);
        }
    }
}

Book GetElem(SeqList *L, int i) {
    if (i < 0 || i >= L->length) {
        printf("Invalid index.\n");
        Book invalidBook = {"Invalid", "Invalid", 0.0};
        return invalidBook;
    }
    return L->books[i];
}

int LocateElem(SeqList *L, char *title) {
    for (int i = 0; i < L->length; i++) {
        if (strcasecmp(L->books[i].title, title) == 0) {  
            return i;
        }
    }
    return -1;
}

int SeqInsert(SeqList *L, int i, Book newBook) {
    if (L->length >= MAX_SIZE) {
        printf("List is full. Cannot insert new book.\n");
        return 0;
    }
    if (i < 0 || i > L->length) {
        printf("Invalid index.\n");
        return 0;
    }

    for (int j = L->length; j > i; j--) {
        L->books[j] = L->books[j - 1];
    }

    L->books[i] = newBook;
    L->length++;
    return 1;
}

int SeqDelete(SeqList *L, int i) {
    if (i < 0 || i >= L->length) {
        printf("Invalid index.\n");
        return 0;
    }

    for (int j = i; j < L->length - 1; j++) {
        L->books[j] = L->books[j + 1];
    }

    L->length--;
    return 1;
}

int main() {
    SeqList bookstore = Create();
    
    int choice;
    do {
        printf("\nBookstore Management Menu:\n");
        printf("1. Create an empty list\n");
        printf("2. Initialize the list with books\n");
        printf("3. Display the list of books\n");
        printf("4. Insert a new book\n");
        printf("5. Delete a book\n");
        printf("6. Get a book by index\n");
        printf("7. Locate a book by title\n");
        printf("8. Destroy the list\n");
        printf("9. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();  
        
        switch(choice) {
            case 1:
                bookstore = Create();
                printf("Empty list created.\n");
                break;
            case 2:
                InitList(&bookstore);
                break;
            case 3:
                DispList(&bookstore);
                break;
            case 4: {
                Book newBook;
                printf("Enter new book details:\n");
                printf("Title: ");
                fgets(newBook.title, sizeof(newBook.title), stdin);
                newBook.title[strcspn(newBook.title, "\n")] = '\0';  
                
                printf("Author: ");
                fgets(newBook.author, sizeof(newBook.author), stdin);
                newBook.author[strcspn(newBook.author, "\n")] = '\0'; 
                
                printf("Price (in RMB): ");
                scanf("%f", &newBook.price);
                getchar();  
                
                int pos;
                printf("Enter position to insert at: ");
                scanf("%d", &pos);
                if (SeqInsert(&bookstore, pos - 1, newBook)) {
                    printf("Book inserted.\n");
                }
                break;
            }
            case 5: {
                int pos;
                printf("Enter position to delete: ");
                scanf("%d", &pos);
                if (SeqDelete(&bookstore, pos - 1)) {
                    printf("Book deleted.\n");
                }
                break;
            }
            case 6: {
                int index;
                printf("Enter index to get book: ");
                scanf("%d", &index);
                Book b = GetElem(&bookstore, index - 1); 
                if (b.price != 0.0) {
                    printf("Book: %s by %s\n", b.title, b.author);
                    printf("Price: %.2f RMB\n", b.price);
                }
                break;
            }
            case 7: {
                char title[50];
                printf("Enter book title to locate: ");
                fgets(title, sizeof(title), stdin);
                title[strcspn(title, "\n")] = '\0';  
                
                int index = LocateElem(&bookstore, title);
                if (index != -1) {
                    printf("Book found at index %d\n", index + 1);
                } else {
                    printf("Book not found.\n");
                }
                break;
            }
            case 8:
                Destroy(&bookstore);
                break;
            case 9:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice, please try again.\n");
        }
    } while (choice != 9);

    return 0;
}
