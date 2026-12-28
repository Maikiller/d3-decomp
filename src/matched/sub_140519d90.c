void a(void*); void b(void*, int*, void*);
void sub_140519d90(void *p, int *q, void *r) {
    if (!*q) a(p);
    b(p, q, r);
}
