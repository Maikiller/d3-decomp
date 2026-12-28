typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64;
typedef struct N { struct N *prev; struct N *next; } N;
typedef struct { N *head; N *tail; } L;
void sub_140d6db30(L *l, N *n) {
    N *t = l->tail;
    n->next = 0;
    n->prev = t;
    if (t) t->next = n; else l->head = n;
    l->tail = n;
}
