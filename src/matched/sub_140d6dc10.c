typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64;
typedef struct N { struct N *prev; struct N *next; } N;
typedef struct { N *head; N *tail; } L;
void sub_140d6dc10(L *l, N *n) {
    N *p = n->prev, *x = n->next;
    if (p) p->next = x; else l->head = x;
    if (x) x->prev = p; else l->tail = p;
}
