char *a(void); int b(void*); void **c(void); void d(void*, void*, void*);
char *sub_140198380(void) {
    char *p = a() + 0x420;
    if (!b(p)) {
        void **q = c();
        if (p != (char*)q) d(p, *q, q + 1);
    }
    return p;
}
