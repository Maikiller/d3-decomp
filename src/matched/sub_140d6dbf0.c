typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64;
typedef struct N { struct N *prev; struct N *next; void *data; } N;
typedef struct { N *head; } L;
N *sub_140d6dbf0(L *l, void *d) {
    N *n = l->head;
    while (n) { if (n->data == d) return n; n = n->next; }
    return 0;
}
