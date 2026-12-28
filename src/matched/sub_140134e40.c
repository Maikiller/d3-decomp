typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;
typedef __int64 i64;typedef unsigned __int64 u64;
typedef struct N { struct N *l, *p, *r; u8 color, nil; u8 pad[6]; int key; int pad2; u8 val[0xDC]; u8 flag; } N;
typedef struct { u8 p[0x58]; N *head; } M;
void *sub_140134e40(M *m, const int *k)
{
    N *res = m->head;
    N *head = res;
    N *n = head->p;
    while (!n->nil) {
        if (n->key < *k)
            n = n->r;
        else {
            res = n;
            n = n->l;
        }
    }
    if (!res->nil && *k >= res->key && res != head)
        return *((u8 *)res + 0x104) ? (u8 *)res + 0x28 : 0;
    return 0;
}
