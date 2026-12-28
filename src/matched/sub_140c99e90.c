struct L{struct L* next; struct L* prev;};
struct S{void* a; struct L l1; void* o1; struct L l2; void* o2; char p[0x20]; void* x; void* y;};
static __forceinline void unl(struct L* l){ l->prev->next = l->next; l->next->prev = l->prev; l->prev = l; l->next = l; }
int sub_140c99e90(struct S* s){ s->x = 0; unl(&s->l1); s->o1 = s; s->y = 0; unl(&s->l2); s->o2 = s; return 0; }
