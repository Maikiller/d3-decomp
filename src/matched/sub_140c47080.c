extern void *(*g_141414858)(size_t, size_t);
void sub_140c49830(void *, int);
void *sub_140c47080(void) {
    void *p = g_141414858(0x30, 1);
    if (p) sub_140c49830(p, 0);
    return p;
}
