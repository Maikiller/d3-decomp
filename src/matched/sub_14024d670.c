typedef struct Node { void* key; struct Node* prev; struct Node* next; } Node;
typedef struct { Node* head; Node* tail; int count; void* alloc; } List;
extern List* qword_14146deb0;
extern void sub_140174030(void*, void*);
extern void sub_1401756f0(void*, void*);
typedef struct { char p[0x120]; void* a; void* b; } Obj;
static __forceinline void Remove(List* l, void* k);
void sub_14024d670(Obj** pp)
{
    if (*pp) {
        Remove(qword_14146deb0, *pp);
        sub_1401756f0((*pp)->a, (*pp)->b);
        (*pp)->a = 0;
        sub_1401756f0(*pp, (*pp)->b);
        *pp = 0;
    }
}
static __forceinline Node* Find(List* l, void* k)
{
    Node* n;
    for (n = l->head; n; n = n->next)
        if (n->key == k)
            return n;
    return 0;
}
static __forceinline void Remove(List* l, void* k)
{
    Node* n = Find(l, k);
    if (n) {
        if (n->next) {
            if (n->prev) {
                n->next->prev = n->prev;
                n->prev->next = n->next;
            } else {
                n->next->prev = 0;
                l->head = n->next;
            }
        } else if (n->prev) {
            n->prev->next = 0;
            l->tail = n->prev;
        } else {
            l->head = 0;
            l->tail = 0;
        }
        l->count--;
        sub_140174030(l->alloc, n);
    }
}
