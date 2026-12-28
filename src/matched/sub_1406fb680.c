typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
#define VF(o,off) ((*(void***)(o))[(off)/8])
typedef struct E { void *p0; void *ty; int off; char pad[0x1c]; u32 fl; char rest[0x8c]; } E;
typedef struct O { char p[0x18]; E *arr; } O;
extern int sub_1406f9980(void *, void *);
extern E *sub_140188d10(void *, int);
extern int sub_140189850(E *);
extern u32 sub_140189c10(void *);
typedef struct N { void *v; struct N *prev; struct N *next; } N;
typedef struct L { N *head; N *tail; int count; void *al; } L;
extern L *g_14146deb8;
extern void sub_140174030(void *, N *);
extern void sub_1401756f0(void *, u64);
static __forceinline N *find(L *l, void *v) { N *n; for (n = l->head; n; n = n->next) if (n->v == v) return n; return 0; }
void f(char **pp)
{
    if (*pp) {
        L *l = g_14146deb8;
        N *n = find(l, *pp);
        if (n) {
            if (n->next) {
                if (n->prev) { n->next->prev = n->prev; n->prev->next = n->next; }
                else { n->next->prev = 0; l->head = n->next; }
            } else {
                if (n->prev) { n->prev->next = 0; l->tail = n->prev; }
                else { l->head = 0; l->tail = 0; }
            }
            l->count--;
            sub_140174030(l->al, n);
        }
        sub_1401756f0(F(void *, *pp, 0x120), F(u64, *pp, 0x128));
        F(u64, *pp, 0x120) = 0;
        sub_1401756f0(*pp, F(u64, *pp, 0x128));
        *pp = 0;
    }
}
