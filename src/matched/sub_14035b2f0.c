extern char *G; void a(void*, unsigned char, void*); int b(void*); void c(void*, void*);
void sub_14035b2f0(void *p, unsigned char x, void *r) {
    if (G && *(int*)(G + 0x90)) { a(p, x, r); if (b(p)) c(p, r); }
}
