#ifndef LIST_H
#define LIST_H

typedef struct e {
        int nmbr;
        struct e *next;
} * list_t;

list_t dodaj_do_listy(list_t l, int n);

#endif
