int a(void*, void*, int); void b(void*, int*, void*);
void sub_140511710(void *p, int *q, void *r) { if (*q != 1 || !a(p, r, 0)) b(p, q, r); }
