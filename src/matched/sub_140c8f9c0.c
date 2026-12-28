typedef unsigned __int64 u64;
struct L{struct L* next; struct L* prev;};
struct L3{L l; void* x; L3(){ } };
struct S{L a; void* b; char p[0x10]; L c; void* d; L e; void* f; int g; void* h; int i; int j; float k;};
struct S* sub_140c8f9c0(struct S* s){ struct L* l; s->g = -1; l = (struct L*)((char*)s+0x28); s->f = 0; ((void**)l)[2] = 0; l->prev = l; l->next = l; l = (struct L*)((char*)s+0x40); l->next = l; l->prev = l; s->a.prev = &s->a; s->a.next = &s->a; s->b = 0; *(int*)((char*)s+0x68) = -1; *(void**)((char*)s+0x60) = 0; *(int*)((char*)s+0x74) = 0; *(float*)((char*)s+0x78) = 1.0f; return s; }
