int a(void*, void*); void b(void*, int*, void*);
void sub_140225210(void *p, int *q, void *r) { if (*q != 1 || !a(p, r)) b(p, q, r); }
