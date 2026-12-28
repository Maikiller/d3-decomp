typedef struct { void *a; void *pad; void *b; void *c; } S;
S *sub_1406cdef0(S *s, void *a, void **c, void **b){ s->a=a; s->b=*b; s->c=*c; return s; }
