typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64;
typedef struct O { char p[0x20]; int id; } O;
typedef struct N { struct N *prev; struct N *next; O *obj; } N;
typedef struct { char p[8]; N *next; } It;
typedef struct { char p[0x118]; N *head; } S;
O *sub_140d6dfc0(S *s, int id, N **it) {
    N *n;
    if (!s) return 0;
    n = s->head;
    if (it) {
        if (*it) n = (*it)->next;
        *it = 0;
    }
    while (n) {
        O *o = n->obj;
        if (o->id == id) { if (it) *it = n; return o; }
        n = n->next;
    }
    return 0;
}
