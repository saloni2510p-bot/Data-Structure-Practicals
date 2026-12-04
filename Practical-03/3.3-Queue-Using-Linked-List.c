#include <stdio.h>
#include <stdlib.h>

struct node { int info; struct node *next; } *head = NULL;

struct node *mk(int x) {
    struct node *n = malloc(sizeof *n);
    n->info = x; n->next = NULL;
    return n;
}

void insFront(int x) { struct node *n = mk(x); n->next = head; head = n; }

void insEnd(int x) {
    struct node *n = mk(x), *t = head;
    if (!head) { head = n; return; }
    while (t->next) t = t->next;
    t->next = n;
}

void insOrd(int x) {
    struct node *n = mk(x), *t = head;
    if (!head || x < head->info) { n->next = head; head = n; return; }
    while (t->next && t->next->info < x) t = t->next;
    n->next = t->next; t->next = n;
}

/* delete node at 1-based position p */
void delPos(int p) {
    struct node *t = head, *d;
    int i;
    if (p < 1 || !head) { printf("Invalid position\n"); return; }
    if (p == 1) { head = head->next; free(t); return; }
    for (i = 1; t && i < p - 1; i++) t = t->next;
    if (!t || !t->next) { printf("Invalid position\n"); return; }
    d = t->next; t->next = d->next; free(d);
}

void show() {
    struct node *t = head;
    for (; t; t = t->next) printf("%d -> ", t->info);
    printf("NULL\n");
}

int main() {
    int ch, x, p;
    for (;;) {
        printf("\n1.Insert front 2.Insert end 3.Insert ordered\n"
               "4.Delete first 5.Delete before pos 6.Delete after pos\n"
               "7.Display 0.Exit\nChoice: ");
        scanf("%d", &ch);
        switch (ch) {
            case 1: printf("Value: "); scanf("%d", &x); insFront(x); break;
            case 2: printf("Value: "); scanf("%d", &x); insEnd(x);   break;
            case 3: printf("Value: "); scanf("%d", &x); insOrd(x);   break;
            case 4: delPos(1); break;
            case 5: printf("Position: "); scanf("%d", &p); delPos(p - 1); break;
            case 6: printf("Position: "); scanf("%d", &p); delPos(p + 1); break;
            case 7: show(); break;
            case 0: return 0;
            default: printf("Wrong choice\n");
        }
    }
}
