#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef char ElemType;

typedef struct Node {
    ElemType data;
    struct Node* next;
} Node;

typedef Node* List;

List Create() {
    return NULL;
}

void InitList(List* L) {
    int n;
    printf("Enter the number of elements: ");
    scanf("%d", &n);
    getchar();
    
    for (int i = 0; i < n; i++) {
        Node* newNode = (Node*)malloc(sizeof(Node));
        printf("Enter element %d: ", i + 1);
        scanf("%c", &newNode->data);
        newNode->next = *L;
        *L = newNode;
        getchar();
    }
}

void Destroy(List* L) {
    Node* temp;
    while (*L != NULL) {
        temp = *L;
        *L = (*L)->next;
        free(temp);
    }
    printf("List destroyed.\n");
}

int isEmpty(List L) {
    return L == NULL;
}

int ListLength(List L) {
    int length = 0;
    while (L != NULL) {
        length++;
        L = L->next;
    }
    return length;
}

void DispList(List L) {
    if (L == NULL) {
        printf("The list is empty.\n");
        return;
    }

    Node* temp = L;
    while (temp != NULL) {
        printf("%c -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

Node* Find(List L, ElemType e) {
    Node* temp = L;
    while (temp != NULL) {
        if (temp->data == e) {
            return temp;
        }
        temp = temp->next;
    }
    return NULL;
}

Node* Findpre(List L, ElemType e) {
    Node* temp = L;
    while (temp != NULL && temp->next != NULL) {
        if (temp->next->data == e) {
            return temp;
        }
        temp = temp->next;
    }
    return NULL;
}

int Insert(List* L, Node* p, ElemType e) {
    if (p == NULL) {
        printf("Invalid position.\n");
        return 0;
    }
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = e;
    newNode->next = p->next;
    p->next = newNode;
    return 1;
}

int Delete(List* L, Node* p) {
    if (p == NULL || *L == NULL) {
        printf("Invalid position.\n");
        return 0;
    }

    Node* temp = *L;
    if (temp == p) {
        *L = temp->next;
        free(temp);
        return 1;
    }

    Node* prev = Findpre(*L, p->data);
    if (prev == NULL) {
        printf("Node not found.\n");
        return 0;
    }
    prev->next = p->next;
    free(p);
    return 1;
}

int DeleteElem(List* L, ElemType e) {
    if (*L == NULL) {
        printf("List is empty.\n");
        return 0;
    }

    Node* temp = *L;
    if (temp->data == e) {
        *L = temp->next;
        free(temp);
        return 1;
    }

    Node* prev = Findpre(*L, e);
    if (prev == NULL) {
        printf("Element not found.\n");
        return 0;
    }

    Node* toDelete = prev->next;
    prev->next = toDelete->next;
    free(toDelete);
    return 1;
}

int main() {
    List myList = Create();
    int choice;
    do {
        printf("\nLinked List Menu:\n");
        printf("1. Create List\n");
        printf("2. Initialize List\n");
        printf("3. Display List\n");
        printf("4. Insert Element\n");
        printf("5. Delete Element\n");
        printf("6. Find Element\n");
        printf("7. Destroy List\n");
        printf("8. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();
        
        switch (choice) {
            case 1:
                myList = Create();
                printf("List created.\n");
                break;
            case 2:
                InitList(&myList);
                break;
            case 3:
                DispList(myList);
                break;
            case 4: {
                char e;
                printf("Enter element to insert: ");
                scanf("%c", &e);
                Node* pos;
                printf("Enter position (0 for head): ");
                int p;
                scanf("%d", &p);
                pos = myList;
                for (int i = 0; i < p - 1; i++) {
                    pos = pos->next;
                }
                Insert(&myList, pos, e);
                break;
            }
            case 5: {
                char e;
                printf("Enter element to delete: ");
                scanf("%c", &e);
                Node* pos = Find(myList, e);
                if (pos != NULL) {
                    Delete(&myList, pos);
                    printf("Element deleted.\n");
                } else {
                    printf("Element not found.\n");
                }
                break;
            }
            case 6: {
                char e;
                printf("Enter element to locate: ");
                scanf("%c", &e);
                Node* pos = Find(myList, e);
                if (pos != NULL) {
                    printf("Element found.\n");
                } else {
                    printf("Element not found.\n");
                }
                break;
            }
            case 7:
                Destroy(&myList);
                break;
            case 8:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice != 8);
    return 0;
}
