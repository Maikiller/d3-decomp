typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64;
typedef struct N { struct N *prev; struct N *next; } N;
typedef struct { N *head; N *tail; } L;
void sub_140d6dc40(L *l, N *n) {
    N *p = n->prev, *x = n->next;
    if (p) {
        p->next = x;
        if (x) x->prev = p; else l->tail = p;
        n->prev = 0;
        n->next = l->head;
        l->head->prev = n;
        l->head = n;
    }
}
