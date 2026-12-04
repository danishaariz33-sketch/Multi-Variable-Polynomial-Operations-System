#include <stdio.h>

#define MAX_TERMS 500
#define INPUT_LIMIT 20

typedef struct {
    int coeff;
    int x, y;
} Term;

typedef struct {
    Term term[MAX_TERMS];
    int count;
} Polynomial;

void addTerm(Polynomial *p, int coeff, int x, int y) {
    int i;
    if (coeff == 0) return;

    for (i = 0; i < p->count; i++) {
        if (p->term[i].x == x && p->term[i].y == y) {
            p->term[i].coeff += coeff;
            return;
        }
    }

    if (p->count < MAX_TERMS) {
        p->term[p->count].coeff = coeff;
        p->term[p->count].x = x;
        p->term[p->count].y = y;
        p->count++;
    }
}

void removeZeroTerms(Polynomial *p) {
    int i, j = 0;
    for (i = 0; i < p->count; i++) {
        if (p->term[i].coeff != 0) {
            p->term[j++] = p->term[i];
        }
    }
    p->count = j;
}

Polynomial inputPolynomial(int number) {
    Polynomial p = { .count = 0 };
    int n, i, c, x, y;

    printf("\nEnter number of terms for Polynomial %d (max %d): ",
           number, INPUT_LIMIT);
    scanf("%d", &n);

    if (n < 0) n = 0;
    if (n > INPUT_LIMIT) n = INPUT_LIMIT;

    printf("Enter each term as: coefficient x_power y_power\n");
    for (i = 0; i < n; i++) {
        printf("Term %d: ", i + 1);
        scanf("%d %d %d", &c, &x, &y);
        addTerm(&p, c, x, y);
    }
    removeZeroTerms(&p);
    return p;
}

void displayPolynomial(Polynomial p) {
    int i, c, first = 1;

    if (p.count == 0) {
        printf("0");
        return;
    }

    for (i = 0; i < p.count; i++) {
        c = p.term[i].coeff;
        if (c == 0) continue;

        if (!first) {
            printf(c > 0 ? " + " : " - ");
        } else if (c < 0) {
            printf("-");
        }

        if (c < 0) c = -c;
        if (c != 1 || (p.term[i].x == 0 && p.term[i].y == 0))
            printf("%d", c);

        if (p.term[i].x > 0) {
            printf("x");
            if (p.term[i].x > 1) printf("^%d", p.term[i].x);
        }
        if (p.term[i].y > 0) {
            printf("y");
            if (p.term[i].y > 1) printf("^%d", p.term[i].y);
        }
        first = 0;
    }
}

Polynomial addOrSubtract(Polynomial a, Polynomial b, int sign) {
    Polynomial result = { .count = 0 };
    int i;

    for (i = 0; i < a.count; i++)
        addTerm(&result, a.term[i].coeff, a.term[i].x, a.term[i].y);

    for (i = 0; i < b.count; i++)
        addTerm(&result, sign * b.term[i].coeff,
                b.term[i].x, b.term[i].y);

    removeZeroTerms(&result);
    return result;
}

Polynomial multiply(Polynomial a, Polynomial b) {
    Polynomial result = { .count = 0 };
    int i, j;

    for (i = 0; i < a.count; i++) {
        for (j = 0; j < b.count; j++) {
            int c = a.term[i].coeff * b.term[j].coeff;
            int x = a.term[i].x + b.term[j].x;
            int y = a.term[i].y + b.term[j].y;
            addTerm(&result, c, x, y);
        }
    }
    removeZeroTerms(&result);
    return result;
}

int main(void) {
    Polynomial p1, p2, result;
    int choice;

    printf("MULTI-VARIABLE POLYNOMIAL OPERATIONS SYSTEM\n");

    p1 = inputPolynomial(1);
    p2 = inputPolynomial(2);

    do {
        printf("\n\n--- MENU ---\n");
        printf("1. Display Polynomials\n");
        printf("2. Addition\n");
        printf("3. Subtraction (P1 - P2)\n");
        printf("4. Multiplication\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("P1 = ");
                displayPolynomial(p1);
                printf("\nP2 = ");
                displayPolynomial(p2);
                break;

            case 2:
                result = addOrSubtract(p1, p2, 1);
                printf("P1 + P2 = ");
                displayPolynomial(result);
                break;

            case 3:
                result = addOrSubtract(p1, p2, -1);
                printf("P1 - P2 = ");
                displayPolynomial(result);
                break;

            case 4:
                result = multiply(p1, p2);
                printf("P1 * P2 = ");
                displayPolynomial(result);
                break;

            case 5:
                printf("Thank you! Program ended.\n");
                break;

            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 5);

    return 0;
}
