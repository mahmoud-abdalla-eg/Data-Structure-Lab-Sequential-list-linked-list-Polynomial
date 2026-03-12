#include <stdio.h>
#include <stdlib.h>

typedef struct Term {
    int coeff;
    int exp;
    struct Term* next;
} Term;

typedef Term* Poly;

void InsertTerm(Poly* p, int coeff, int exp) {
    Term* newTerm = (Term*)malloc(sizeof(Term));
    newTerm->coeff = coeff;
    newTerm->exp = exp;
    newTerm->next = NULL;

    if (*p == NULL || (*p)->exp < exp) {
        newTerm->next = *p;
        *p = newTerm;
        return;
    }

    Term* temp = *p;
    while (temp->next != NULL && temp->next->exp > exp) {
        temp = temp->next;
    }

    if (temp->next != NULL && temp->next->exp == exp) {
        temp->next->coeff += coeff;
        free(newTerm);
    } else {
        newTerm->next = temp->next;
        temp->next = newTerm;
    }
}

Poly AddPoly(Poly p1, Poly p2) {
    Poly result = NULL;
    while (p1 != NULL && p2 != NULL) {
        if (p1->exp > p2->exp) {
            InsertTerm(&result, p1->coeff, p1->exp);
            p1 = p1->next;
        } else if (p1->exp < p2->exp) {
            InsertTerm(&result, p2->coeff, p2->exp);
            p2 = p2->next;
        } else {
            InsertTerm(&result, p1->coeff + p2->coeff, p1->exp);
            p1 = p1->next;
            p2 = p2->next;
        }
    }

    while (p1 != NULL) {
        InsertTerm(&result, p1->coeff, p1->exp);
        p1 = p1->next;
    }

    while (p2 != NULL) {
        InsertTerm(&result, p2->coeff, p2->exp);
        p2 = p2->next;
    }

    return result;
}

Poly MultiPoly(Poly p1, Poly p2) {
    Poly result = NULL;
    for (Term* t1 = p1; t1 != NULL; t1 = t1->next) {
        for (Term* t2 = p2; t2 != NULL; t2 = t2->next) {
            int coeff = t1->coeff * t2->coeff;
            int exp = t1->exp + t2->exp;
            InsertTerm(&result, coeff, exp);
        }
    }
    return result;
}

void DispPoly(Poly p) {
    if (p == NULL) {
        printf("0\n");
        return;
    }

    Term* temp = p;
    while (temp != NULL) {
        if (temp->coeff > 0 && temp != p) {
            printf("+");
        }
        printf("%dx^%d ", temp->coeff, temp->exp);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    Poly poly1 = NULL, poly2 = NULL, polySum = NULL, polyProduct = NULL;

    InsertTerm(&poly1, 3, 2);
    InsertTerm(&poly1, 2, 1);
    InsertTerm(&poly1, 1, 0);

    InsertTerm(&poly2, 2, 2);
    InsertTerm(&poly2, -5, 1);

    printf("Polynomial 1: ");
    DispPoly(poly1);
    printf("Polynomial 2: ");
    DispPoly(poly2);

    polySum = AddPoly(poly1, poly2);
    printf("Sum: ");
    DispPoly(polySum);

    polyProduct = MultiPoly(poly1, poly2);
    printf("Product: ");
    DispPoly(polyProduct);

    return 0;
}
