struct N{struct N* next;};
struct S{struct N* a; void* b; struct N* f;};
void sub_140c6ee50(struct S* s){ struct N* n; while((n = s->a) != 0){ s->a = n->next; n->next = s->f; s->f = n; } s->b = 0; }
